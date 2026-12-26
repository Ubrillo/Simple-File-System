//
// Created by ubril on 25-Dec-26.
//

#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../include/file.h"
#include "../include/folder.h"
#include "../src/folder.cpp"

TEST_CASE("File") {
    File file{"file"};

    SECTION("stores given name") {
        REQUIRE(file.getName() == "file");
    }

    SECTION("initial file content is empty") {
        REQUIRE(file.getData() == "");
    }

    SECTION("initial parent is nullptr") {
        REQUIRE(file.parent() == nullptr);
    }

    SECTION("stores given content") {
        File file{"file", "content1"};
        REQUIRE(file.getData() == "content1");
    }

    SECTION("stores given parent during construction") {
        Folder f{"folder"};
        Folder *fp = &f;
        File file{"file", "content1", fp};
        REQUIRE(file.parent() == fp);
    }

    SECTION("stores written data") {
        file.writeToFile("hello!");
        REQUIRE(file.getData() == "hello!");
    }

}