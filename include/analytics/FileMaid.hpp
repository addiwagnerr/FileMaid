#pragma once

#include <unordered_map>
#include <vector>

#include "models/DirectoryNode.hpp"
#include "models/CategoryStats.hpp"
#include "models/FileCategory.hpp"

class FileMaid {
    private:
        static void collectStats(
            const DirectoryNode& directory, std::unordered_map<FileCategory, CategoryStats>& stats
        );
    public:
        static std::vector<CategoryStats> analyze(
            const DirectoryNode& root
        );
};