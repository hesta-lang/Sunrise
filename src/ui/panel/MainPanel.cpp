#include "MainPanel.hpp"
#include "../theme/Theme.hpp"
#include "../Typography.hpp"
#include <algorithm>

using namespace geode::prelude;

namespace sunrise::ui {
namespace {
MainPanel* s_instance = nullptr;
ccColor4B rgba(Color c) {
    return {static_cast<GLubyte>(std::clamp(c.r,0.f,1.f)*255.f),
            static_cast<GLubyte>(std::clamp(c.g,0.f,1.f)*255.f),
            static_cast<GLubyte>(std::clamp(c.b,0.f,1.f)*255.f),
            static_cast<GLubyte>(std::clamp(c.a,0.f,1.f)*255.f)};
}
}
void MainPanel::toggle() {
    if (!s_instance) {
        auto panel = new MainPanel();
        if (!panel->init()) { delete panel; return; }
        panel->autorelease();
        s_instance = panel;
        OverlayManager::get()->addChild(panel);
    } else {
        s_instance->setVisible(!s_instance->isVisible());
    }
}
MainPanel* MainPanel::get() { return s_instance; }

bool MainPanel::init() {
    if (!CCLayer::init()) return false;
    m_settings = UISettings::load();
    auto win = CCDirector::sharedDirector()->getWinSize();
    const float w = std::min(540.f, win.width - 28.f);
    const float h = std::min(330.f, win.height - 28.f);
    setContentSize({w,h});
    setPosition({(win.width-w)*.5f,(win.height-h)*.5f});
    setTouchEnabled(true);

    Theme theme(m_settings.makeThemeSettings());
    auto const& p = theme.palette();
    auto stencil = CCSprite::create("square02_001.png");
    if (!stencil) return false;
    const auto stencilSize = stencil->getContentSize();
    if (stencilSize.width <= 0.f || stencilSize.height <= 0.f) return false;
    stencil->setPosition({w * .5f, h * .5f});
    stencil->setScaleX(w / stencilSize.width);
    stencil->setScaleY(h / stencilSize.height);
    m_background = CCClippingNode::create(stencil);
    if (!m_background) return false;
    m_background->setAlphaThreshold(.05f);
    m_background->setContentSize({w,h});
    m_background->setPosition({0,0});
    m_surface = CCLayerColor::create(rgba(p.surface), w, h);
    if (!m_surface) return false;
    m_surface->setOpacity(static_cast<GLubyte>(p.surfaceOpacity*255.f));
    m_background->addChild(m_surface);
    addChild(m_background);
    m_background->setTag(9001);

    m_content = CCLayer::create();
    if (!m_content) return false;
    TabSelectorSettings navSettings;
    navSettings.style = TabSelectorStyle::TextOnly;
    navSettings.itemHeight = 40.f;
    auto nav = TabNavigation::create({"Home","Visual","Settings"},navSettings);
    if (!nav) return false;
    m_layout = CategoryPanelLayout::create(m_content,nav,m_settings.categorySide,16.f);
    if (!m_layout) return false;
    m_layout->setLayoutSize({w-36.f,h-76.f});
    m_layout->setPosition({18.f,18.f});
    addChild(m_layout,2);
    nav->onTabSelected = [this](std::size_t index){ selectPage(index); };

    m_title = CCLabelTTF::create("SUNRISE", UI_FONT_FAMILY, 28.f);
    m_description = CCLabelTTF::create("A modular Geometry Dash menu", UI_FONT_FAMILY, 18.f);
    m_styleControl = CCLabelTTF::create("Surface: Liquid Glass", UI_FONT_FAMILY, 18.f);
    m_sideControl = CCLabelTTF::create("Category position: Left", UI_FONT_FAMILY, 18.f);
    if (!m_title || !m_description || !m_styleControl || !m_sideControl) return false;
    m_title->setAnchorPoint({0,1}); m_title->setScale(.72f); m_title->setColor({255,255,255});
    m_title->setPosition({12.f,h-18.f}); addChild(m_title,3);
    rebuildPage();
    return true;
}
void MainPanel::selectPage(std::size_t page) { m_page=page; rebuildPage(); }
void MainPanel::applySettings() {
    m_settings.save();
    if (m_layout) m_layout->setCategorySide(m_settings.categorySide);
    Theme theme(m_settings.makeThemeSettings());
    auto const& p=theme.palette();
    if (m_surface) { m_surface->setColor({static_cast<GLubyte>(p.surface.r*255),static_cast<GLubyte>(p.surface.g*255),static_cast<GLubyte>(p.surface.b*255)}); m_surface->setOpacity(static_cast<GLubyte>(p.surfaceOpacity*255.f)); }
    rebuildPage();
}
void MainPanel::rebuildPage() {
    if (!m_content) return;
    m_content->removeAllChildrenWithCleanup(true);
    const auto size=m_content->getContentSize();
    const float width=std::max(120.f,size.width);
    auto addLabel=[&](const char* text,float y,float scale=0.58f) {
        auto label=CCLabelTTF::create(text, UI_FONT_FAMILY, 22.f);
        if (!label) return static_cast<CCLabelBMFont*>(nullptr);
        label->setAnchorPoint({0,0.5f}); label->setScale(scale);
        label->setColor({245,245,250}); label->setPosition({8.f,y}); m_content->addChild(label);
        return label;
    };
    if (m_page==0) {
        addLabel("Welcome to Sunrise",size.height-35.f,.66f);
        addLabel("The launcher and interface are being built.",size.height-78.f,.48f);
        addLabel("Choose a category to continue.",size.height-108.f,.48f);
    } else if (m_page==1) {
        addLabel("Visual preferences",size.height-35.f,.66f);
        addLabel("Theme rendering options will appear here.",size.height-78.f,.48f);
        addLabel("Liquid Glass currently uses translucent surfaces;",size.height-108.f,.43f);
        addLabel("real-time backdrop blur is not implemented yet.",size.height-132.f,.43f);
    } else {
        addLabel("Interface settings",size.height-35.f,.66f);
        m_styleControl=addLabel(m_settings.surfaceStyle==SurfaceStyle::LiquidGlass?"Surface style: Liquid Glass  [tap]":"Surface style: Normal  [tap]",size.height-88.f,.54f);
        m_sideControl=addLabel(m_settings.categorySide==CategorySide::Left?"Category column: Left  [tap]":"Category column: Right  [tap]",size.height-138.f,.54f);
        addLabel("Tap a setting to switch its value.",size.height-190.f,.44f);
    }
}
bool MainPanel::ccTouchBegan(CCTouch* touch,CCEvent*) {
    auto p=convertToNodeSpace(touch->getLocation());
    m_touchStartedInside=CCRect(0,0,getContentSize().width,getContentSize().height).containsPoint(p);
    return m_touchStartedInside;
}
void MainPanel::ccTouchEnded(CCTouch* touch,CCEvent*) {
    if (!m_touchStartedInside) return;
    m_touchStartedInside=false;
    if (m_page!=2 || !m_content) return;
    auto p=m_content->convertToNodeSpace(touch->getLocation());
    const float h=m_content->getContentSize().height;
    if (p.y>h-112.f && p.y<h-55.f) {
        m_settings.surfaceStyle=m_settings.surfaceStyle==SurfaceStyle::LiquidGlass?SurfaceStyle::Normal:SurfaceStyle::LiquidGlass;
        applySettings();
    } else if (p.y>h-162.f && p.y<h-112.f) {
        m_settings.categorySide=m_settings.categorySide==CategorySide::Left?CategorySide::Right:CategorySide::Left;
        applySettings();
    }
}
void MainPanel::ccTouchCancelled(CCTouch*,CCEvent*) { m_touchStartedInside=false; }
void MainPanel::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,-400,true);
}
}
