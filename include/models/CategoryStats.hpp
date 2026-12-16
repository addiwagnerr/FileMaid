#pragma once

#include <cstdint>
#include <cstddef>

#include "FileCategory.hpp"

struct CategoryStats {
    FileCategory category = FileCategory::Unknown;

    std::uintmax_t totalSize = 0;
    std::size_t fileCount = 0;

    double percentage = 0.0;
};