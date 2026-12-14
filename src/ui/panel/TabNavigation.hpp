#pragma once

#include <Geode/Geode.hpp>

#include <functional>
#include <string>
#include <vector>

namespace sunrise::ui {

enum class TabSelectorStyle {
    VanillaButtons,
    TextOnly
};

enum class TabNavigationOrientation {
    Horizontal,
    Vertical
};

enum class TabBarSide {
    Left,
    Right
};

struct TabSelectorSettings {
    TabSelectorStyle style = TabSelectorStyle::TextOnly;
    TabNavigationOrientation orientation = TabNavigationOrientation::Vertical;
    TabBarSide side = TabBarSide::Left;

    float fontScale = 0.62f;
    float selectedScale = 1.13f;
    float selectedOpacity = 1.0f;
    float inactiveOpacity = 0.48f;

    float itemSpacing = 22.f;
    float selectedSeparation = 12.f;
    float animationDuration = 0.20f;

    float buttonHorizontalPadding = 13.f;
    float buttonVerticalPadding = 8.f;
};

class TabNavigation final : public cocos2d::CCLayer {
public:
    static TabNavigation* create(
        std::vector<std::string> tabs,
        TabSelectorSettings settings = {}
    );

    void setTabs(std::vector<std::string> tabs);
    void setSelectedIndex(std::size_t index, bool animated = true);
    void setSettings(TabSelectorSettings settings, bool animated = true);

    [[nodiscard]] std::size_t getSelectedIndex() const;
    [[nodiscard]] const TabSelectorSettings& getSettings() const;

    // Called after a user taps a tab. The selected index is already updated.
    std::function<void(std::size_t)> onTabSelected;

protected:
    bool init(std::vector<std::string> tabs, TabSelectorSettings settings);

    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void registerWithTouchDispatcher() override;

    ~TabNavigation() override = default;

private:
    struct TabItem {
        cocos2d::CCSprite* background = nullptr;
        cocos2d::CCLabelBMFont* label = nullptr;
        float naturalWidth = 0.f;
    };

    void rebuildItems();
    void layoutItems(bool animated);
    void applyItemState(std::size_t index, bool animated);
    void normalizeSettings();
    int hitTest(cocos2d::CCPoint point) const;

    std::vector<std::string> m_tabs;
    std::vector<TabItem> m_items;
    TabSelectorSettings m_settings;
    std::size_t m_selectedIndex = 0;
    int m_touchedIndex = -1;
};

} // namespace sunrise::ui
