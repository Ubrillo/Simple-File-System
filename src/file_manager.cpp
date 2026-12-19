//
// Created by ubril on 17-Dec-26.
//

#include "../include/file_manager.h"

std::pair<string, string> splitPathName(const string&path) {
    size_t slash = path.find_last_of('/');
    string parentPath = (slash == string::npos) ? "." :
        (slash == 0) ? "/" : path.substr(0, slash);

    string name = (slash == string::npos) ? path : path.substr(slash+1);
    if (name.empty() || name == "." || name == "..")
        name = "";
    return {name, parentPath};
}

bool contains(const Node* node, const Folder* f) {
    for (; f; f = f->parent())
        if (f == node) return true;
    return false;
}

bool FileManager::remove(const string &path) {
    auto pair = splitPathName(path);
    if (pair.first.empty()) return false; // "", ".", "..", "/"
    Folder *parent = resolveDirectory(pair.second);
    if (!parent) return false;
    Node* node = parent->find(pair.first);
    if (!node) return false;
    if (contains(node, cwd)) return false; //would delete cwd or an ancestor of it
    parent->remove(pair.first);
    return true;

}

bool FileManager::writeToFile
    (const string &content, const string &path) const {
    File* f = resolveFile(path);
    if (!f) return false;
    f->writeToFile(content);
    return true;
}

string FileManager::showFileContent(const string &path) const {
    File* f = resolveFile(path);
    return (f ?  f->getData() : "file not found!");
}

string FileManager::showInfo(const string& path=".") const {
    Node* node = nullptr;
    if ((node = resolveDirectory(path)))
        return node->properties();
    if ((node = resolveFile(path)))
        return node->properties();
    return "";
}

Node* FileManager::findItem(const string &name) const {
    return cwd->find(name);
}

File* FileManager::newFile(const string &path, const string& content="") const {
    auto pair = splitPathName(path);
    Folder* f = resolveDirectory(pair.second);
    string name = pair.first;
    return (f && !f->find(name) ? f->newFile(pair.first, content) : nullptr);
}

// bool FileManager::addFile(File &file) {
//     cwd->addFile(file);
//     return true;
// }
// bool FileManager::addFolder(Folder &folder) {
//     cwd->addFolder(folder);
//     return false;
// }

void FileManager::closeFolder() { cwd = cwd->closeFolder(); }

string FileManager::properties() const { return cwd->properties(); }

vector<string> split(const string& path) {
    vector<string> parts;
    std::stringstream ss(path);
    string part;
    while (std::getline(ss, part, '/')) {
        if (!part.empty() && part != ".")
            parts.push_back(part);
    }
    return parts;
}

Node* FileManager::resolve(const string &path) const {
    Node* current = (!path.empty() && path[0]=='/') ? root.get() : cwd;
    for (const string &part : split(path)) {
        if (!current->isFolder()) return nullptr;
        Folder *fd = dynamic_cast<Folder*>(current);
        if (part == "..") {
            current = fd->parent() ? fd->parent() : fd;
        }else {
            current = fd->find(part);
            if (!current) return nullptr;
        }
    }
    return current;
}

Folder* FileManager::resolveDirectory(const string &path) const {
    Node* node = resolve(path);
    return (node && node->isFolder()) ? dynamic_cast<Folder*>(node) : nullptr;
}

File* FileManager::resolveFile(const string &path) const {
    auto pair = splitPathName(path);
    if (pair.first.empty()) return nullptr;
    string &name = pair.first;
    Folder *f = resolveDirectory(pair.second);
    Node* node = (f ? f->find(name) : nullptr);
    return (node && !node->isFolder()) ? dynamic_cast<File*>(node) : nullptr;
}

bool FileManager::openFolder(const string &path)  {
    Folder* f = resolveDirectory(path);
    if (!f) return false;
    cwd = f;
    return true;
}

string FileManager::showCurrentFolder() const {
    if (cwd == root.get()) return "/";
    vector<string>names;
    for (const Folder* f = cwd; f->parent(); f = f->parent()) {
        names.push_back(f->getName());
    }
    string path;
    for (vector<string>::reverse_iterator it = names.rbegin();
        it!=names.rend();
        ++it) {
        path += "/" + *it;
    }

    //path += (path.empty()) ? "/" : "";
    return path;
}

bool FileManager::copy( const string &fromPath, const string &toPath) {
    auto pair = splitPathName(fromPath);
    const string name = pair.first;
    Folder* current = resolveDirectory(pair.second);
    Folder* destination = resolveDirectory(toPath);

    if (current && destination) {
        Node* load = current->find(name);
        if (!load) return false;
        if (!load->isFolder()) {
            File *f = dynamic_cast<File*>(load);
            if (destination->find(f->name)) return false;
            destination->addFile(*f);
            return true;
        }
        Folder *f = dynamic_cast<Folder*>(load);
        if (destination->find(f->name)) return false;
        destination->addFolder(*f);
        return true;
    }
    return false;
}

bool FileManager::move(const string &fromPath, const string &toPath) {
    auto pair = splitPathName(fromPath);
    const string name = pair.first;
    Folder* current = resolveDirectory(pair.second);
    Folder* destination = resolveDirectory(toPath);
    if (!current || !destination) return false;

    map<const string, unique_ptr<Node>>::iterator it = current->items.find(name);
    if (it == current->items.end()) return false;
    if (destination->items.count(name)) return false; //check for duplicate
    if (current == destination) return true; //already there
    if (contains(it->second.get(), destination)) return false; //don't move itself/ its own subfolder
    unique_ptr<Node> node = std::move(it->second);
    current->items.erase(it);
    node->root = destination;
    destination->items[name] =  std::move(node);

    return true;
}

string FileManager::list(const string& path = ".") const {
    Folder* f = resolveDirectory(path);
    if (!f) return "ls: no such directory";
    string content;
    for (const auto& pair: f->items) {
        //cout << (pair.second->isFolder() ? "/" : "") << pair.first << "\n";
        content += (pair.second->isFolder() ? "/" : "") + pair.first + "\n";
    }
    return content;
}

bool FileManager::newFolder(const string& path) const {
    auto slash = path.find_last_of('/');
    string parentPath = (slash == string::npos) ? "." :
        (slash == 0) ? "/" : path.substr(0, slash);

    string name = (slash == string::npos) ? path : path.substr(slash+1);
    if (name.empty() || name == "." || name == "..") return false;

    Folder* parent = resolveDirectory(parentPath);
    if (parent->find(name)) return false;
    return parent && parent->newFolder(name);
}