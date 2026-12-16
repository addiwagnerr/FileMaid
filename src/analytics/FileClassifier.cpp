#include "analytics/FileClassifier.hpp"

#include <unordered_map>
#include <algorithm>
#include <cctype>
#include <string>

FileCategory FileClassifier::classifyFile(const FileNode& file) {
    static const std::unordered_map<std::string, FileCategory> extensionMap = {
        {".pdf", FileCategory::Document},
        {".doc", FileCategory::Document},
        {".docx", FileCategory::Document},
        {".txt", FileCategory::Document},
        {".rtf", FileCategory::Document},
        {".xlsx", FileCategory::Document},
        {".xls", FileCategory::Document},
        {".ppt", FileCategory::Document},
        {".pptx", FileCategory::Document},
        {".csv", FileCategory::Document},
        {".pages", FileCategory::Document},
        {".md", FileCategory::Document},

        {".jpg", FileCategory::Image},
        {".jpeg", FileCategory::Image},
        {".png", FileCategory::Image},
        {".gif", FileCategory::Image},
        {".bmp", FileCategory::Image},
        {".svg", FileCategory::Image},
        {".webp", FileCategory::Image},
        {".heic", FileCategory::Image},
        {".tiff", FileCategory::Image},

        {".mp4", FileCategory::Video},
        {".mov", FileCategory::Video},
        {".avi", FileCategory::Video},
        {".mkv", FileCategory::Video},
        {".wmv", FileCategory::Video},
        {".webm", FileCategory::Video},
        {".m4v", FileCategory::Video},

        {".mp3", FileCategory::Audio},
        {".wav", FileCategory::Audio},
        {".flac", FileCategory::Audio},
        {".aac", FileCategory::Audio},
        {".m4a", FileCategory::Audio},
        {".ogg", FileCategory::Audio},

        {".zip", FileCategory::Archive},
        {".rar", FileCategory::Archive},
        {".tar", FileCategory::Archive},
        {".7z", FileCategory::Archive},
        {".gz", FileCategory::Archive},
        {".bz2", FileCategory::Archive},

        {".msi", FileCategory::Installer},
        {".pkg", FileCategory::Installer},
        {".msix", FileCategory::Installer},

        {".tmp", FileCategory::Temporary},
        {".temp", FileCategory::Temporary},

        {".cache", FileCategory::Cache},

        {".exe", FileCategory::Application},

        {".dll", FileCategory::System},
        {".sys", FileCategory::System},
        {".dylib", FileCategory::System},
        {".so", FileCategory::System},

        {".c", FileCategory::Development},
        {".cpp", FileCategory::Development},
        {".h", FileCategory::Development},
        {".hpp", FileCategory::Development},
        {".java", FileCategory::Development},
        {".py", FileCategory::Development},
        {".js", FileCategory::Development},
        {".ts", FileCategory::Development},
        {".html", FileCategory::Development},
        {".css", FileCategory::Development},
        {".sql", FileCategory::Development},
        {".rs", FileCategory::Development},
        {".swift", FileCategory::Development},
    };

    auto utf8 = file.getExtension().u8string();
    std::string extension(utf8.begin(), utf8.end());

    std::transform(extension.begin(), extension.end(), extension.begin(), [](unsigned char c){
        return static_cast<char>(std::tolower(c));
    });
    
    auto iterator = extensionMap.find(extension);

    if (iterator != extensionMap.end()) {
        return iterator->second;
    }

    return FileCategory::Unknown;
}

std::string FileClassifier::getCategoryName(
    FileCategory category
) {
    switch (category) {
        case FileCategory::Document:
            return "Documents";

        case FileCategory::Image:
            return "Images";
        
        case FileCategory::Video:
            return "Videos";

        case FileCategory::Audio:
            return "Audio";

        case FileCategory::Archive:
            return "Compressed Files";

        case FileCategory::Installer:
            return "Install Files";

        case FileCategory::Temporary:
            return "Temporary Files";

        case FileCategory::Cache:
            return "Cached Data";

        case FileCategory::Application:
            return "Apps";

        case FileCategory::System:
            return "System Files";

        case FileCategory::Development:
            return "Development Files";

        case FileCategory::Unknown:
            return "Other Files";

        default:
            return "Other Files";
    }
}