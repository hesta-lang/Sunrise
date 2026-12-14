#include <Geode/Geode.hpp>

#include "ui/floating/FloatingButton.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    log::info("Sunrise loaded successfully.");

    auto button = sunrise::ui::FloatingButton::get();
    if (button) {
        OverlayManager::get()->addChild(button);
        log::info("Sunrise floating launcher attached.");
    } else {
        log::error("Sunrise floating launcher could not be initialized.");
    }
}
