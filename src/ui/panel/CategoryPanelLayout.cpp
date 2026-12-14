#include "CategoryPanelLayout.hpp"
#include <algorithm>
using namespace geode::prelude;
namespace sunrise::ui {
CategoryPanelLayout* CategoryPanelLayout::create(CCLayer*c,TabNavigation*n,CategorySide s,float g){if(!c||!n)return nullptr;auto r=new CategoryPanelLayout();if(r->init(c,n,s,g)){r->autorelease();return r;}delete r;return nullptr;}
bool CategoryPanelLayout::init(CCLayer*c,TabNavigation*n,CategorySide s,float g){if(!CCLayer::init())return false;m_content=c;m_navigation=n;m_side=s;m_gap=std::max(0.f,g);m_content->retain();m_navigation->retain();addChild(m_content);addChild(m_navigation);m_content->setAnchorPoint({0,0});m_navigation->setAnchorPoint({0,0});return true;}
void CategoryPanelLayout::setLayoutSize(CCSize s){setContentSize(s);relayout();}
void CategoryPanelLayout::setCategorySide(CategorySide s){if(m_side==s)return;m_side=s;relayout();}
CategorySide CategoryPanelLayout::getCategorySide()const{return m_side;}
void CategoryPanelLayout::relayout(){if(!m_content||!m_navigation)return;auto s=getContentSize();float nw=m_navigation->getContentSize().width,cw=std::max(0.f,s.width-nw-m_gap);m_content->setContentSize({cw,s.height});m_navigation->setPositionY((s.height-m_navigation->getContentSize().height)*.5f);if(m_side==CategorySide::Left){m_navigation->setPositionX(0);m_content->setPositionX(nw+m_gap);}else{m_content->setPositionX(0);m_navigation->setPositionX(cw+m_gap);}}
} // namespace sunrise::ui
