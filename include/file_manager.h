//
// Created by ubril on 11/10/2026.
//
#ifndef FILEMANAGER_FILE_MANAGER_H
#define FILEMANAGER_FILE_MANAGER_H
#include <iostream>
#include <sstream>
#include <vector>
#include "file_system.h"
#include "folder.h"

class FileManager : public FileSystem {

private:
    unique_ptr<Folder> root{};
    Folder* cwd{};

    Node* resolve(const string&) const;
    Folder* resolveDirectory(const string&) const;
    File* resolveFile(const string&) const;
    bool addFile(File &file);
    bool addFolder(Folder &folder);

public:
    FileManager() : root(new Folder("@")), cwd(root.get()){}
    Folder* newFolder(const string&) const override;
    File* newFile(const string&, const string&) const override;
    bool openFolder(const string&)  override;
    void closeFolder();
    bool remove(const string&) override;
    string properties() const;
    //bool cd(const string&);
    string showCurrentFolder() const override;
    bool copy(const string&, const string&) override;
    bool move(const string&, const string&) override;
    string list(const string&) const override;
    //bool mkdir(const string&) const;
    string info() const;

    bool writeToFile(const string&, const string&) const override;
    string showFileContent(const string&) const override;
    string showInfo(const string&) const;
    //string showItemPath(const string& name) const override;
    Node* findItem(const string&) const override;

    unique_ptr<Folder>& getRootFolder(){ return root; }
    Folder* getcwd() { return cwd; }

};
#endif //FILEMANAGER_FILE_MANAGER_H