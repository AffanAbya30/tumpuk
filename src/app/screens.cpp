#include "app.hpp"
#include "../render/renderer.hpp"
#include "../platform/gl_api.hpp"

#include <algorithm>
#include <cmath>
#include <string>

namespace tumpuk {
namespace {
using namespace render;
bool menuTheme(Screen screen) { return screen == Screen::Menu || screen == Screen::Credits; }
}

void App::button(float x, float y, float w, float h, Action a, const std::string& label,
                 bool primary, const std::string& hotkey) {
    using namespace render;
    buttons_.push_back({x, y, w, h, a});
    const bool hover = mouseX_ >= x && mouseX_ <= x + w && mouseY_ >= y && mouseY_ <= y + h;
    const float depth = primary ? 8 : 6;
    const float middle = y + (h - depth) * 0.5f;
    const Color secondary = menuTheme(screen_) ? tint(violet, 0.48f) : color(0x222A42);
    const Color face = primary ? mint : secondary;
    blockButton(x, y, w, h, depth, tint(face, hover ? 1.16f : 1.0f));
    const Color foreground = primary ? ink : paper;
    text(x + 19, middle + 6, label, primary ? 18 : 16, foreground, true);
    if (!hotkey.empty()) {
        const float capW = std::max(28.0f, textWidth(hotkey, 11, true) + 15);
        const float capX = x + w - capW - 13;
        rect(capX, middle - 11.5f, capW, 23, tint(face, primary ? 0.86f : 0.68f));
        center(capX + capW * 0.5f, middle + 4, hotkey, 11, foreground, true);
    }
}

void App::menu() {
    render::towerPreview(preview_, time_, previewWait_);
    render::brandMark(render::homeMargin, 48, 44);
    render::text(render::homeMargin, 290, "Tumpuk", 72, render::paper, true);
    render::text(render::homeMargin, 333, "Jatuhkan balok saat sejajar.", 21, render::muted);
    constexpr float width = 336, gap = 16, secondary = (width - gap) / 2;
    button(render::homeMargin, 376, width, 56, Action::Play, "Mulai", true, "ENTER");
    button(render::homeMargin, 448, secondary, 44, Action::Credits, "Kredit", false, "C");
    button(render::homeMargin + secondary + gap, 448, secondary, 44, Action::Exit, "Keluar", false, "ESC");
}

void App::gameplay() {
    render::towerLive(round_);
    if (screen_ == Screen::Pause) {
        pause();
        return;
    }
    if (screen_ == Screen::Result && round_.resultTime >= 0.45f) {
        result();
        return;
    }
    render::text(render::homeMargin, 128, "Skor", 18, render::muted, true);
    render::text(render::homeMargin, 204, std::to_string(round_.score), 76, render::paper, true);
    render::text(render::homeMargin, 237, "Rekor " + std::to_string(best_), 19, render::muted);
    if (screen_ == Screen::Playing) {
        button(screenW - render::homeMargin - 132, 48, 132, 46, Action::Pause, "Jeda", false, "ESC");
        if (round_.score == 0)
            render::center(render::arenaX, 688, "Space atau klik arena untuk menjatuhkan balok", 20, render::paper);
        if (round_.notice > 0) landingFeedback();
    }
}

void App::landingFeedback() {
    const bool perfect = round_.lastLand == Land::Perfect;
    std::string message = perfect ? "Pas!" :
        "Terpotong " + std::to_string(static_cast<int>(std::round(round_.cutPercent))) + "%";
    if (perfect && round_.combo >= 2) message += "  x" + std::to_string(round_.combo);
    const float alpha = std::min(1.0f, round_.notice * 3.3f);
    const float y = 296 - std::min(round_.tower.back().y - round_.camera, 1.7f) * 48;
    render::center(render::arenaX + 1, y + 1, message, 23, render::fade(render::ink, alpha), true);
    render::center(render::arenaX, y, message, 23,
                   render::fade(perfect ? render::mint : render::blush, alpha), true);
}

void App::pause() {
    render::rect(0, 0, screenW, screenH, render::color(0x080D1B, 0.26f));
    render::text(render::homeMargin, 292, "Jeda", 58, render::paper, true);
    button(render::homeMargin, 335, 272, 56, Action::Resume, "Lanjutkan", true, "ENTER");
    button(render::homeMargin, 407, 272, 46, Action::Home, "Menu utama", false, "M");
}

void App::result() {
    const bool newRecord = round_.score > initialBest_;
    render::text(render::homeMargin, 232, "Permainan selesai", 34, render::paper, true);
    render::text(render::homeMargin, 274, newRecord ? "Rekor baru" : "Skor akhir", 18, render::mint, true);
    render::text(render::homeMargin, 362, std::to_string(round_.score), 88, render::paper, true);
    if (!newRecord) render::text(render::homeMargin, 403, "Rekor " + std::to_string(best_), 19, render::muted);
    render::text(render::homeMargin, newRecord ? 403 : 432,
                 "Combo terbaik " + std::to_string(round_.longestCombo), 17, render::muted);
    button(render::homeMargin, 476, 272, 56, Action::Retry, "Coba lagi", true, "R");
    button(render::homeMargin, 548, 272, 46, Action::Home, "Menu utama", false, "M");
}

void App::credits() {
    using namespace render;
    constexpr std::size_t perPage = 5;
    constexpr float tableWidth = 900, nameX = homeMargin + 20, nimX = homeMargin + 590;
    constexpr float tableY = 248, headerHeight = 46, rowHeight = 49;
    const std::size_t first = creditsPage_ * perPage;
    const std::size_t count = std::min(perPage, people_.size() - first);
    brandMark(homeMargin, 48, 44);
    text(homeMargin, 170, "Kredit", 58, paper, true);
    text(homeMargin, 210, "Nama Tim: Ketuanya Ijal ajah", 21, muted);
    rect(homeMargin, tableY, tableWidth, headerHeight, tint(logoBase, 0.95f));
    rect(homeMargin, tableY, tableWidth, 2, tint(violet, 0.52f));
    text(nameX, tableY + 29, "Nama", 16, violet, true);
    text(nimX, tableY + 29, "NIM", 16, violet, true);
    for (std::size_t i = 0; i < count; ++i) {
        const auto& person = people_[first + i];
        const float y = tableY + headerHeight + i * rowHeight;
        rect(homeMargin, y, tableWidth, rowHeight, tint(logoBase, i % 2 == 0 ? 0.74f : 0.83f));
        rect(nameX, y + rowHeight - 1, tableWidth - 40, 1, fade(violet, 0.14f));
        const auto name = fitText(person.name, 20, nimX - nameX - 48, true);
        text(nameX, y + 31, name, 20, paper, true);
        if (person.nim == "245150207111063") crown(nameX + textWidth(name, 20, true) + 10, y + 17);
        text(nimX, y + 31, fitText(person.nim, 19, tableWidth - (nimX - homeMargin) - 20), 19, muted);
    }
    const float controlsY = tableY + headerHeight + count * rowHeight + 25;
    button(homeMargin, controlsY, 220, 48, Action::Home, "Menu utama", false, "ESC");
    const std::size_t pages = (people_.size() + perPage - 1) / perPage;
    if (pages > 1) {
        center(740, controlsY + 29, std::to_string(creditsPage_ + 1) + " / " + std::to_string(pages), 16, muted, true);
        if (creditsPage_ > 0) button(540, controlsY, 142, 48, Action::Previous, "Sebelum", false, "A");
        if (creditsPage_ + 1 < pages) button(816, controlsY, 148, 48, Action::Next, "Berikut", false, "D");
    }
}

void App::renderScreen() {
    buttons_.clear();
    glViewport(viewport_.x, viewport_.y, viewport_.w, viewport_.h);
    glClearColor(0.032f, 0.043f, 0.080f, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glOrtho(0, screenW, screenH, 0, -6000, 6000);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    render::gradient(menuTheme(screen_));
    if (screen_ == Screen::Menu) menu();
    else if (screen_ == Screen::Credits) credits();
    else gameplay();
}
}
