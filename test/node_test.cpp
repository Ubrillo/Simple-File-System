//
// Unit tests for include/node.h
//
// Node is an ABSTRACT class (isFolder() and properties() are pure
// virtual), so it cannot be instantiated directly - `Node n("file");`
// will not compile. The standard way to test an abstract base is to
// define a minimal concrete subclass inside the test file. That stub
// exists only to make the base class testable.
//
#include <gtest/gtest.h>

#include <type_traits>

#include "folder.h"   // pulls in node.h + file.h; Node::path() lives in folder.cpp
#include "node.h"

namespace {

// ---------------------------------------------------------------------
// Test double: the smallest possible concrete Node.
// ---------------------------------------------------------------------
class StubNode : public Node {
public:
    // Inherit Node's constructor: StubNode("name") / StubNode("name", parent)
    using Node::Node;

    bool isFolder() const override { return false; }
    string properties() const override { return "stub:" + name; }
};

// A stub that reports its own destruction, used to prove the base
// destructor is virtual.
class DestructionSpy : public Node {
public:
    explicit DestructionSpy(const string& id, bool* flag)
        : Node(id), destroyed(flag) {}

    bool isFolder() const override { return false; }
    string properties() const override { return "spy"; }

    ~DestructionSpy() override { *destroyed = true; }

private:
    bool* destroyed;
};

// =====================================================================
// Plain TEST: no shared setup needed.
//   TEST(TestSuiteName, TestName)
// =====================================================================

TEST(NodeConstruction, StoresTheNameItWasGiven) {
    StubNode node("report.txt");
    EXPECT_EQ(node.getName(), "report.txt");
}

TEST(NodeConstruction, ParentDefaultsToNull) {
    StubNode node("orphan");
    EXPECT_EQ(node.parent(), nullptr);
}

TEST(NodeConstruction, RemembersTheParentItWasGiven) {
    Folder home("home");
    StubNode node("orphan", &home);
    EXPECT_EQ(node.parent(), &home);
}

TEST(NodeConstruction, AcceptsAnEmptyName) {
    // Documents current behaviour: nothing rejects an empty name.
    // If you later decide empty names are invalid, this test is the
    // one that should start failing.
    StubNode node("");
    EXPECT_EQ(node.getName(), "");
}

// =====================================================================
// Test fixture: shared setup for a group of tests.
// Every TEST_F gets a FRESH instance of the fixture, so tests can
// never leak state into each other.
//
//   /            <- tree ("%" style top-level folder)
//   |-- docs/
//        |-- letters/
// =====================================================================
class NodePathTest : public testing::Test {
protected:
    // SetUp() runs before each TEST_F. You can also just initialise
    // members directly, as done here.
    Folder tree{"%"};        // top-level folder: its own parent is null
    Folder* docs = nullptr;
    Folder* letters = nullptr;

    void SetUp() override {
        docs = tree.newFolder("docs");
        letters = docs->newFolder("letters");
    }
};

TEST_F(NodePathTest, TopLevelFolderIsItsOwnRoot) {
    EXPECT_EQ(tree.parent(), nullptr);
    EXPECT_EQ(tree.path(), "/%");
}

TEST_F(NodePathTest, PathOfDetachedNodeIsJustItsName) {
    StubNode node("loose");
    EXPECT_EQ(node.path(), "/loose");
}

TEST_F(NodePathTest, PathSkipsTheTopLevelFolderName) {
    // The walk in Node::path() stops at the folder whose parent is
    // null, so "%" never shows up in a path.
    EXPECT_EQ(docs->path(), "/docs");
}

TEST_F(NodePathTest, PathJoinsEveryAncestorInOrder) {
    EXPECT_EQ(letters->path(), "/docs/letters");
}

TEST_F(NodePathTest, PathOfAFileIncludesItsFolders) {
    File* note = letters->newFile("note.txt", "hi");
    EXPECT_EQ(note->path(), "/docs/letters/note.txt");
}

TEST_F(NodePathTest, ParentChainLinksBackToTheRoot) {
    EXPECT_EQ(letters->parent(), docs);
    EXPECT_EQ(letters->parent()->parent(), &tree);
}

// =====================================================================
// Polymorphism: the whole reason Node exists.
// =====================================================================

TEST(NodePolymorphism, IsFolderDispatchesThroughABasePointer) {
    Folder folder("pictures");
    File file("cat.png", "bytes");

    Node* as_folder = &folder;
    Node* as_file = &file;

    EXPECT_TRUE(as_folder->isFolder());
    EXPECT_FALSE(as_file->isFolder());
}

TEST(NodePolymorphism, PropertiesDispatchesToTheOverride) {
    StubNode node("thing");
    Node* base = &node;
    EXPECT_EQ(base->properties(), "stub:thing");
}

TEST(NodePolymorphism, DeletingThroughABasePointerRunsTheDerivedDestructor) {
    // If ~Node() were not virtual this would be undefined behaviour and
    // `destroyed` would stay false. Asan/ubsan would also complain.
    bool destroyed = false;
    Node* node = new DestructionSpy("temp", &destroyed);
    delete node;
    EXPECT_TRUE(destroyed);
}

TEST(NodePolymorphism, NodeIsAbstract) {
    // Compile-time property, checked at compile time.
    static_assert(std::is_abstract<Node>::value,
                  "Node must stay abstract - it is an interface");
    EXPECT_TRUE(std::is_abstract<Node>::value);
}

}  // namespace
