#pragma once
#include <Geode/Geode.hpp>
#include "CategoryPanelLayout.hpp"
#include "UISettings.hpp"

namespace sunrise::ui {
class MainPanel final : public cocos2d::CCLayer {
public:
    static void toggle();
    static MainPanel* get();
protected:
    bool init() override;
    bool ccTouchBegan(cocos2d::CCTouch*, cocos2d::CCEvent*) override;
    void ccTouchMoved(cocos2d::CCTouch*, cocos2d::CCEvent*) override {}
    void ccTouchEnded(cocos2d::CCTouch*, cocos2d::CCEvent*) override;
    void ccTouchCancelled(cocos2d::CCTouch*, cocos2d::CCEvent*) override;
    void registerWithTouchDispatcher() override;
private:
    void selectPage(std::size_t);
    void rebuildPage();
    void applySettings();
    cocos2d::CCClippingNode* m_background = nullptr;
    cocos2d::CCLayerColor* m_surface = nullptr;
    cocos2d::CCLayer* m_content = nullptr;
    CategoryPanelLayout* m_layout = nullptr;
    cocos2d::CCLabelTTF* m_title = nullptr;
    cocos2d::CCLabelBMFont* m_description = nullptr;
    cocos2d::CCLabelBMFont* m_styleControl = nullptr;
    cocos2d::CCLabelBMFont* m_sideControl = nullptr;
    UISettings m_settings;
    std::size_t m_page = 0;
    bool m_touchStartedInside = false;
};
}
