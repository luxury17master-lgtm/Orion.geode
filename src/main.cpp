#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "components.hpp"

using namespace geode::prelude;

class $modify(OrionMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto sprite = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
        if (!sprite) {
            log::warn("ORION: options button sprite unavailable; mod loaded without menu button.");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(OrionMenuLayer::onOrionPressed)
        );
        if (!button) return true;

        button->setID("orion-open-button"_spr);

        auto menu = this->getChildByID("bottom-menu");
        if (menu) {
            menu->addChild(button);
            menu->updateLayout();
        } else {
            auto fallback = CCMenu::create();
            fallback->setID("orion-fallback-menu"_spr);
            fallback->setPosition({CCDirector::get()->getWinSize().width - 35.f, 45.f});
            fallback->addChild(button);
            this->addChild(fallback, 100);
        }

        log::info("ORION {} loaded.", Mod::get()->getVersion().toVString());
        return true;
    }

    void onOrionPressed(CCObject*) {
        orion::ui::showPanel();
    }
};
