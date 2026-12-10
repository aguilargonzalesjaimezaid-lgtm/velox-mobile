#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

static void applyVelox() {
    auto fps = Mod::get()->getSettingValue<int64_t>("fps");
    if (fps < 30) fps = 30;
    CCApplication::sharedApplication()->setAnimationInterval(1.0 / static_cast<double>(fps));
    CCDirector::sharedDirector()->setDisplayStats(Mod::get()->getSettingValue<bool>("show-fps"));
}

$on_mod(Loaded) {
    listenForSettingChanges<int64_t>("fps", [](int64_t) { applyVelox(); });
    listenForSettingChanges<bool>("show-fps", [](bool) { applyVelox(); });
}

class $modify(VeloxMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        applyVelox();
        return true;
    }
};

class $modify(VeloxPlay, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        applyVelox();
        return true;
    }
};
