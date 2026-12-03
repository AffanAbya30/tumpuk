#include "score_store.hpp"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <system_error>

namespace tumpuk::data {

std::filesystem::path scoreLocation(const std::filesystem::path& exeFolder) {
#ifdef _WIN32
    if (const wchar_t* root = _wgetenv(L"LOCALAPPDATA"))
        return std::filesystem::path(root) / L"Tumpuk" / L"score.txt";
#else
    if (const char* root = std::getenv("XDG_DATA_HOME"); root && *root)
        return std::filesystem::path(root) / "Tumpuk" / "score.txt";
    if (const char* home = std::getenv("HOME"); home && *home)
        return std::filesystem::path(home) / ".local" / "share" / "Tumpuk" / "score.txt";
#endif
    return exeFolder / "score.txt";
}

int loadBestScore(const std::filesystem::path& scoreFile) {
    std::ifstream file(scoreFile);
    int stored = 0;
    if (file >> stored) return std::clamp(stored, 0, 10000000);
    return 0;
}

void saveBestScore(const std::filesystem::path& scoreFile, int score) {
    std::error_code ec;
    const auto parent = scoreFile.parent_path();
    if (!parent.empty()) std::filesystem::create_directories(parent, ec);
    if (std::ofstream file(scoreFile); file) file << score << '\n';
}
}
