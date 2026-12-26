//
// Unit tests for include/file.h
//
// File is concrete, so these tests can build one directly. Note that
// File::properties() is implemented in src/folder.cpp - that is why
// the tests link against the `filemanager` library rather than just
// including the header.
//
#include <gtest/gtest.h>
#include "file.h"
#include "folder.h"

namespace {
// =====================================================================
// Construction
// =====================================================================

TEST(FileConstruction, KeepsNameAndContent) {
    File file("notes.txt", "hello world");
    EXPECT_EQ(file.getName(), "notes.txt");
    EXPECT_EQ(file.getData(), "hello world");
}

TEST(FileConstruction, ContentDefaultsToEmpty) {
    File file("empty.txt");
    EXPECT_EQ(file.getData(), "");
    EXPECT_TRUE(file.getData().empty());
}

TEST(FileConstruction, ParentDefaultsToNull) {
    File file("empty.txt");
    EXPECT_EQ(file.parent(), nullptr);
}

TEST(FileConstruction, TakesAnExplicitParent) {
    Folder home("home");
    File file("todo.txt", "", &home);
    EXPECT_EQ(file.parent(), &home);
}

TEST(FileConstruction, ContentIsCopiedNotAliased) {
    // The constructor moves its `content` parameter, but the caller
    // passed an lvalue, so the caller's string must be untouched.
    string original = "first";
    File file("a.txt", original);

    original = "changed";

    EXPECT_EQ(file.getData(), "first");
}

// =====================================================================
// isFolder()
// =====================================================================

TEST(FileType, IsNeverAFolder) {
    File file("a.txt");
    EXPECT_FALSE(file.isFolder());
}

TEST(FileType, IsNotAFolderThroughABasePointer) {
    File file("a.txt");
    Node* node = &file;
    EXPECT_FALSE(node->isFolder());

    // The usual downcast idiom used across the project.
    EXPECT_NE(dynamic_cast<File*>(node), nullptr);
    EXPECT_EQ(dynamic_cast<Folder*>(node), nullptr);
}

// =====================================================================
// writeToFile() - fixture, because every test starts from the same file
// =====================================================================
class FileWriteTest : public testing::Test {
protected:
    File file{"draft.txt", "original"};
};

TEST_F(FileWriteTest, ReplacesExistingContent) {
    file.writeToFile("rewritten");
    EXPECT_EQ(file.getData(), "rewritten");
}

TEST_F(FileWriteTest, CanClearTheFile) {
    file.writeToFile("");
    EXPECT_EQ(file.getData(), "");
}

TEST_F(FileWriteTest, LastWriteWins) {
    file.writeToFile("one");
    file.writeToFile("two");
    EXPECT_EQ(file.getData(), "two");
}

TEST_F(FileWriteTest, PreservesWhitespaceAndNewlines) {
    const string text = "line 1\n  line 2\t\n";
    file.writeToFile(text);
    EXPECT_EQ(file.getData(), text);
}

TEST_F(FileWriteTest, DoesNotChangeTheName) {
    file.writeToFile("whatever");
    EXPECT_EQ(file.getName(), "draft.txt");
}

// =====================================================================
// properties()
//
// These lock in the exact output format. If you deliberately change
// the wording, these tests are supposed to fail - update them then.
// =====================================================================

TEST(FileProperties, DetachedFileReportsRootAsSlash) {
    File file("solo.txt", "x");
    EXPECT_EQ(file.properties(),
              "name: solo.txt"
              "\nroot: /"
              "\npath: /solo.txt");
}

TEST(FileProperties, FileInTheTopLevelFolderReportsRootAsSlash) {
    Folder tree("%");                       // top-level: parent is null
    File* file = tree.newFile("solo.txt", "x");

    EXPECT_EQ(file->properties(),
              "name: solo.txt"
              "\nroot: /"
              "\npath: /solo.txt");
}

TEST(FileProperties, NestedFileNamesItsParentFolder) {
    Folder tree("%");
    Folder* docs = tree.newFolder("docs");
    File* file = docs->newFile("cv.txt", "x");

    EXPECT_EQ(file->properties(),
              "name: cv.txt"
              "\nroot: docs"
              "\npath: /docs/cv.txt");
}

TEST(FileProperties, IsReachableThroughABaseClassPointer) {
    File file("solo.txt");
    Node* node = &file;
    EXPECT_NE(node->properties().find("name: solo.txt"), string::npos);
}

// =====================================================================
// Copying - Folder::addFile() copies the File it is handed,
// so copy behaviour matters.
// =====================================================================

TEST(FileCopy, CopyHasIndependentContent) {
    File original("a.txt", "first");
    File copy = original;

    copy.writeToFile("second");

    EXPECT_EQ(original.getData(), "first");
    EXPECT_EQ(copy.getData(), "second");
}

TEST(FileCopy, AddingToAFolderStoresACopyWithTheFolderAsParent) {
    Folder tree("%");
    Folder* docs = tree.newFolder("docs");

    File loose("cv.txt", "contents");
    docs->addFile(loose);

    Node* stored = docs->find("cv.txt");
    ASSERT_NE(stored, nullptr);          // ASSERT: stop here if null,
                                         // the next lines would crash.
    EXPECT_NE(stored, &loose);           // it is a copy, not the original
    EXPECT_EQ(stored->parent(), docs);
    EXPECT_EQ(dynamic_cast<File*>(stored)->getData(), "contents");

    // The original is untouched and still parentless.
    EXPECT_EQ(loose.parent(), nullptr);
}

TEST(FileCopy, EditingTheStoredFileDoesNotTouchTheOriginal) {
    Folder tree("%");
    File loose("cv.txt", "contents");
    tree.addFile(loose);

    File* stored = dynamic_cast<File*>(tree.find("cv.txt"));
    ASSERT_NE(stored, nullptr);

    stored->writeToFile("edited");

    EXPECT_EQ(stored->getData(), "edited");
    EXPECT_EQ(loose.getData(), "contents");
}

}  // namespace
