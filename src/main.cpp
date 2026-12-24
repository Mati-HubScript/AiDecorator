#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "decoration_plan.hpp"
#include "decorator_settings.hpp"

using namespace geode::prelude;

// First visible Android milestone: an entry button in the main menu.
// The full editor popup, AI connection, preview and object insertion are
// separate milestones and are deliberately not faked by this prototype.
class $modify(AIDecoratorMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto bottomMenu = this->getChildByID("bottom-menu");
        if (!bottomMenu) {
            log::warn("AI Decorator: bottom-menu was not found.");
            return true;
        }

        auto sprite = ButtonSprite::create("AI Decorator");
        if (!sprite) {
            log::warn("AI Decorator: could not create menu button sprite.");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AIDecoratorMenuLayer::onAIDecorator)
        );
        if (!button) {
            log::warn("AI Decorator: could not create menu button.");
            return true;
        }

        button->setID("ai-decorator-main-button"_spr);
        bottomMenu->addChild(button);
        bottomMenu->updateLayout();
        return true;
    }

    void onAIDecorator(CCObject*) {
        FLAlertLayer::create(
            "AI Decorator",
            "Android prototype loaded!\\n\\n"
            "Next: editor controls, style and detail selectors, "
            "Gemini connection, JSON preview and safe visual-only apply.",
            "OK"
        )->show();
    }
};
