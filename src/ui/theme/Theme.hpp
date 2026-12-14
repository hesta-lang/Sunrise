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

enum class Appearance {
    Dark,
    Light
};

enum class SurfaceStyle {
    LiquidGlass,
    Normal
};

struct ThemeSettings {
    Color accent = Color::fromHex("#8A65D6");
    Appearance appearance = Appearance::Dark;
    SurfaceStyle surfaceStyle = SurfaceStyle::LiquidGlass;
    // 0 = neutral surfaces, 1 = fully accent-tinted surfaces.
    float tintIntensity = 0.18f;
};

struct ThemePalette {
    SurfaceStyle surfaceStyle = SurfaceStyle::LiquidGlass;
    Color accent;
    Color accentSoft;
    Color accentStrong;
    Color background;
    Color surface;
    Color surfaceRaised;
    Color surfaceTinted;
    Color border;
    Color text;
    Color textMuted;
    Color onAccent;
    Color highlight;
    Color pressed;
    Color disabled;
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
