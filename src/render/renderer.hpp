#pragma once

#include "../core/config.hpp"
#include "../core/game.hpp"
#include <algorithm>
#include <string>
#include <string_view>

namespace tumpuk {
namespace render {

struct Color {
    float r, g, b, a = 1;
};

inline constexpr Color paper = {241 / 255.0f, 241 / 255.0f, 250 / 255.0f};
inline constexpr Color muted = {173 / 255.0f, 179 / 255.0f, 203 / 255.0f};
inline constexpr Color mint = {129 / 255.0f, 230 / 255.0f, 205 / 255.0f};
inline constexpr Color ink = {15 / 255.0f, 23 / 255.0f, 39 / 255.0f};
inline constexpr Color violet = {184 / 255.0f, 168 / 255.0f, 255 / 255.0f};
inline constexpr Color logoBase = {38 / 255.0f, 49 / 255.0f, 73 / 255.0f};
inline constexpr Color blush = {255 / 255.0f, 169 / 255.0f, 157 / 255.0f};

inline constexpr float arenaLeft = 350, arenaX = 802;
inline constexpr float homeMargin = 64, homeGutter = 40;
inline constexpr float previewHold = 1.25f, previewResetTime = 0.75f;
inline constexpr float pi = 3.14159265f, previewTurnRate = 0.45f;
inline constexpr int previewLayers = 5;

constexpr Color color(unsigned int rgb, float a = 1) {
    return {((rgb >> 16) & 255) / 255.0f,
            ((rgb >> 8) & 255) / 255.0f,
            (rgb & 255) / 255.0f, a};
}
inline Color fade(Color c, float a) { c.a = a; return c; }
inline Color tint(Color c, float factor) {
    return {std::min(1.0f, c.r * factor), std::min(1.0f, c.g * factor),
            std::min(1.0f, c.b * factor), c.a};
}
constexpr Color mix(Color from, Color to, float t) {
    return {from.r + (to.r - from.r) * t,
            from.g + (to.g - from.g) * t,
            from.b + (to.b - from.b) * t,
            from.a + (to.a - from.a) * t};
}

void initFont();
void rect(float x, float y, float w, float h, Color c);
void roundRect(float x, float y, float w, float h, float r, Color c);
void blockButton(float x, float y, float w, float h, float depth, Color face);
void glow(float x, float y, float rx, float ry, Color c);
void gradient(bool home);
float textWidth(std::string_view text, float size, bool bold = false, float tracking = 0);
void text(float x, float baseline, std::string_view value, float size, Color c = paper,
          bool bold = false, float tracking = 0);
void center(float x, float y, std::string_view value, float size, Color c = paper, bool bold = false);
std::string fitText(std::string value, float size, float width, bool bold = false);
float previewOffset(const Round& round);
void cuboid(const Block& block, float rotation = 0, Axis axis = Axis::X);
void footprint(const Block& block, Color edge);
void baseGrid();
void beginScene(float x, float y, float size, float camera, float time, bool preview);
void endScene();
void towerPreview(const Round& round, float time, float hold);
void towerLive(const Round& round);
void brandMark(float x, float y, float size);
void crown(float x, float y);

}
}
