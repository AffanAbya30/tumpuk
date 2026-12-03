#pragma once

#include <filesystem>

namespace tumpuk::data {
std::filesystem::path scoreLocation(const std::filesystem::path& exeFolder);
int loadBestScore(const std::filesystem::path& scoreFile);
void saveBestScore(const std::filesystem::path& scoreFile, int score);
}
