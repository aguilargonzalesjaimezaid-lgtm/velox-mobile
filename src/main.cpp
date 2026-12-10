#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

static void applyVelox() {
    int fps = static_cast<int>(Mod::get()->getSettingValue<int64_t>("fps"));
    if (fps < 30) fps = 30;
    CCApplication::sharedApplication()->setAnimationInterval(1.0 / fps);
    CCDirector::sharedDirector()->setDisplayStats(Mod::get()->getSettingValue<bool>("show-fps"));
}

class $modify(VeloxMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        applyVelox();
        return true;
    }
};

class $modify(VeloxPlay, PlayLayer) {
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        applyVelox();
    }
};
