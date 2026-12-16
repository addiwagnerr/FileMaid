#include "models/FileNode.hpp"

FileNode::FileNode(
    const std::filesystem::path& path,
    std::uintmax_t size,
    std::filesystem::file_time_type lastModified
): path(path), size(size), lastModified(lastModified)
{
}

const std::filesystem::path& FileNode::getPath() const {
    return path;
}

std::filesystem::path FileNode::getFileName() const {
    return path.filename();
}

std::filesystem::path FileNode::getExtension() const {
    return path.extension();
}

std::uintmax_t FileNode::getSize() const {
    return size;
}

std::filesystem::file_time_type FileNode::getLastModified() const {
    return lastModified;
}

FileCategory FileNode::getCategory() const {
    return category;
}

void FileNode::setCategory(FileCategory category) {
    this->category = category;
}

void FileNode::setRiskLevel(RiskLevel riskLevel) {
    this->risklevel = riskLevel;
}