#pragma once 

#include <filesystem>

#include "models/DirectoryNode.hpp"
#include "models/FileNode.hpp"

class DirectoryScanner {
    private:
        void scanFile(
            const std::filesystem::directory_entry& entry, DirectoryNode& directory
        ) const;

    public:
        DirectoryNode scanDirectory(
            const std::filesystem::path& path
        ) const;
};