#pragma once

#include <filesystem>
#include <cstdint>

#include "FileCategory.hpp"
#include "RiskLevel.hpp"

class FileNode {
    private:
    std::filesystem::path path;
    std::uintmax_t size;
    std::filesystem::file_time_type lastModified;
    FileCategory category = FileCategory::Unknown;
    RiskLevel risklevel = RiskLevel::Unknown;

    public:
    FileNode(
        const std::filesystem::path& path,
        std::uintmax_t size,
        std::filesystem::file_time_type lastModified
    );

    const std::filesystem::path& getPath() const;
    std::filesystem::path getFileName() const;
    std::filesystem::path getExtension() const;
    std::uintmax_t getSize() const;
    std::filesystem::file_time_type getLastModified() const;
    FileCategory getCategory() const;
    RiskLevel getRiskLevel() const;

    void setCategory(FileCategory category);
    void setRiskLevel(RiskLevel riskLevel);
};

