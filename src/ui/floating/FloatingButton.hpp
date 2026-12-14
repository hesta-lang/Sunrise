#pragma once

#include <Geode/Geode.hpp>

namespace sunrise::ui {

class FloatingButton final : public cocos2d::CCLayer {
public:
    static FloatingButton* create();
    static FloatingButton* get();

    void refreshAccent();

protected:
    bool init() override;
    void update(float dt) override;

    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void registerWithTouchDispatcher() override;

    ~FloatingButton() override = default;

private:
    void buildVisual();
    void clampToViewport();
    void savePosition() const;
    float hitRadius() const;

    cocos2d::CCSprite* m_background = nullptr;
    cocos2d::CCLabelBMFont* m_symbol = nullptr;
    cocos2d::CCPoint m_touchOffset{};
    cocos2d::CCPoint m_touchStart{};
    bool m_trackingTouch = false;
    bool m_dragged = false;
    bool m_positionLoaded = false;
    float m_baseScale = 1.f;
};

} // namespace sunrise::ui
