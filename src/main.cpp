#include <iostream>
#include <filesystem>
#include <iomanip>
#include <string>

#include "models/DirectoryNode.hpp"
#include "scanner/DirectoryScanner.hpp"
#include "analytics/FileMaid.hpp"
#include "analytics/FileClassifier.hpp"

int main () {
    std::string input;

    std::cout << "FileMaid\n";
    std::cout << "Enter a directory path: ";

    std::getline(std::cin, input);

    std::filesystem::path path(input);

    DirectoryScanner scanner;

    std::cout << "\nScanning Directory\n";

    DirectoryNode root = scanner.scanDirectory(path);
    auto results = FileMaid::analyze(root);

    std::uintmax_t totalBytes = root.calculateTotalSize();

    double totalGB = totalBytes / 1000000000.0;

    std::cout << "\n    Results    \n";

    std::cout << "Total files: "
              << root.getFileCount() << '\n';

    std::cout << "Total Directories: "
              << root.getDirectoryCount() << '\n';

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Total Storage: "
              << totalGB << " GB\n";

    if (!root.isComplete()) {
        std::cout << "\nWe couldn't read some of your files, results may not be accurate :(.\n";
    }

    std::cout << "\n   Storage Breakdown   \n\n";

    std::cout << std::left
              << std::setw(36) << "Category"
              << std::setw(12) << "Files"
              << std::setw(15) << "Size (GB)"
              << "Percentage\n";

    std::cout << std::string(75,'-') << '\n';

    for (const auto& stats : results) {
        double sizeGB = stats.totalSize / 1000000000.0;
        std::cout << std::left
                  << std::setw(36)
                  << FileClassifier::getCategoryName(stats.category)
                  << std::setw(12) << stats.fileCount
                  << std::setw(15) << sizeGB
                  << stats.percentage << "%\n";
    }
    return root.isComplete() ? 0 : 1;
}