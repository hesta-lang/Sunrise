#pragma once
#include <Geode/Geode.hpp>
#include "TabNavigation.hpp"
namespace sunrise::ui {
enum class CategorySide { Left, Right };
class CategoryPanelLayout final : public cocos2d::CCLayer {
public:
 static CategoryPanelLayout* create(cocos2d::CCLayer* content,TabNavigation* navigation,CategorySide side=CategorySide::Left,float gap=14.f);
 void setLayoutSize(cocos2d::CCSize size);
 void setCategorySide(CategorySide side);
 [[nodiscard]] CategorySide getCategorySide()const;
protected:
 bool init(cocos2d::CCLayer*,TabNavigation*,CategorySide,float);
private:
 void relayout();
 cocos2d::CCLayer* m_content=nullptr;
 TabNavigation* m_navigation=nullptr;
 CategorySide m_side=CategorySide::Left;
 float m_gap=14.f;
};
} // namespace sunrise::ui
