//
// Created by ubril on 17-Dec-26.
//
#include "../include/folder.h"

void Folder::addFile(File &file) {
    unique_ptr<Node>file_ptr(new File(file));
    file_ptr->root = this;
    items.insert({file.name, std::move(file_ptr)});
}

void Folder::addFolder(Folder &folder) {
    unique_ptr<Node>folder_ptr(new Folder(folder));
    folder_ptr->root = this;
    items.insert({folder.name, std::move(folder_ptr)});
}

File* Folder::newFile(const string &name, const string& content="") {
    unique_ptr<Node>smp(new File(name, content, this));
    File* raw = dynamic_cast<File*>(smp.get());
    items.insert({name, std::move(smp)});
    return raw;
}

Folder* Folder::newFolder(const string &name) {
    unique_ptr<Node>smp(new Folder(name, this));
    Folder* raw = dynamic_cast<Folder*>(smp.get());
    //items[name] = std::move(smp);
    items.insert({name, std::move(smp)});
    return raw;
}

bool Folder::remove(const string &name) {
    return items.erase(name);
}

Folder* Folder::closeFolder() const { return root; }

const map<const string, unique_ptr<Node>>& Folder::getItems() const  { return items; }

Node* Folder::find(const string& name) const {
    auto it = items.find(name); //TO-DO: check what iterator is returned into auto
    return it == items.end() ? nullptr : it->second.get();
}

Folder::Folder(const Folder &f):Node(f) {
    for (const auto& pair : f.getItems()) {
        Node* node = pair.second.get();
        if (node->isFolder()) {
            Folder *old = dynamic_cast<Folder*>(node);
            unique_ptr<Node>new_ptr(new Folder(*old));
            new_ptr->root = this;
            items.insert({new_ptr->name, std::move(new_ptr)});
        }
        else {
            const File *oldFile = dynamic_cast<File*>(node);
            unique_ptr<Node>new_ptr(new File(*oldFile));
            new_ptr->root = this;
            items.insert({new_ptr->name, std::move(new_ptr)});
        }
    }
}

Folder& Folder::operator=(const Folder &rhs) {
    if (this == &rhs) return *this;
    Folder tmp(rhs);
    name = rhs.name;
    items.swap(tmp.items);
    for (auto& pair : tmp.items) {
        pair.second->root = this;
    }
    return *this;
}

bool Folder::operator==(const Folder& rhs) const {
    if (items == rhs.getItems() && name == rhs.getName())
        return true;
    return false;
}

string Folder::properties() const  {
    return  "name: " + name +
            "\nroot: " + (root && root->parent() ? root->name : "@/") +
            "\npath: " + path() +
            "\nsize: " + std::to_string(items.size());
}


////////////////////////
string Node::path() const {
    //if (!root) return "*/";
    vector<string>names;
    names.push_back(name);

    for (const Folder* f = root; f && f->parent(); f = f->parent())
        names.push_back(f->name);
    if (names.empty())
        return "@/";

    string path="@";
    for (vector<string>::reverse_iterator it = names.rbegin();
        it != names.rend();
        ++it) {
        path += "/" + *it;
    }
    return path;
}

 size_t Folder::getSize() const{
    return items.size();
}

string File::properties() const {
    return  "name: " + name +
        "\nroot: " + (root && root->parent() ? root->getName() : "/") +
        "\npath: " + path();
}
