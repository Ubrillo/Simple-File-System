//
// Created by ubril on 26-Dec-26.
//

#include "../include/file_manager.h"
#include <gtest/gtest.h>

namespace {
    struct fileManagerTest : public testing::Test {
    protected:
        FileManager fm{};

    public:
        fileManagerTest() {}
        ~fileManagerTest() override {}
        void SetUp() override {
            fm.newFolder("f1")->newFolder("f2")->newFile("a.txt", "abc");
            fm.newFolder("f2")->newFile("b.txt", "def");
            fm.newFile("c.txt", "ghi");
            fm.newFile("d.txt", "jkl");
        }
        void TearDown() override {}
    };

    TEST_F(fileManagerTest, InitialRootFolderIsCreated) {
        ASSERT_EQ(fm.getRootFolder()->getName(), "@");
    }

    TEST_F(fileManagerTest, InitialCurrentWorkingFolderIsCreated) {
        ASSERT_EQ(fm.getcwd()->getName(), "@");
    }

    TEST_F(fileManagerTest, InitialCurrentWorkingDirectoryIsRootFolder) {
        ASSERT_EQ(&*fm.getcwd(), &*fm.getRootFolder());
    }

    TEST_F(fileManagerTest, NewFolderIsAddedToCurrentWorkingDirectory) {
        ASSERT_TRUE(fm.newFolder("xyz"));
    }

    TEST_F(fileManagerTest, NewFileIsAddedToCurrentWorkingDirectory) {
        ASSERT_TRUE(fm.newFile("xyz", ""));
    }

    TEST_F(fileManagerTest, OpenAFolderThatExistsInCurrentWorkingDirectory) {
        fm.newFolder("xyz");
        ASSERT_TRUE(fm.openFolder("xyz"));
    }

    TEST_F(fileManagerTest, OpenAFolderThatDoesNotExistsInCurrentWorkingDirectory) {
        ASSERT_FALSE(fm.openFolder("xyz"));
    }

    TEST_F(fileManagerTest, CloseAFolderThatExitsInRoot) {
        fm.newFolder("xyz");
        fm.openFolder("xyz");
        fm.closeFolder();
        ASSERT_EQ(&*fm.getcwd(), &*fm.getRootFolder());
    }

    TEST_F(fileManagerTest, closingRootDirectoryNotAllowed) {
        ASSERT_ANY_THROW(fm.closeFolder());
    }

    TEST_F(fileManagerTest, removeExistingItemFromADirectory) {
        fm.newFile("a.txt", "");
        fm.newFolder("xyz");
        bool val = fm.remove("a.txt");
        ASSERT_EQ(val, !fm.findItem("a.txt"));
    }

    TEST_F(fileManagerTest, removeNonExistingItemFromADirectory) {
        fm.newFile("a.txt", "");
        fm.newFolder("xyz");
        bool val = fm.remove("b.txt");
        ASSERT_EQ(!val, !fm.findItem("b.txt"));
    }

    TEST_F(fileManagerTest, showItemDirectory) {
        fm.openFolder("f1");
        fm.openFolder("f2");
        string exPath = "@/f1/f2";
        ASSERT_EQ(fm.showCurrentFolder(), exPath);
    }
    TEST_F(fileManagerTest, showRootDirectoryPath) {
        string exPath = "@/";
        ASSERT_EQ(fm.showCurrentFolder(), exPath);
    }

    TEST_F(fileManagerTest, NoDuplicateFileCopyToSameDirectory) {
        ASSERT_FALSE(fm.copy("c.txt", "."));
    }

    TEST_F(fileManagerTest, CopyFileToDirectory) {
        bool val =  fm.copy("c.txt", "f2");
        fm.openFolder("f2");
        bool val2 = fm.findItem("c.txt") ? true : false;
        ASSERT_EQ(val, val2);
    }

    TEST_F(fileManagerTest, CopiedFileStillRemainsInOldDirectory) {
        bool val =  fm.copy("c.txt", "f2");
        bool val2 = fm.findItem("c.txt") ? true : false;
        ASSERT_EQ(val, val2);
    }

    TEST_F(fileManagerTest, NoFileDataLossAfterCopy) {
        auto xData = dynamic_cast<File*>(fm.findItem("c.txt"));
        fm.copy("c.txt", "f2");
        fm.openFolder("f2");
        auto yData = dynamic_cast<File*>(fm.findItem("c.txt"));
        ASSERT_EQ(*xData, *yData);
    }

