#include "TabNavigation.hpp"

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace sunrise::ui {
namespace {

constexpr float ITEM_HEIGHT = 38.f;
constexpr float HIT_PADDING = 7.f;

float clampValue(float value, float low, float high) {
    return std::clamp(value, low, high);
}

} // namespace

TabNavigation* TabNavigation::create(
    std::vector<std::string> tabs,
    TabSelectorSettings settings
) {
    auto ret = new TabNavigation();
    if (ret->init(std::move(tabs), settings)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool TabNavigation::init(
    std::vector<std::string> tabs,
    TabSelectorSettings settings
) {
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
    m_selectedIndex = m_tabs.empty()
        ? 0
        : std::min(m_selectedIndex, m_tabs.size() - 1);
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
}

std::size_t TabNavigation::getSelectedIndex() const {
    return m_selectedIndex;
}

const TabSelectorSettings& TabNavigation::getSettings() const {
    return m_settings;
}

void TabNavigation::normalizeSettings() {
    m_settings.fontScale = clampValue(m_settings.fontScale, 0.35f, 1.5f);
    m_settings.selectedScale = clampValue(m_settings.selectedScale, 1.0f, 1.5f);
    m_settings.selectedOpacity = clampValue(m_settings.selectedOpacity, 0.65f, 1.0f);
    m_settings.inactiveOpacity = clampValue(m_settings.inactiveOpacity, 0.12f, 0.85f);
    m_settings.itemSpacing = clampValue(m_settings.itemSpacing, 4.f, 64.f);
    m_settings.selectedSeparation = clampValue(m_settings.selectedSeparation, 0.f, 48.f);
    m_settings.animationDuration = clampValue(m_settings.animationDuration, 0.05f, 0.8f);
    m_settings.buttonHorizontalPadding = clampValue(m_settings.buttonHorizontalPadding, 4.f, 32.f);
    m_settings.buttonVerticalPadding = clampValue(m_settings.buttonVerticalPadding, 2.f, 20.f);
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
                item.background->setAnchorPoint({0.5f, 0.5f});
                item.background->setOpacity(0);
                addChild(item.background, 0);
            }
        }

        item.label = CCLabelBMFont::create(name.c_str(), "bigFont.fnt");
        if (!item.label) continue;

        item.label->setAnchorPoint({0.5f, 0.5f});
        item.label->setScale(m_settings.fontScale);
        addChild(item.label, 1);

        item.naturalWidth = item.label->getContentSize().width * m_settings.fontScale;
        m_items.push_back(item);
    }

    layoutItems(false);
}

void TabNavigation::layoutItems(bool animated) {
    if (m_items.empty()) {
        setContentSize({0.f, ITEM_HEIGHT});
        return;
    }

    const bool vertical = m_settings.orientation == TabNavigationOrientation::Vertical;
    std::vector<float> primarySizes(m_items.size(), 0.f);
    std::vector<float> secondarySizes(m_items.size(), 0.f);
    std::vector<float> paddings(m_items.size(), 0.f);
    float totalPrimary = 0.f;
    float maxSecondary = 0.f;

    for (std::size_t i = 0; i < m_items.size(); ++i) {
        const bool selected = i == m_selectedIndex;
        const float scale = selected ? m_settings.selectedScale : 1.f;
        const auto labelSize = m_items[i].label ? m_items[i].label->getContentSize() : CCSize{0.f, 0.f};
        const float width = m_items[i].naturalWidth * scale;
        const float height = labelSize.height * m_settings.fontScale * scale;
        primarySizes[i] = vertical ? height : width;
        secondarySizes[i] = vertical ? width : height;
        paddings[i] = m_settings.style == TabSelectorStyle::VanillaButtons
            ? (vertical ? m_settings.buttonVerticalPadding : m_settings.buttonHorizontalPadding) : 0.f;
        totalPrimary += primarySizes[i] + paddings[i] * 2.f;
        maxSecondary = std::max(maxSecondary, secondarySizes[i] + paddings[i] * 2.f);
    }

    for (std::size_t i = 0; i + 1 < m_items.size(); ++i) {
        totalPrimary += m_settings.itemSpacing;
        if (m_settings.style == TabSelectorStyle::TextOnly
            && (i == m_selectedIndex || i + 1 == m_selectedIndex)) {
            totalPrimary += m_settings.selectedSeparation;
        }
    }

    const float width = vertical ? maxSecondary : totalPrimary;
    const float height = vertical ? totalPrimary : std::max(ITEM_HEIGHT, maxSecondary)
        + m_settings.buttonVerticalPadding * 2.f;
    setContentSize({width, height});

    float cursor = vertical ? height : 0.f;
    for (std::size_t i = 0; i < m_items.size(); ++i) {
        auto& item = m_items[i];
        const float primary = primarySizes[i];
        const float padding = paddings[i];
        const CCPoint target = vertical
            ? CCPoint{width * 0.5f, cursor - padding - primary * 0.5f}
            : CCPoint{cursor + padding + primary * 0.5f, height * 0.5f};

        auto moveNode = [animated, this](CCNode* node, CCPoint position) {
            if (!node) return;
            node->stopActionByTag(4103);
            if (animated) {
                auto move = CCEaseSineOut::create(CCMoveTo::create(m_settings.animationDuration, position));
                move->setTag(4103);
                node->runAction(move);
            } else {
                node->setPosition(position);
            }
        };

        moveNode(item.label, target);
        if (item.background) {
            const float bgWidth = item.naturalWidth + m_settings.buttonHorizontalPadding * 2.f;
            const float bgHeight = ITEM_HEIGHT + m_settings.buttonVerticalPadding * 2.f;
            const auto textureSize = item.background->getContentSize();
            if (textureSize.width > 0.f && textureSize.height > 0.f) {
                item.background->setScaleX(bgWidth / textureSize.width);
                item.background->setScaleY(bgHeight / textureSize.height);
            }
            moveNode(item.background, target);
        }

        if (vertical) {
            cursor -= primary + padding * 2.f;
            if (i + 1 < m_items.size()) {
                cursor -= m_settings.itemSpacing;
                if (m_settings.style == TabSelectorStyle::TextOnly
                    && (i == m_selectedIndex || i + 1 == m_selectedIndex)) cursor -= m_settings.selectedSeparation;
            }
        } else {
            cursor += primary + padding * 2.f;
            if (i + 1 < m_items.size()) {
                cursor += m_settings.itemSpacing;
                if (m_settings.style == TabSelectorStyle::TextOnly
                    && (i == m_selectedIndex || i + 1 == m_selectedIndex)) cursor += m_settings.selectedSeparation;
            }
        }
    }

    for (std::size_t i = 0; i < m_items.size(); ++i) applyItemState(i, animated);
}

