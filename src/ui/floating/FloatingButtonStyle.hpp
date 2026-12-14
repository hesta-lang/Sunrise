#pragma once

#include "../theme/Theme.hpp"

namespace sunrise::ui {

// Visual specification for Sunrise's floating launcher.
// The renderer should use a rounded-square sprite/mask rather than a platform icon asset.
struct FloatingButtonStyle {
    float size = 56.f;
    float cornerRadius = 17.f;
    float symbolScale = 0.46f;
    float shadowOpacity = 0.24f;
    float shadowOffsetY = -3.f;
    float highlightOpacity = 0.20f;
    bool inheritAccent = true;
};

inline Color floatingButtonFill(const ThemePalette& palette) {
    return palette.accent;
}

inline Color floatingButtonSymbol(const ThemePalette& palette) {
    return palette.onAccent;
}

} // namespace sunrise::ui
