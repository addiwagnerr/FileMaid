#pragma once

#include <filesystem>
#include <vector>
#include <cstdint>
#include <cstddef>

#include "FileNode.hpp"

class DirectoryNode {
    private:
        std::filesystem::path path;
        std::vector<FileNode> files;
        std::vector<DirectoryNode> subdirectories;
        bool complete = true;

    public:
        explicit DirectoryNode(const std::filesystem::path& path);

        const std::filesystem::path& getPath() const;
        std::filesystem::path getName() const;

        const std::vector<FileNode>& getFiles() const;
        const std::vector<DirectoryNode>& getSubdirectories() const;

        //directory
        void addFile(FileNode file);
        void addSubdirectory(DirectoryNode directory);
        void markIncomplete();
        
        //calculations
        std::uintmax_t calculateTotalSize() const;
        std::size_t getFileCount() const;
        std::size_t getDirectoryCount() const;
        bool isComplete() const;
};