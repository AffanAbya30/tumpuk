#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace tumpuk {

struct CreditsPerson {
    std::string name, nim;
};

namespace data {
std::vector<CreditsPerson> loadCredits(const std::filesystem::path& file);
}
}
