#include "credits.hpp"

#include <fstream>
#include <utility>

namespace tumpuk::data {
namespace {
std::string trim(std::string value) {
    constexpr auto whitespace = " \t\r\n";
    const auto first = value.find_first_not_of(whitespace);
    if (first == std::string::npos) return {};
    return value.substr(first, value.find_last_not_of(whitespace) - first + 1);
}
}

std::vector<CreditsPerson> loadCredits(const std::filesystem::path& path) {
    std::vector<CreditsPerson> people;
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line) && people.size() < 96) {
        if (line.compare(0, 3, "\xef\xbb\xbf") == 0) line.erase(0, 3);
        line = trim(std::move(line));
        if (line.empty() || line.front() == '#') continue;
        const auto sep = line.find('|');
        if (sep == std::string::npos) continue;
        auto name = trim(line.substr(0, sep));
        auto nim = trim(line.substr(sep + 1));
        if (!name.empty() && !nim.empty()) people.push_back({std::move(name), std::move(nim)});
    }
    if (people.empty()) people.push_back({"Affan Abyarahman", "245150207111020"});
    return people;
}
}
