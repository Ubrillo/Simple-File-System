//
// Created by ubril on 11/4/2026.
//

#ifndef FILEMANAGER_FOLDER_H
#define FILEMANAGER_FOLDER_H
#include <map>
#include <memory>
#include "file.h"
#include "node.h"

using std::map;
using std::unique_ptr;

class Folder : public Node{
    friend class FileManager;

private:
    map<const string, unique_ptr<Node>> items{};

public:
    using Node::Node;
    Folder(const Folder&);
    Folder& operator=(const Folder&);
    bool operator==(const Folder&) const;

    void addFile(File&);
    void addFolder(Folder&);
    File* newFile(const string&, const string&);
    Folder* newFolder(const string&);
    const map<const string, unique_ptr<Node>>& getItems() const;
    bool isFolder()  const override {return true;}
    bool remove(const string&);
    Folder* closeFolder() const;
    Node* find(const string&) const;
    string properties() const override;
    size_t getSize() const;
};
///////////////////
#endif //FILEMANAGER_FOLDER_H