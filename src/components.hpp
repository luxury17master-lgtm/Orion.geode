#pragma once
#include <Geode/Geode.hpp>
#include "config.hpp"
#include "modules.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace orion::ui {
    using namespace geode::prelude;

    class OrionPanel : public CCLayerColor {
    protected:
        bool m_dragging = false;
        CCPoint m_dragOffset = CCPointZero;

        bool init() {
            if (!CCLayerColor::initWithColor({18, 14, 32, 245}, 310.f, 330.f))
                return false;

            this->setTouchEnabled(true);
            this->setTouchMode(kCCTouchesOneByOne);
            this->setTouchPriority(-500);

            auto title = CCLabelTTF::create("ORION // CONTROL", "Arial", 19.f);
            title->setColor({190, 130, 255});
            title->setPosition({155.f, 300.f});
            this->addChild(title);

            auto hint = CCLabelTTF::create("Mantén y arrastra esta barra para mover", "Arial", 9.f);
            hint->setColor({175, 165, 195});
            hint->setPosition({155.f, 281.f});
            this->addChild(hint);

            auto close = CCMenuItemFont::create("X", this, menu_selector(OrionPanel::onClose));
            close->setColor({255, 110, 140});
            close->setPosition({285.f, 305.f});
            auto menu = CCMenu::create(close, nullptr);
            menu->setPosition(CCPointZero);
            this->addChild(menu, 5);

            auto state = CCLabelTTF::create(config::enabled() ? "ORION: ON" : "ORION: OFF", "Arial", 15.f);
            state->setColor(config::enabled() ? ccColor3B{130, 255, 180} : ccColor3B{255, 130, 150});
            state->setPosition({115.f, 250.f});
            state->setTag(900);
            this->addChild(state);

            auto toggle = CCMenuItemFont::create("Cambiar ON / OFF", this, menu_selector(OrionPanel::onToggle));
            toggle->setPosition({225.f, 250.f});
            toggle->setScale(0.72f);
            auto toggleMenu = CCMenu::create(toggle, nullptr);
            toggleMenu->setPosition(CCPointZero);
            this->addChild(toggleMenu, 5);

            float y = 211.f;
            int index = 0;
            for (auto const& option : modules::speedOptions) {
                auto label = CCLabelTTF::create(option.label, "Arial", 10.f);
                label->setAnchorPoint({0.f, 0.5f});
                label->setPosition({15.f, y});
                label->setColor({225, 220, 240});
                this->addChild(label);

                auto value = CCLabelTTF::create("", "Arial", 12.f);
                value->setPosition({218.f, y});
                value->setColor({190, 130, 255});
                value->setTag(100 + index);
                this->addChild(value);

                auto minus = CCMenuItemFont::create("-", this, menu_selector(OrionPanel::onDecrease));
                minus->setTag(index);
                minus->setPosition({260.f, y});
                auto plus = CCMenuItemFont::create("+", this, menu_selector(OrionPanel::onIncrease));
                plus->setTag(index);
                plus->setPosition({288.f, y});
                auto controls = CCMenu::create(minus, plus, nullptr);
                controls->setPosition(CCPointZero);
                this->addChild(controls, 5);

                this->refreshSpeed(index);
                y -= 29.f;
                ++index;
            }

            auto footer = CCLabelTTF::create("Los valores se guardan en Geode", "Arial", 10.f);
            footer->setColor({155, 145, 180});
            footer->setPosition({155.f, 17.f});
            this->addChild(footer);
            return true;
        }

        void refreshSpeed(int index) {
            auto const& option = modules::speedOptions[index];
            float value = config::speed(option.key);
            auto label = typeinfo_cast<CCLabelTTF*>(this->getChildByTag(100 + index));
            if (label) {
                char text[24];
                snprintf(text, sizeof(text), "%.1fx", value);
                label->setString(text);
            }
        }

        void onClose(CCObject*) { this->removeFromParentAndCleanup(true); }

        void onToggle(CCObject*) {
            bool next = !config::enabled();
            Mod::get()->setSettingValue<bool>("orion-enabled", next);
            auto state = typeinfo_cast<CCLabelTTF*>(this->getChildByTag(900));
            if (state) {
                state->setString(next ? "ORION: ON" : "ORION: OFF");
                state->setColor(next ? ccColor3B{130, 255, 180} : ccColor3B{255, 130, 150});
            }
        }

        void changeSpeed(CCObject* sender, float delta) {
            int index = static_cast<CCNode*>(sender)->getTag();
            if (index < 0 || index >= 6) return;
            auto const& option = modules::speedOptions[index];
            float value = config::speed(option.key);
            value = std::max(0.1f, std::min(5.0f, value + delta));
            value = std::round(value * 10.f) / 10.f;
            Mod::get()->setSettingValue<float>(option.key, value);
            this->refreshSpeed(index);
        }
        void onDecrease(CCObject* sender) { changeSpeed(sender, -0.1f); }
        void onIncrease(CCObject* sender) { changeSpeed(sender, 0.1f); }

    public:
        static OrionPanel* create() {
            auto ret = new OrionPanel();
            if (ret && ret->init()) { ret->autorelease(); return ret; }
            CC_SAFE_DELETE(ret);
            return nullptr;
        }

        bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
            auto point = this->convertToNodeSpace(touch->getLocation());
            if (point.y >= 270.f && point.y <= 330.f && point.x >= 0.f && point.x <= 310.f) {
                m_dragging = true;
                m_dragOffset = this->getPosition() - touch->getLocation();
                return true;
            }
            return false;
        }
        void ccTouchMoved(CCTouch* touch, CCEvent*) override {
            if (m_dragging) this->setPosition(touch->getLocation() + m_dragOffset);
        }
        void ccTouchEnded(CCTouch*, CCEvent*) override { m_dragging = false; }
        void ccTouchCancelled(CCTouch*, CCEvent*) override { m_dragging = false; }
    };

    inline void showPanel() {
        auto scene = CCDirector::sharedDirector()->getRunningScene();
        if (!scene) return;
        auto panel = OrionPanel::create();
        if (!panel) return;
        auto size = CCDirector::sharedDirector()->getWinSize();
        panel->setPosition({(size.width - 310.f) / 2.f, (size.height - 330.f) / 2.f});
        scene->addChild(panel, 10000);
    }
}
