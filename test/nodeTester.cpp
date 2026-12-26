//
// Created by ubril on 23-Dec-26.
//

#include "../include/node.h"
#include "../include/folder.h"
#include "../src/folder.cpp"
#include <gtest/gtest.h>


struct MockNode: public Node {
    using Node::Node;
    bool isFolder() const override{ return false; }
    string getName() const { return name; }
    Folder* parent() const { return root; }
    string properties() const override { return "mnp"; }
    //string path(){}
};

struct nodeTester : public testing::Test{
    protected:
        MockNode node{"file", nullptr};

    public:
        nodeTester() {}
        ~nodeTester() override {}
        void SetUp() override {

        }
        void TearDown() override {}
};

TEST_F(nodeTester, initialNodeParentIsNull) {
    MockNode node{"node"};
    ASSERT_EQ(node.parent(), nullptr);
}

TEST_F(nodeTester, storeGivenName) {
    ASSERT_EQ(node.getName(), "file");
}

TEST_F(nodeTester, checkNodeType) {
    ASSERT_FALSE(node.isFolder());
}

TEST_F(nodeTester, storeNodeProperties) {
    ASSERT_EQ(node.properties(), "mnp");
}

TEST_F(nodeTester, storeParentNode) {
    Folder fxx{"folder"};
    Folder* f = &fxx;
    MockNode item{"file", f};
    ASSERT_EQ(item.parent()->getName(), "folder");
}