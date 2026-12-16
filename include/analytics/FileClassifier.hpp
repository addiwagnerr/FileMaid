#pragma once

#include <string>

#include "models/FileNode.hpp"
#include "models/FileCategory.hpp"

class FileClassifier {
    public:
        static FileCategory classifyFile(const FileNode& file);
        static std::string getCategoryName(FileCategory category);
};