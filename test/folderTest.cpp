//
// Created by ubril on 26-Dec-26.
//
#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../include/file.h"
#include "../include/folder.h"
#include "../src/folder.cpp"


TEST_CASE("Folder") {
    Folder folder{"folder"};

    SECTION("stores given name") {
        REQUIRE(folder.getName() == "folder");
    }

    SECTION("initial parent is nullptr") {
        REQUIRE(folder.parent() == nullptr);
    }

    SECTION("initial content is empty") {
        REQUIRE(folder.getSize() == 0);
    }

    SECTION("store a given parent") {
        Folder parent{"parent"};
        Folder* fp = &parent;
        parent.addFolder(folder);
        Node* node = parent.find("folder");
        auto folder = dynamic_cast<Folder*>(node);
        REQUIRE(folder->parent() == fp);
    }

    SECTION("store a file") {
        File file("file"), f2("file2");
        folder.addFile(file);
        folder.addFile(f2);
        REQUIRE(folder.find("file")->getName() == "file");
    }

    SECTION("store a folder") {
        Folder f1{"f1"}, f2{"f2"};
        folder.addFolder(f2);
        folder.addFolder(f1);
        REQUIRE(folder.find("f1")->getName() == "f1");
    }

    SECTION("find non-existent item") {
        File file("file");
        folder.addFile(file);
        REQUIRE(folder.find("file1") == nullptr);
    }

    SECTION("find existent file") {
        File file("file");
        folder.addFile(file);
        REQUIRE(folder.find("file")->getName() == "file");
    }

    SECTION("create and store new file with content") {
        folder.newFile("f1", "data");
        REQUIRE(folder.find("f1")->getName() == "f1");
    }

    SECTION("create and store new folder") {
        folder.newFolder("f1");
        REQUIRE(folder.find("f1")->getName() == "f1");
    }

    SECTION("closes a folder") {
        Folder parent{"parent"};
        Folder* fp = &parent;
        Folder f1{"f1", fp};
        REQUIRE(f1.closeFolder() == fp);
    }

    SECTION("keep items count") {
        Folder f1{"f1"}, f2{"f2"};
        folder.addFolder(f2);
        folder.addFolder(f1);
        REQUIRE(folder.getSize() == 2);
    }

    SECTION("show folder path") {
        Folder parent2{"parent2"}, parent{"parent1"};
        parent2.addFolder(parent);
        auto *fp = dynamic_cast<Folder*>(parent2.find("parent1"));
        fp->addFolder(folder);
        fp = dynamic_cast<Folder*>(fp->find("folder"));
        folder = *fp;
        REQUIRE(fp->path() == "/parent1/folder");
    }
}

TEST_CASE("stores given parent during construction") {
    Folder parent{"parent"};
    Folder child{"child", &parent};
    REQUIRE(child.parent() == &parent);
}

