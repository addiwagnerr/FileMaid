#include "models/DirectoryNode.hpp"

#include <utility>

DirectoryNode::DirectoryNode(
    const std::filesystem::path& path
): path(path) 
{
}

const std::filesystem::path& DirectoryNode::getPath() const {
    return path;
}

std::filesystem::path DirectoryNode::getName() const {
    return path.filename();
}

const std::vector<FileNode>& DirectoryNode::getFiles() const {
    return files;
}

const std::vector<DirectoryNode>& DirectoryNode::getSubdirectories() const {
    return subdirectories;
}

void DirectoryNode::addFile(FileNode file) {
    files.push_back(std::move(file));
}

void DirectoryNode::addSubdirectory(DirectoryNode directory) {
    subdirectories.push_back(std::move(directory));
}

void DirectoryNode::markIncomplete() {
    complete = false;
}

//calculates size of the directory including the files and directories inside of it
std::uintmax_t DirectoryNode::calculateTotalSize() const {
    std::uintmax_t totalSize = 0;

    for (const auto& file : files ){
        totalSize += file.getSize();
    }
    for (const auto& directory : subdirectories ) {
        totalSize += directory.calculateTotalSize();
    }

    return totalSize;
}
//counts all files
std::size_t DirectoryNode::getFileCount() const {
    std::size_t count = files.size();

    for (const auto& directory : subdirectories ) {
        count += directory.getFileCount();
    }
    return count;
}
//counts all directories
std::size_t DirectoryNode::getDirectoryCount() const {
    std::size_t count = subdirectories.size();

    for (const auto& directory : subdirectories ) {
        count += directory.getDirectoryCount();
    }
    return count;
}

bool DirectoryNode::isComplete() const {
    if (!complete) {
        return false;
    }
    for (const auto& directory : subdirectories ) {
        if (!directory.isComplete()) {
            return false;
        }
    }
    return true;
}