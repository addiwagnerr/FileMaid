#include "scanner/DirectoryScanner.hpp"
#include "analytics/FileClassifier.hpp"

#include <iostream>
#include <system_error>
#include <utility>

void DirectoryScanner::scanFile(
    const std::filesystem::directory_entry& entry, DirectoryNode& directory
) const {
    std::error_code ec;

    std::uintmax_t size = entry.file_size(ec);



    if (ec) {
        std::cerr << "Couldn't receive file size: "
                  << entry.path() << " - "
                  << ec.message() << "\n";
        directory.markIncomplete();
        return;
    }

    auto lastModified = entry.last_write_time(ec);

    if (ec) {
        std::cerr << "Couldn't receive last modification time: "
                  << entry.path() << " - "
                  << ec.message() << '\n';
        directory.markIncomplete();
        return;
    }
    
    FileNode file(entry.path(), size, lastModified);

    file.setCategory(FileClassifier::classifyFile(file));

    directory.addFile(std::move(file));
}

DirectoryNode DirectoryScanner::scanDirectory(
    const std::filesystem::path& path 
) const {
    DirectoryNode directory(path);

    std::error_code ec;

    auto status = std::filesystem::symlink_status(path, ec);

    if (ec || !std::filesystem::is_directory(status)) {
        std::cerr << "Couldn't scan directory: "
                  << path << " - "
                  <<(ec ? ec.message() : "Not a directory")
                  << '\n';
        directory.markIncomplete();
        return directory;
    }

    std::filesystem::directory_iterator iterator(path, ec);
    std::filesystem::directory_iterator end;

    if (ec) {
        std::cerr << "Couldn't reach directory: "
                  << path << " - "
                  << ec.message() << '\n';
        directory.markIncomplete();
        return directory;
    }

    while (iterator != end) {
        const auto& entry = *iterator;

        auto entryStatus = entry.symlink_status(ec);

        if (ec) {
            directory.markIncomplete();
        }
        else if (std::filesystem::is_symlink(entryStatus)) {
        }
        else if (std::filesystem::is_directory(entryStatus)) {
            DirectoryNode subdirectory = scanDirectory(entry.path());
            directory.addSubdirectory(std::move(subdirectory));
        }
        else if (std::filesystem::is_regular_file(entryStatus)) {
            scanFile(entry, directory);
        }

        iterator.increment(ec);

        if (ec) {
            directory.markIncomplete();
            break;
        }
    }

    return directory;
}

