#include "FloatingButton.hpp"

#include "../theme/Theme.hpp"

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace sunrise::ui {
namespace {

constexpr float BUTTON_SIZE = 58.f;
constexpr float CORNER_HIT_PADDING = 3.f;
constexpr float DRAG_THRESHOLD = 7.f;
constexpr char const* POS_X_KEY = "sunrise-floating-button-x";
constexpr char const* POS_Y_KEY = "sunrise-floating-button-y";
constexpr char const* ACCENT_KEY = "sunrise-accent-color";

ccColor3B toCocos(Color color) {
    const auto channel = [](float value) -> GLubyte {
        return static_cast<GLubyte>(std::lround(std::clamp(value, 0.f, 1.f) * 255.f));
    };
    return {channel(color.r), channel(color.g), channel(color.b)};
}

} // namespace

FloatingButton* FloatingButton::create() {
    auto ret = new FloatingButton();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

FloatingButton* FloatingButton::get() {
    static FloatingButton* instance = FloatingButton::create();
    return instance;
}

bool FloatingButton::init() {
    if (!CCMenu::init()) return false;

    this->setPosition({0.f, 0.f});
    this->setTouchEnabled(true);
    this->setZOrder(10000);
    this->scheduleUpdate();

    buildVisual();

    auto winSize = CCDirector::sharedDirector()->getWinSize();
    auto mod = Mod::get();
    const float defaultX = winSize.width - BUTTON_SIZE * 0.75f;
    const float defaultY = winSize.height * 0.5f;
    const float x = static_cast<float>(mod->getSavedValue<double>(POS_X_KEY, defaultX));
    const float y = static_cast<float>(mod->getSavedValue<double>(POS_Y_KEY, defaultY));
    m_background->setPosition({x, y});
    m_positionLoaded = true;
    clampToViewport();

    return true;
}

void FloatingButton::buildVisual() {
    this->removeAllChildrenWithCleanup(true);

    // square02_001 is a native Geometry Dash rounded-square sprite. It is
    // recolored at runtime, so the launcher follows the active Sunrise accent.
    m_background = CCSprite::create("square02_001.png");
    if (!m_background) {
        log::error("Sunrise: could not load square02_001.png for floating launcher.");
        return;
    }

    const auto size = m_background->getContentSize();
    const float scale = BUTTON_SIZE / std::max(size.width, size.height);
    m_background->setScale(scale);
    m_background->setAnchorPoint({0.5f, 0.5f});
    m_background->setOpacity(255);
    m_background->setColor({138, 101, 214});
    this->addChild(m_background, 0);

    // Use the game's bundled bitmap font to avoid external font dependencies.
    m_symbol = CCLabelBMFont::create("S", "bigFont.fnt");
    if (m_symbol) {
        m_symbol->setScale(0.72f);
        m_symbol->setPosition({0.f, 1.f});
        m_symbol->setColor({255, 255, 255});
        m_background->addChild(m_symbol, 2);
    }

    // A small translucent highlight gives the icon depth without turning the
    // whole launcher into a glass/neumorphic control.
    refreshAccent();
}

void FloatingButton::refreshAccent() {
    if (!m_background) return;

    auto mod = Mod::get();
    const auto hex = mod->getSavedValue<std::string>(ACCENT_KEY, "#8A65D6");
    ThemeSettings settings;
    settings.accent = Color::fromHex(hex);
    Theme theme(settings);

    m_background->setColor(toCocos(theme.palette().accent));
    if (m_symbol) m_symbol->setColor(toCocos(theme.palette().onAccent));
}

void FloatingButton::update(float) {
    if (!m_positionLoaded || !m_background) return;
    clampToViewport();
}

float FloatingButton::hitRadius() const {
    if (!m_background) return BUTTON_SIZE * 0.5f;
    return m_background->getScaledContentSize().width * 0.5f + CORNER_HIT_PADDING;
}

bool FloatingButton::ccTouchBegan(CCTouch* touch, CCEvent*) {
    if (!m_background || m_trackingTouch) return false;

    const auto point = this->convertToNodeSpace(touch->getLocation());
    const auto bounds = m_background->boundingBox();
    if (!bounds.containsPoint(point)) return false;

    m_trackingTouch = true;
    m_dragged = false;
    m_touchStart = point;
    m_touchOffset = {
        m_background->getPositionX() - point.x,
        m_background->getPositionY() - point.y
    };

    m_background->stopAllActions();
    m_background->runAction(CCScaleTo::create(0.08f, m_background->getScale() * 0.94f));
    return true;
}

void FloatingButton::ccTouchMoved(CCTouch* touch, CCEvent*) {
    if (!m_trackingTouch || !m_background) return;

    const auto point = this->convertToNodeSpace(touch->getLocation());
    if (!m_dragged && ccpDistance(point, m_touchStart) < DRAG_THRESHOLD) return;

    m_dragged = true;
    m_background->setPosition({
        point.x + m_touchOffset.x,
        point.y + m_touchOffset.y
    });
    clampToViewport();
}

void FloatingButton::ccTouchEnded(CCTouch*, CCEvent*) {
    if (!m_trackingTouch) return;
    m_trackingTouch = false;

    if (m_background) {
        m_background->stopAllActions();
        m_background->runAction(CCEaseBackOut::create(
            CCScaleTo::create(0.16f, BUTTON_SIZE / std::max(
                m_background->getContentSize().width,
                m_background->getContentSize().height
            ))
        ));
    }

    if (m_dragged) {
        savePosition();
    } else {
        // The launcher is intentionally only a launcher at this stage. The
        // panel action will be connected when MainPanel is implemented.
        log::info("Sunrise floating launcher tapped.");
    }
}

void FloatingButton::ccTouchCancelled(CCTouch* touch, CCEvent* event) {
    ccTouchEnded(touch, event);
}

void FloatingButton::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -1000, true);
}

void FloatingButton::clampToViewport() {
    if (!m_background) return;

    const auto winSize = CCDirector::sharedDirector()->getWinSize();
    const float halfW = m_background->getScaledContentSize().width * 0.5f;
    const float halfH = m_background->getScaledContentSize().height * 0.5f;
    const float minX = std::min(halfW, winSize.width * 0.5f);
    const float maxX = std::max(minX, winSize.width - halfW);
    const float minY = std::min(halfH, winSize.height * 0.5f);
    const float maxY = std::max(minY, winSize.height - halfH);

    auto position = m_background->getPosition();
    position.x = std::clamp(position.x, minX, maxX);
    position.y = std::clamp(position.y, minY, maxY);
    m_background->setPosition(position);
}

void FloatingButton::savePosition() const {
    if (!m_background) return;
    auto mod = Mod::get();
    mod->setSavedValue<double>(POS_X_KEY, m_background->getPositionX());
    mod->setSavedValue<double>(POS_Y_KEY, m_background->getPositionY());
}

} // namespace sunrise::ui
