#include <iostream>
#include <filesystem>
#include <iomanip>
#include <string>

#include "models/DirectoryNode.hpp"
#include "scanner/DirectoryScanner.hpp"

int main () {
    std::string input;

    std::cout << "FileMaid\n";
    std::cout << "Enter a directory path: ";

    std::getline(std::cin, input);

    std::filesystem::path path(input);

    DirectoryScanner scanner;

    std::cout << "\nScanning Directory\n";

    DirectoryNode root = scanner.scanDirectory(path);

    std::uintmax_t totalBytes = root.calculateTotalSize();

    double totalMB = totalBytes / 1000000.0;
    double totalGB = totalBytes / 1000000000.0;

    std::cout << "\n    Results    \n";

    std::cout << "Directory: "
              << root.getPath() << '\n';

    std::cout << "Total files: "
              << root.getFileCount() << '\n';

    std::cout << "Total Directories: "
              << root.getDirectoryCount() << '\n';

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Total MB: "
              << totalMB << '\n';

    std::cout << "Total GB: "
              << totalGB << '\n';

    std::cout << "Scan complete: "
              << (root.isComplete() ? "Yes" : "No")
              << '\n';

    return root.isComplete() ? 0 : 1;

}