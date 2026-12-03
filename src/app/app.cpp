#include "app.hpp"
#include "../render/renderer.hpp"
#include "../data/credits.hpp"
#include "../data/score_store.hpp"

#include <cctype>
#include <cmath>
#include <string_view>

namespace tumpuk {
App::App(const std::filesystem::path& creditsFile,const std::filesystem::path& scoreFile)
    : creditsFile_(creditsFile),scoreFile_(scoreFile) {
    resetPreview();
    people_ = data::loadCredits(creditsFile_);
    best_ = data::loadBestScore(scoreFile_);
}

void App::initGraphics() {
    render::initFont();
}
void App::resize(int width,int height) {
    width_=std::max(1,width); height_=std::max(1,height);
    const float s=std::min(width_/screenW,height_/screenH);
    const int w=std::max(1,static_cast<int>(screenW*s+0.5f));
    const int h=std::max(1,static_cast<int>(screenH*s+0.5f));
    viewport_={(width_-w)/2,(height_-h)/2,w,h};
}
void App::pointer(int x,int y) {
    mouseX_=(x-viewport_.x)*screenW/viewport_.w;
    const int top=height_-viewport_.y-viewport_.h;
    mouseY_=(y-top)*screenH/viewport_.h;
}
void App::click(int x,int y) {
    pointer(x,y);
    if(mouseX_<0||mouseY_<0||mouseX_>=screenW||mouseY_>=screenH) return;
    for(auto it=buttons_.rbegin();it!=buttons_.rend();++it) {
        if(mouseX_>=it->x&&mouseX_<=it->x+it->w&&mouseY_>=it->y&&mouseY_<=it->y+it->h) {
            const Action picked=it->action;
            action(picked);
            return;
        }
    }
    if(screen_==Screen::Playing && mouseX_>=render::arenaLeft && mouseY_>=80) drop();
}
void App::start() {
    round_.reset();
    initialBest_=best_;
    screen_=Screen::Playing;
}
void App::drop() {
    if(!round_.drop()) return;
    if(round_.score>best_) { best_=round_.score; data::saveBestScore(scoreFile_, best_); }
    if(!round_.alive) screen_=Screen::Result;
}
void App::action(Action picked) {
    buttons_.clear();
    switch(picked) {
    case Action::Play: case Action::Retry: start(); break;
    case Action::Credits: people_ = data::loadCredits(creditsFile_); creditsPage_=0; screen_=Screen::Credits; break;
    case Action::Exit: exit_=true; break;
    case Action::Resume: screen_=Screen::Playing; break;
    case Action::Pause: screen_=Screen::Pause; break;
    case Action::Home: screen_=Screen::Menu; break;
    case Action::Previous: if(creditsPage_>0) --creditsPage_; break;
    case Action::Next: if((creditsPage_+1)*5<people_.size()) ++creditsPage_; break;
    }
}
void App::key(unsigned char input) {
    const int k=std::tolower(input);
    switch(screen_) {
    case Screen::Menu:
        if(k=='\r'||k=='\n'||k==' ') action(Action::Play);
        else if(k=='c') action(Action::Credits);
        else if(k==27) action(Action::Exit);
        break;
    case Screen::Playing:
        if(k==' ') drop();
        else if(k==27||k=='p') action(Action::Pause);
        break;
    case Screen::Pause:
        if(k=='\r'||k=='\n'||k=='p'||k==27) action(Action::Resume);
        else if(k=='m') action(Action::Home);
        break;
    case Screen::Result:
        if(round_.resultTime<0.45f) break;
        if(k=='\r'||k=='\n'||k=='r') action(Action::Retry);
        else if(k==27||k=='m') action(Action::Home);
        break;
    case Screen::Credits:
        if(k==27||k=='\r'||k=='\n') action(Action::Home);
        else if(k=='a') action(Action::Previous);
        else if(k=='d') action(Action::Next);
        break;
    }
}
void App::update(float dt) {
    dt=std::clamp(dt,0.0f,0.05f);
    time_=std::fmod(time_+dt,2*render::pi/render::previewTurnRate);
    if(screen_==Screen::Menu) updatePreview(dt);
    else if(screen_==Screen::Playing||screen_==Screen::Result) round_.update(dt);
}

void App::resetPreview() {
    preview_.reset();
    previewWait_=0;
}
void App::updatePreview(float dt) {
    preview_.update(dt);
    if(preview_.score==render::previewLayers) {
        previewWait_+=dt;
        if(previewWait_>=render::previewHold+render::previewResetTime) resetPreview();
        return;
    }
    // Drop just before alignment so the real round logic trims the overhang.
    if(render::previewOffset(preview_)>=-0.72f) preview_.drop();
}
void App::render() {
    renderScreen();
}
}
