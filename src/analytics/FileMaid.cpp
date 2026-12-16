#include "analytics/FileMaid.hpp"

#include <algorithm>

void FileMaid::collectStats(
    const DirectoryNode& directory, std::unordered_map<FileCategory, CategoryStats>& stats
) {
    for (const auto& file : directory.getFiles()) {
        FileCategory category = file.getCategory();

        CategoryStats& categoryStats = stats[category];

        categoryStats.category = category;
        categoryStats.totalSize += file.getSize();
        categoryStats.fileCount++;
    }
    for (const auto& subdirectory : directory.getSubdirectories()) {
        collectStats(subdirectory, stats);
    }
}
    std::vector<CategoryStats> FileMaid::analyze(
        const DirectoryNode& root
    ) {
        std::unordered_map<FileCategory, CategoryStats> stats;
        std::vector<CategoryStats> results;
        std::uintmax_t totalSize = 0;
        collectStats(root, stats);

        for (const auto& [category, data] : stats) {
            totalSize += data.totalSize;
        }

        results.reserve(stats.size());

        for (auto& [category, data] : stats) {
            if (totalSize > 0) {
                data.percentage = (static_cast<double>(data.totalSize) / static_cast<double>(totalSize)) * 100.0;
            }
            results.push_back(data);
        }
        
        std::sort(results.begin(), results.end(), [](const CategoryStats& a, const CategoryStats& b) {
            return a.totalSize > b.totalSize;
        });
        return results;
    }