    TEST_F(fileManagerTest, NoFileDataLossAfterCopyInBothFiles) {
        auto xData = dynamic_cast<File*>(fm.findItem("c.txt"));
        fm.copy("c.txt", "f2");
        fm.openFolder("f2");
        auto yData = dynamic_cast<File*>(fm.findItem("c.txt"));
        ASSERT_EQ(*xData, *yData);
    }

    TEST_F(fileManagerTest, NoDuplicateFolderCopyToSameDirectory) {
        ASSERT_FALSE(fm.copy("f2", "."));
    }

    TEST_F(fileManagerTest, CopyFolderToDirectory) {
        bool val =  fm.copy("f2", "f1/f2");
        fm.openFolder("f1/f2");
        bool val2 = fm.findItem("f2") ? true : false;
        ASSERT_EQ(val, val2);
    }

    TEST_F(fileManagerTest, CopiedFolderStillRemainsInOldDirectory) {
        bool val =  fm.copy("f2", "f1/f2");
        bool val2 = fm.findItem("f2") ? true : false;
        ASSERT_EQ(val, val2);
    }

    TEST_F(fileManagerTest, NoDataLossAfterFolderCopy) {
        auto xData = dynamic_cast<Folder*>(fm.findItem("f2"));
        fm.copy("f2", "f1/f2");
        auto yData = dynamic_cast<Folder*>(fm.findItem("f2"));
        ASSERT_EQ(*xData, *yData);
    }

    TEST_F(fileManagerTest, updateFileParentDirectoryAfterCopy) {
        fm.copy("c.txt", "f2");
        fm.openFolder("f2");
        auto node = fm.findItem("c.txt");
        ASSERT_EQ(&*node->parent(), &*fm.getcwd());
    }

    ///////////////////////////
 TEST_F(fileManagerTest, NoDuplicateFileMoveToSameDirectory) {
        ASSERT_FALSE(fm.move("c.txt", "."));
    }

    TEST_F(fileManagerTest, moveFileToDirectory) {
        bool val =  fm.move("c.txt", "f2");
        fm.openFolder("f2");
        bool val2 = fm.findItem("c.txt") ? true : false;
        ASSERT_EQ(val, val2);
    }

    TEST_F(fileManagerTest, movedFileDONotStayInOldDirectory) {
        bool val =  fm.move("c.txt", "f2");
        bool val2 = fm.findItem("c.txt") ? true : false;
        ASSERT_FALSE(val2);
    }

    TEST_F(fileManagerTest, NoFileDataLossAfterMove) {
        auto xData = dynamic_cast<File*>(fm.findItem("c.txt"));
        fm.move("c.txt", "f2");
        fm.openFolder("f2");
        auto yData = dynamic_cast<File*>(fm.findItem("c.txt"));
        ASSERT_EQ(*xData, *yData);
    }

    TEST_F(fileManagerTest, NoFileDataLossAfterMoveInBothFiles) {
        auto xData = dynamic_cast<File*>(fm.findItem("c.txt"));
        fm.move("c.txt", "f2");
        fm.openFolder("f2");
        auto yData = dynamic_cast<File*>(fm.findItem("c.txt"));
        ASSERT_EQ(*xData, *yData);
    }

    TEST_F(fileManagerTest, NoDuplicateFolderMove) {
        ASSERT_FALSE(fm.move("f2", "."));
    }

    TEST_F(fileManagerTest, MoveFolderToNewFolder) {
        bool val =  fm.move("f2", "f1/f2");
        fm.openFolder("f1/f2");
        bool val2 = fm.findItem("f2") ? true : false;
        ASSERT_EQ(val, val2);
    }

    TEST_F(fileManagerTest, MovedFolderRemoveInOldDirectory) {
        bool val =  fm.move("f2", "f1/f2");
        bool val2 = fm.findItem("f2") ? true : false;
        ASSERT_FALSE(val2);
    }

    TEST_F(fileManagerTest, NoDataLossAfterFolderMove) {
        auto xData = dynamic_cast<Folder*>(fm.findItem("f2"));
        fm.move("f2", "f1/f2");
        fm.openFolder("f1/f2");
        auto yData = dynamic_cast<Folder*>(fm.findItem("f2"));
        ASSERT_EQ(*xData, *yData);
    }

    TEST_F(fileManagerTest, updateFileParentDirectoryAfterMove) {
        fm.move("c.txt", "f2");
        fm.openFolder("f2");
        auto node = fm.findItem("c.txt");
        ASSERT_EQ(&*node->parent(), &*fm.getcwd());
    }

}