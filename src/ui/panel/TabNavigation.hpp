#pragma once
#include <Geode/Geode.hpp>
#include <functional>
#include <string>
#include <vector>
namespace sunrise::ui {
enum class TabSelectorStyle { VanillaButtons, TextOnly };
struct TabSelectorSettings {
 TabSelectorStyle style=TabSelectorStyle::TextOnly;
 float fontScale=.62f,selectedScale=1.13f,selectedOpacity=1.f,inactiveOpacity=.48f;
 float itemSpacing=12.f,selectedSeparation=8.f,animationDuration=.20f;
 float buttonHorizontalPadding=13.f,buttonVerticalPadding=8.f,itemHeight=38.f;
};
class TabNavigation final:public cocos2d::CCLayer{
public:
 static TabNavigation* create(std::vector<std::string> tabs,TabSelectorSettings settings={});
 void setTabs(std::vector<std::string> tabs);
 void setSelectedIndex(std::size_t index,bool animated=true);
 void setSettings(TabSelectorSettings settings,bool animated=true);
 [[nodiscard]] std::size_t getSelectedIndex()const;
 [[nodiscard]] const TabSelectorSettings& getSettings()const;
 std::function<void(std::size_t)> onTabSelected;
protected:
 bool init(std::vector<std::string> tabs,TabSelectorSettings settings);
 bool ccTouchBegan(cocos2d::CCTouch*,cocos2d::CCEvent*)override;
 void ccTouchMoved(cocos2d::CCTouch*,cocos2d::CCEvent*)override;
 void ccTouchEnded(cocos2d::CCTouch*,cocos2d::CCEvent*)override;
 void ccTouchCancelled(cocos2d::CCTouch*,cocos2d::CCEvent*)override;
 void registerWithTouchDispatcher()override;
 ~TabNavigation()override=default;
private:
 struct TabItem{cocos2d::CCSprite* background=nullptr;cocos2d::CCLabelBMFont* label=nullptr;float naturalWidth=0.f;};
 void rebuildItems();void layoutItems(bool animated);void applyItemState(std::size_t,bool);void normalizeSettings();int hitTest(cocos2d::CCPoint)const;
 std::vector<std::string>m_tabs;std::vector<TabItem>m_items;TabSelectorSettings m_settings;std::size_t m_selectedIndex=0;int m_touchedIndex=-1;
};
} // namespace sunrise::ui