void TabNavigation::applyItemState(std::size_t index, bool animated) {
    if (index >= m_items.size()) return;

    auto& item = m_items[index];
    const bool selected = index == m_selectedIndex;
    const float targetScale = m_settings.fontScale
        * (selected ? m_settings.selectedScale : 1.f);
    const GLubyte targetOpacity = static_cast<GLubyte>(std::lround(
        255.f * (selected ? m_settings.selectedOpacity : m_settings.inactiveOpacity)
    ));

    if (item.label) {
        item.label->stopActionByTag(4101);
        item.label->stopActionByTag(4102);
        if (animated) {
            auto scale = CCEaseSineOut::create(
                CCScaleTo::create(m_settings.animationDuration, targetScale)
            );
            scale->setTag(4101);
            auto fade = CCEaseSineOut::create(
                CCFadeTo::create(m_settings.animationDuration, targetOpacity)
            );
            fade->setTag(4102);
            item.label->runAction(scale);
            item.label->runAction(fade);
        } else {
            item.label->setScale(targetScale);
            item.label->setOpacity(targetOpacity);
        }
    }

    if (item.background) {
        const GLubyte bgOpacity = selected ? 190 : 72;
        item.background->stopActionByTag(4201);
        if (animated) {
            auto fade = CCEaseSineOut::create(
                CCFadeTo::create(m_settings.animationDuration, bgOpacity)
            );
            fade->setTag(4201);
            item.background->runAction(fade);
        } else {
            item.background->setOpacity(bgOpacity);
        }
        item.background->setColor(selected
            ? ccColor3B{138, 101, 214}
            : ccColor3B{110, 110, 118});
    }
}

int TabNavigation::hitTest(CCPoint point) const {
    for (std::size_t i = 0; i < m_items.size(); ++i) {
        const auto& item = m_items[i];
        if (!item.label) continue;
        auto bounds = item.label->boundingBox();
        if (item.background) {
            const auto button = item.background->boundingBox();
            const float left = std::min(bounds.getMinX(), button.getMinX());
            const float bottom = std::min(bounds.getMinY(), button.getMinY());
            const float right = std::max(bounds.getMaxX(), button.getMaxX());
            const float top = std::max(bounds.getMaxY(), button.getMaxY());
            bounds = CCRect(left, bottom, right - left, top - bottom);
        }
        bounds.origin.x -= HIT_PADDING;
        bounds.origin.y -= HIT_PADDING;
        bounds.size.width += HIT_PADDING * 2.f;
        bounds.size.height += HIT_PADDING * 2.f;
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

    if (released == touched) {
        setSelectedIndex(static_cast<std::size_t>(touched), true);
    }
}

void TabNavigation::ccTouchCancelled(CCTouch*, CCEvent*) {
    m_touchedIndex = -1;
}

void TabNavigation::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

} // namespace sunrise::ui
