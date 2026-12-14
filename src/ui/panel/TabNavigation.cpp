#include "TabNavigation.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

using namespace geode::prelude;

namespace sunrise::ui {
namespace {
float clampValue(float v, float lo, float hi) { return std::clamp(v, lo, hi); }
constexpr float HIT_PADDING = 7.f;
}

TabNavigation* TabNavigation::create(std::vector<std::string> tabs, TabSelectorSettings settings) {
    auto ret = new TabNavigation();
    if (ret->init(std::move(tabs), settings)) { ret->autorelease(); return ret; }
    delete ret;
    return nullptr;
}

bool TabNavigation::init(std::vector<std::string> tabs, TabSelectorSettings settings) {
    if (!CCLayer::init()) return false;
    m_tabs = std::move(tabs);
    m_settings = settings;
    normalizeSettings();
    setTouchEnabled(true);
    rebuildItems();
    return true;
}

void TabNavigation::setTabs(std::vector<std::string> tabs) {
    m_tabs = std::move(tabs);
    m_selectedIndex = m_tabs.empty() ? 0 : std::min(m_selectedIndex, m_tabs.size() - 1);
    rebuildItems();
}
void TabNavigation::setSelectedIndex(std::size_t index, bool animated) {
    if (m_tabs.empty()) return;
    index = std::min(index, m_tabs.size() - 1);
    if (index == m_selectedIndex) return;
    m_selectedIndex = index;
    layoutItems(animated);
    if (onTabSelected) onTabSelected(m_selectedIndex);
}
void TabNavigation::setSettings(TabSelectorSettings settings, bool animated) {
    m_settings = settings;
    normalizeSettings();
    rebuildItems();
    if (animated) layoutItems(true);
}
std::size_t TabNavigation::getSelectedIndex() const { return m_selectedIndex; }
const TabSelectorSettings& TabNavigation::getSettings() const { return m_settings; }

void TabNavigation::normalizeSettings() {
    m_settings.fontScale = clampValue(m_settings.fontScale, 0.35f, 1.5f);
    m_settings.selectedScale = clampValue(m_settings.selectedScale, 1.f, 1.5f);
    m_settings.selectedOpacity = clampValue(m_settings.selectedOpacity, 1.f, 1.f);
    m_settings.inactiveOpacity = clampValue(m_settings.inactiveOpacity, 0.12f, 0.85f);
    m_settings.itemSpacing = clampValue(m_settings.itemSpacing, 4.f, 40.f);
    m_settings.selectedSeparation = clampValue(m_settings.selectedSeparation, 0.f, 32.f);
    m_settings.animationDuration = clampValue(m_settings.animationDuration, 0.05f, 0.8f);
    m_settings.buttonHorizontalPadding = clampValue(m_settings.buttonHorizontalPadding, 4.f, 32.f);
    m_settings.buttonVerticalPadding = clampValue(m_settings.buttonVerticalPadding, 2.f, 20.f);
    m_settings.itemHeight = clampValue(m_settings.itemHeight, 24.f, 64.f);
}

void TabNavigation::rebuildItems() {
    removeAllChildrenWithCleanup(true);
    m_items.clear();
    m_items.reserve(m_tabs.size());
    for (const auto& name : m_tabs) {
        TabItem item;
        if (m_settings.style == TabSelectorStyle::VanillaButtons) {
            item.background = CCSprite::create("square02_001.png");
            if (item.background) {
                item.background->setAnchorPoint({0.f, 0.f});
                item.background->setOpacity(0);
                addChild(item.background, 0);
            }
        }
        item.label = CCLabelBMFont::create(name.c_str(), "bigFont.fnt");
        if (!item.label) {
            if (item.background) item.background->removeFromParentAndCleanup(true);
            continue;
        }
        item.label->setAnchorPoint({0.5f, 0.5f});
        item.label->setScale(m_settings.fontScale);
        addChild(item.label, 1);
        item.naturalWidth = item.label->getContentSize().width * m_settings.fontScale;
        m_items.push_back(item);
    }
    layoutItems(false);
}

void TabNavigation::layoutItems(bool animated) {
    if (m_items.empty()) { setContentSize({0.f, 0.f}); return; }

    const float rowHeight = m_settings.itemHeight + m_settings.buttonVerticalPadding * 2.f;
    float totalHeight = 0.f;
    float maxWidth = 0.f;
    std::vector<float> heights(m_items.size());
    for (std::size_t i = 0; i < m_items.size(); ++i) {
        const bool selected = i == m_selectedIndex;
        const float textHeight = rowHeight * (selected ? m_settings.selectedScale : 1.f);
        heights[i] = textHeight;
        totalHeight += textHeight;
        maxWidth = std::max(maxWidth, m_items[i].naturalWidth + m_settings.buttonHorizontalPadding * 2.f);
        if (i + 1 < m_items.size()) {
            totalHeight += m_settings.itemSpacing;
            if (i == m_selectedIndex || i + 1 == m_selectedIndex)
                totalHeight += m_settings.selectedSeparation;
        }
    }
    setContentSize({maxWidth, totalHeight});

    float cursorY = totalHeight;
    for (std::size_t i = 0; i < m_items.size(); ++i) {
        auto& item = m_items[i];
        const float h = heights[i];
        const float centerY = cursorY - h * 0.5f;
        const CCPoint target{maxWidth * 0.5f, centerY};
        auto move = [animated, this](CCNode* node, CCPoint p) {
            if (!node) return;
            node->stopActionByTag(4301);
            if (animated) {
                auto action = CCEaseSineOut::create(CCMoveTo::create(m_settings.animationDuration, p));
                action->setTag(4301);
                node->runAction(action);
            } else node->setPosition(p);
        };
        move(item.label, target);
        if (item.background) {
            const auto ts = item.background->getContentSize();
            const float bw = item.naturalWidth + m_settings.buttonHorizontalPadding * 2.f;
            const float bh = rowHeight;
            if (ts.width > 0.f && ts.height > 0.f) {
                item.background->setScaleX(bw / ts.width);
                item.background->setScaleY(bh / ts.height);
            }
            move(item.background, {maxWidth * 0.5f - bw * 0.5f, centerY - bh * 0.5f});
        }
        cursorY -= h;
        if (i + 1 < m_items.size()) {
            cursorY -= m_settings.itemSpacing;
            if (i == m_selectedIndex || i + 1 == m_selectedIndex)
                cursorY -= m_settings.selectedSeparation;
        }
        applyItemState(i, animated);
    }
}

void TabNavigation::applyItemState(std::size_t index, bool animated) {
    if (index >= m_items.size()) return;
    auto& item = m_items[index];
    const bool selected = index == m_selectedIndex;
    const float scale = m_settings.fontScale * (selected ? m_settings.selectedScale : 1.f);
    const auto opacity = static_cast<GLubyte>(std::lround(
        255.f * (selected ? 1.f : m_settings.inactiveOpacity)));
    if (item.label) {
        item.label->stopActionByTag(4101);
        item.label->stopActionByTag(4102);
        if (animated) {
            auto a = CCEaseSineOut::create(CCScaleTo::create(m_settings.animationDuration, scale));
            a->setTag(4101);
            auto b = CCEaseSineOut::create(CCFadeTo::create(m_settings.animationDuration, opacity));
            b->setTag(4102);
            item.label->runAction(a);
            item.label->runAction(b);
        } else {
            item.label->setScale(scale);
            item.label->setOpacity(opacity);
        }
    }
    if (item.background) {
        const GLubyte bgOpacity = selected ? 190 : 72;
        item.background->stopActionByTag(4201);
        if (animated) {
            auto a = CCEaseSineOut::create(CCFadeTo::create(m_settings.animationDuration, bgOpacity));
            a->setTag(4201);
            item.background->runAction(a);
        } else item.background->setOpacity(bgOpacity);
        item.background->setColor(selected ? ccColor3B{138,101,214} : ccColor3B{110,110,118});
    }
}

int TabNavigation::hitTest(CCPoint point) const {
    for (std::size_t i = 0; i < m_items.size(); ++i) {
        const auto& item = m_items[i];
        if (!item.label) continue;
        CCRect bounds = item.label->boundingBox();
        if (item.background) bounds = item.background->boundingBox();
        else {
            bounds.origin.x -= HIT_PADDING;
            bounds.origin.y -= HIT_PADDING;
            bounds.size.width += HIT_PADDING * 2.f;
            bounds.size.height += HIT_PADDING * 2.f;
        }
        if (bounds.containsPoint(point)) return static_cast<int>(i);
    }
    return -1;
}
bool TabNavigation::ccTouchBegan(CCTouch* touch, CCEvent*) {
    m_touchedIndex = hitTest(convertToNodeSpace(touch->getLocation()));
    return m_touchedIndex >= 0;
}
void TabNavigation::ccTouchMoved(CCTouch*, CCEvent*) {}
void TabNavigation::ccTouchEnded(CCTouch* touch, CCEvent*) {
    if (m_touchedIndex < 0) return;
    const int released = hitTest(convertToNodeSpace(touch->getLocation()));
    const int touched = m_touchedIndex;
    m_touchedIndex = -1;
    if (released == touched) setSelectedIndex(static_cast<std::size_t>(touched), true);
}
void TabNavigation::ccTouchCancelled(CCTouch*, CCEvent*) { m_touchedIndex = -1; }
void TabNavigation::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}
} // namespace sunrise::ui
