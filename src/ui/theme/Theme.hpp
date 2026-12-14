#pragma once

#include <cstdint>
#include <string_view>

namespace sunrise::ui {

struct Color {
    float r = 0.f;
    float g = 0.f;
    float b = 0.f;
    float a = 1.f;

    static Color fromHex(std::string_view hex, float alpha = 1.f);
    [[nodiscard]] std::uint32_t toRGBA8() const;
};

enum class Appearance { Dark, Light };
enum class SurfaceStyle { LiquidGlass, Normal };

struct ThemeSettings {
    Color accent = Color::fromHex("#8A65D6");
    Appearance appearance = Appearance::Dark;
    SurfaceStyle surfaceStyle = SurfaceStyle::LiquidGlass;
    float tintIntensity = 0.18f;
};

struct ThemePalette {
    Color accent, accentSoft, accentStrong;
    Color background, surface, surfaceRaised, surfaceTinted;
    Color border, text, textMuted, onAccent, highlight, pressed, disabled;
    Color glassOverlay;
    float surfaceOpacity = 1.f;
    bool usesGlass = true;
};

class Theme {
public:
    explicit Theme(ThemeSettings settings = {});
    void setSettings(ThemeSettings settings);
    [[nodiscard]] const ThemeSettings& settings() const;
    [[nodiscard]] const ThemePalette& palette() const;

private:
    void rebuild();
    ThemeSettings m_settings;
    ThemePalette m_palette;
};

} // namespace sunrise::ui
