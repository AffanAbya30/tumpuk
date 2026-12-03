#include "renderer.hpp"
#include "../platform/gl_api.hpp"

#include <array>
#include <algorithm>
#include <cmath>
#include <vector>

namespace tumpuk {
namespace render {
namespace {
struct Glyph { int u, v, w, h, left, top, advance; };
#include "assets/home_font_atlas.inc"

GLuint fontTex = 0;
constexpr GLdouble floorPlane[]{0, 1, 0, 0};

void shade(Color c) { glColor4f(c.r, c.g, c.b, c.a); }
int glyph(unsigned char ch, bool bold) {
    return (bold ? 95 : 0) + (ch >= 32 && ch <= 126 ? ch : '?') - 32;
}
struct BlockStyle {
    Color bottom, top;
    float height = blockH;
    bool outline = true;
};
void quad3(Color c, float ax, float ay, float az, float bx, float by, float bz,
           float cx, float cy, float cz, float dx, float dy, float dz) {
    shade(c);
    glBegin(GL_QUADS);
    glVertex3f(ax, ay, az); glVertex3f(bx, by, bz);
    glVertex3f(cx, cy, cz); glVertex3f(dx, dy, dz);
    glEnd();
}
void blockSide(const BlockStyle& style, float light, float ax, float az, float bx, float bz) {
    const float y = style.height * 0.5f;
    glBegin(GL_QUADS);
    shade(tint(style.bottom, light));
    glVertex3f(ax, -y, az); glVertex3f(bx, -y, bz);
    shade(tint(style.top, light));
    glVertex3f(bx, y, bz); glVertex3f(ax, y, az);
    glEnd();
}
void cuboidImpl(const Block& b, const BlockStyle& style, float rotation = 0, Axis axis = Axis::X) {
    glPushMatrix();
    glTranslatef(b.x, b.y + style.height * 0.5f, b.z);
    if (rotation != 0)
        glRotatef(rotation, axis == Axis::X ? 0.0f : 1.0f, 0,
                  axis == Axis::X ? 1.0f : 0.0f);
    const float x = b.w * 0.5f, y = style.height * 0.5f, z = b.d * 0.5f;
    const Color top = style.outline ? tint(style.top, 1.11f) : mix(style.top, paper, 0.12f);
    quad3(top, -x, y, -z, x, y, -z, x, y, z, -x, y, z);
    quad3(tint(style.bottom, 0.57f), -x, -y, -z, -x, -y, z,
          x, -y, z, x, -y, -z);
    blockSide(style, 0.82f, -x, z, x, z);
    blockSide(style, 0.68f, x, -z, x, z);
    blockSide(style, 0.62f, -x, z, -x, -z);
    blockSide(style, 0.74f, -x, -z, x, -z);
    if (style.outline) {
        shade(fade(tint(style.top, 1.22f), 0.54f));
        glBegin(GL_LINE_LOOP);
        glVertex3f(-x, y + 0.001f, -z); glVertex3f(x, y + 0.001f, -z);
        glVertex3f(x, y + 0.001f, z); glVertex3f(-x, y + 0.001f, z);
        glEnd();
    }
    glPopMatrix();
}
constexpr std::array<Color, 12> palette{
    color(0x696897), color(0x8C83D3), color(0x9C91E5), color(0xBAA1ED),
    color(0xD5A5E6), color(0xE9AADB), color(0xF2B8C8), color(0xF9C4AE),
    color(0xF1D0A9), color(0xCEDCB2), color(0xA9DDC9), color(0x91CCDA)
};
}

void initFont() {
    std::vector<unsigned char> pixels;
    pixels.reserve(atlasW * atlasH);
    for (std::size_t i = 0; i < sizeof(atlasRle); i += 2)
        pixels.insert(pixels.end(), atlasRle[i], atlasRle[i + 1]);
    glGenTextures(1, &fontTex);
    glBindTexture(GL_TEXTURE_2D, fontTex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_ALPHA, atlasW, atlasH, 0,
                 GL_ALPHA, GL_UNSIGNED_BYTE, pixels.data());
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthFunc(GL_LEQUAL);
}
void rect(float x, float y, float w, float h, Color c) {
    shade(c);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y);
    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}
void roundRect(float x, float y, float w, float h, float r, Color c) {
    r = std::min({r, w * 0.5f, h * 0.5f});
    shade(c);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x + w * 0.5f, y + h * 0.5f);
    const std::array<float, 4> xs{x + w - r, x + w - r, x + r, x + r};
    const std::array<float, 4> ys{y + r, y + h - r, y + h - r, y + r};
    for (int corner = 0; corner < 4; ++corner) {
        for (int s = 0; s <= 8; ++s) {
            const float a = (-90.0f + corner * 90.0f + s * 11.25f) * pi / 180;
            glVertex2f(xs[corner] + r * std::cos(a), ys[corner] + r * std::sin(a));
        }
    }
    glVertex2f(x + w - r, y);
    glEnd();
}
void blockButton(float x, float y, float w, float h, float depth, Color face) {
    rect(x, y, w, h, tint(face, 0.56f));
    rect(x, y, w - 4, h - depth, face);
    rect(x, y, w - 4, 2, tint(face, 1.35f));
    rect(x + w - 4, y, 4, h - depth, tint(face, 0.79f));
    rect(x + 3, y + h - depth + 1, w - 10, 1, tint(face, 0.72f));
}
void glow(float x, float y, float rx, float ry, Color c) {
    glBegin(GL_TRIANGLE_FAN);
    shade(c); glVertex2f(x, y);
    shade(fade(c, 0));
    for (int i = 0; i <= 64; ++i) {
        const float a = 2 * pi * i / 64;
        glVertex2f(x + rx * std::cos(a), y + ry * std::sin(a));
    }
    glEnd();
}
void gradient(bool home) {
    glBegin(GL_QUADS);
    shade(home ? tint(logoBase, 0.63f) : color(0x12192D));
    glVertex2f(0, 0); glVertex2f(screenW, 0);
    shade(home ? tint(logoBase, 0.45f) : color(0x131324));
    glVertex2f(screenW, screenH); glVertex2f(0, screenH);
    glEnd();
    glow(886, 347, 576, 374, home ? fade(violet, 0.14f) : color(0x6554AA, 0.27f));
    glow(997, 585, 363, 157, home ? fade(violet, 0.08f) : color(0x534A8C, 0.20f));
    for (int x = 528; x < 1234; x += 31)
        for (int y = 118; y < 645; y += 31)
            rect(static_cast<float>(x), static_cast<float>(y), 1.5f, 1.5f, color(0xA2A2C4, 0.12f));
}
float textWidth(std::string_view text, float size, bool bold, float tracking) {
    float width = 0;
    for (unsigned char ch : text) {
        if ((ch & 0xc0) == 0x80) continue;
        width += glyphData[glyph(ch, bold)].advance * size / (16.0f * fontMaster) + tracking;
    }
    return std::max(0.0f, width - tracking);
}
void text(float x, float baseline, std::string_view value, float size, Color c,
          bool bold, float tracking) {
    const float scale = size / fontMaster;
    glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, fontTex); shade(c);
    glBegin(GL_QUADS);
    for (unsigned char ch : value) {
        if ((ch & 0xc0) == 0x80) continue;
        const auto& g = glyphData[glyph(ch, bold)];
        if (g.w > 0 && g.h > 0) {
            const float x0 = x + (g.left - 1) * scale, y0 = baseline + (g.top - 1) * scale;
            const float x1 = x0 + (g.w + 2) * scale, y1 = y0 + (g.h + 2) * scale;
            const float u0 = (g.u - 1.0f) / atlasW, v0 = (g.v - 1.0f) / atlasH;
            const float u1 = (g.u + g.w + 1.0f) / atlasW, v1 = (g.v + g.h + 1.0f) / atlasH;
            glTexCoord2f(u0, v0); glVertex2f(x0, y0);
            glTexCoord2f(u1, v0); glVertex2f(x1, y0);
            glTexCoord2f(u1, v1); glVertex2f(x1, y1);
            glTexCoord2f(u0, v1); glVertex2f(x0, y1);
        }
        x += g.advance * scale / 16.0f + tracking;
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
}
void center(float x, float y, std::string_view value, float size, Color c, bool bold) {
    text(x - textWidth(value, size, bold) * 0.5f, y, value, size, c, bold);
}
std::string fitText(std::string value, float size, float width, bool bold) {
    if (textWidth(value, size, bold) <= width) return value;
    while (!value.empty() && textWidth(value + "...", size, bold) > width) value.pop_back();
    return value + "...";
}
void cuboid(const Block& b, float rotation, Axis axis) {
    const auto index = static_cast<std::size_t>(b.tint) % palette.size();
    const Color top = palette[index];
    const Color bottom = b.tint == 0 ? tint(top, 0.90f) : palette[(index + palette.size() - 1) % palette.size()];
    cuboidImpl(b, {bottom, top}, rotation, axis);
}
void footprint(const Block& b, Color edge) {
    const float x = b.w * 0.5f, z = b.d * 0.5f, y = b.y + blockH + 0.009f;
    shade(edge);
    glBegin(GL_LINE_LOOP);
    glVertex3f(b.x - x, y, b.z - z); glVertex3f(b.x + x, y, b.z - z);
    glVertex3f(b.x + x, y, b.z + z); glVertex3f(b.x - x, y, b.z + z);
    glEnd();
}
void baseGrid() {
    quad3(color(0x21263C), -4.0f, -0.015f, -4.0f, 4.0f, -0.015f, -4.0f,
          4.0f, -0.015f, 4.0f, -4.0f, -0.015f, 4.0f);
    for (int i = -6; i <= 6; ++i) {
        const float a = i * 0.65f;
        shade(color(0x7984A7, i == 0 ? 0.46f : 0.22f));
        glBegin(GL_LINES);
        glVertex3f(a, 0, -4.0f); glVertex3f(a, 0, 4.0f);
        glVertex3f(-4.0f, 0, a); glVertex3f(4.0f, 0, a);
        glEnd();
    }
}
void beginScene(float x, float y, float size, float camera, float time, bool preview) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(size, -size, size);
    glRotatef(35.264f, 1, 0, 0);
    glRotatef(-45.0f + (preview ? 5.5f * std::sin(time * previewTurnRate) : 0.0f), 0, 1, 0);
    glTranslatef(0, -camera, 0);
    glEnable(GL_DEPTH_TEST);
}
void endScene() { glDisable(GL_DEPTH_TEST); glPopMatrix(); }
float previewOffset(const Round& round) {
    const auto& top = round.tower.back();
    return (round.axis == Axis::X ? round.active.x - top.x : round.active.z - top.z) * round.heading;
}
void previewBlock(Block block, float opacity, float rotation = 0, Axis axis = Axis::X) {
    if (opacity <= 0) return;
    const Color bottom = mix(mint, paper, 0.22f * (block.tint - 1) / previewLayers);
    const Color top = mix(mint, paper, 0.22f * block.tint / previewLayers);
    cuboidImpl(block, {fade(bottom, opacity), fade(top, opacity), blockH, false}, rotation, axis);
}
void towerPreview(const Round& round, float time, float hold) {
    const float homeArtX = screenW - homeMargin - (screenW - 2 * homeMargin - 40) * 7 / 24;
    glow(homeArtX, 463, 318, 132, fade(violet, 0.16f));
    beginScene(homeArtX, 447, 56, 0, time, true);
    baseGrid();
    glClipPlane(GL_CLIP_PLANE0, floorPlane);
    constexpr std::array<float, 3> widths{baseSize + 1.4f, baseSize + 0.7f, baseSize};
    constexpr std::array<Color, 4> tones{
        mix(logoBase, violet, 0.78f), violet, mix(violet, mint, 0.58f), mint};
    for (std::size_t i = 0; i < widths.size(); ++i)
        cuboidImpl({0, 0, widths[i], widths[i], i * blockH},
                   {tones[i], tones[i + 1], blockH, false});
    const float reset = std::clamp((hold - previewHold) / previewResetTime, 0.0f, 1.0f);
    const float sink = previewLayers * blockH * reset * reset * (3 - 2 * reset);
    glTranslatef(0, blockH * (widths.size() - 1) - sink, 0);
    for (std::size_t i = 1; i < round.tower.size(); ++i)
        previewBlock(round.tower[i], 1);
    if (round.score < previewLayers) {
        const float entrance = std::clamp((round.range() + previewOffset(round)) * 1.6f, 0.0f, 1.0f);
        previewBlock(round.active, entrance);
    }
    glEnable(GL_CLIP_PLANE0);
    for (const auto& fragment : round.fragments)
        previewBlock(fragment.block, 1, fragment.rotation, fragment.axis);
    glDisable(GL_CLIP_PLANE0);
    endScene();
}
void towerLive(const Round& r) {
    glow(arenaX, 535, 365, 135, color(0xA393E4, 0.19f));
    beginScene(arenaX, 465, 66, r.camera, 0, false);
    if (r.camera < 4.3f) baseGrid();
    for (const auto& b : r.tower) if (b.y >= r.camera - 6.0f) cuboid(b);
    if (r.alive) {
        const float flash = r.lastLand == Land::Perfect ? std::max(0.0f, r.notice - 0.65f) * 4 : 0;
        footprint(r.tower.back(), fade(paper, 0.78f + 0.22f * flash));
        cuboid(r.active);
        if (flash > 0) footprint(r.tower.back(), fade(mint, flash));
    }
    glClipPlane(GL_CLIP_PLANE0, floorPlane);
    glEnable(GL_CLIP_PLANE0);
    for (const auto& f : r.fragments) cuboid(f.block, f.rotation, f.axis);
    glDisable(GL_CLIP_PLANE0);
    endScene();
}
void brandMark(float x, float y, float size) {
    const float scale = size / 36;
    roundRect(x, y, size, size, 9 * scale, logoBase);
    for (int i = 0; i < 3; ++i)
        roundRect(x + (8 + i * 2.0f) * scale, y + (22 - i * 6.0f) * scale,
                  (20 - i * 4.0f) * scale, 4 * scale, 1.6f * scale, i == 2 ? mint : violet);
}
void crown(float x, float y) {
    shade(mint);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x + 9, y + 8);
    glVertex2f(x + 2, y + 8); glVertex2f(x, y + 1);
    glVertex2f(x + 5, y + 4); glVertex2f(x + 9, y);
    glVertex2f(x + 13, y + 4); glVertex2f(x + 18, y + 1);
    glVertex2f(x + 16, y + 8);
    glEnd();
    rect(x + 2, y + 9, 14, 2, mint);
}

}
}
