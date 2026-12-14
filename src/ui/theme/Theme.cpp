#include "Theme.hpp"

#include <algorithm>
#include <cmath>

namespace sunrise::ui {
namespace {
float clamp01(float value) { return std::clamp(value, 0.f, 1.f); }

Color mix(Color from, Color to, float amount) {
    amount = clamp01(amount);
    return {
        from.r + (to.r - from.r) * amount,
        from.g + (to.g - from.g) * amount,
        from.b + (to.b - from.b) * amount,
        from.a + (to.a - from.a) * amount
    };
}

float linearize(float c) {
    return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
}
float luminance(Color c) {
    return 0.2126f * linearize(c.r) + 0.7152f * linearize(c.g) + 0.0722f * linearize(c.b);
}
Color contrastText(Color bg) {
    return luminance(bg) > 0.42f
        ? Color{0.08f, 0.08f, 0.10f, 1.f}
        : Color{1.f, 1.f, 1.f, 1.f};
}
int hexDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + c - 'a';
    if (c >= 'A' && c <= 'F') return 10 + c - 'A';
    return -1;
}
bool parseByte(std::string_view s, std::size_t i, float& out) {
    int hi = hexDigit(s[i]), lo = hexDigit(s[i + 1]);
    if (hi < 0 || lo < 0) return false;
    out = static_cast<float>(hi * 16 + lo) / 255.f;
    return true;
}
}

Color Color::fromHex(std::string_view hex, float alpha) {
    if (!hex.empty() && hex.front() == '#') hex.remove_prefix(1);
    if (hex.size() != 6 && hex.size() != 8)
        return {0.54f, 0.40f, 0.84f, clamp01(alpha)};
    Color c;
    if (!parseByte(hex, 0, c.r) || !parseByte(hex, 2, c.g) || !parseByte(hex, 4, c.b))
        return {0.54f, 0.40f, 0.84f, clamp01(alpha)};
    c.a = clamp01(alpha);
    if (hex.size() == 8 && !parseByte(hex, 6, c.a)) c.a = clamp01(alpha);
    return c;
}

std::uint32_t Color::toRGBA8() const {
    auto byte = [](float v) { return static_cast<std::uint32_t>(std::lround(clamp01(v) * 255.f)); };
    return (byte(r) << 24) | (byte(g) << 16) | (byte(b) << 8) | byte(a);
}

Theme::Theme(ThemeSettings settings) : m_settings(settings) { rebuild(); }
void Theme::setSettings(ThemeSettings settings) {
    settings.tintIntensity = clamp01(settings.tintIntensity);
    m_settings = settings;
    rebuild();
}
const ThemeSettings& Theme::settings() const { return m_settings; }
const ThemePalette& Theme::palette() const { return m_palette; }

void Theme::rebuild() {
    const bool dark = m_settings.appearance == Appearance::Dark;
    const bool glass = m_settings.surfaceStyle == SurfaceStyle::LiquidGlass;
    const Color neutral = dark ? Color{0.075f, 0.075f, 0.09f, 1.f}
                               : Color{0.94f, 0.94f, 0.96f, 1.f};
    const Color raised = dark ? Color{0.12f, 0.12f, 0.145f, 1.f}
                              : Color{1.f, 1.f, 1.f, 1.f};
    const float tint = clamp01(m_settings.tintIntensity);

    m_palette.accent = m_settings.accent;
    m_palette.accent.a = 1.f;
    m_palette.accentSoft = mix(neutral, m_settings.accent, 0.22f + tint * 0.48f);
    m_palette.accentStrong = mix(m_settings.accent,
        dark ? Color{1.f, 1.f, 1.f, 1.f} : Color{0.04f, 0.04f, 0.05f, 1.f},
        dark ? 0.16f : 0.12f);
    m_palette.background = neutral;
    m_palette.surface = mix(raised, m_settings.accent, tint * 0.16f);
    m_palette.surfaceRaised = mix(dark ? Color{0.16f, 0.16f, 0.19f, 1.f} : raised,
                                  m_settings.accent, tint * 0.22f);
    m_palette.surfaceTinted = mix(neutral, m_settings.accent, 0.08f + tint * 0.42f);
    m_palette.border = mix(dark ? Color{0.27f, 0.27f, 0.31f, 1.f}
                                : Color{0.78f, 0.78f, 0.82f, 1.f},
                           m_settings.accent, tint * 0.30f);
    m_palette.text = dark ? Color{0.96f, 0.96f, 0.98f, 1.f}
                          : Color{0.10f, 0.10f, 0.12f, 1.f};
    m_palette.textMuted = dark ? Color{0.66f, 0.66f, 0.70f, 1.f}
                               : Color{0.40f, 0.40f, 0.44f, 1.f};
    m_palette.onAccent = contrastText(m_settings.accent);
    m_palette.highlight = mix(m_settings.accent, Color{1.f, 1.f, 1.f, 1.f}, 0.24f);
    m_palette.pressed = mix(m_settings.accent, neutral, 0.20f);
    m_palette.disabled = mix(neutral, m_palette.textMuted, 0.18f);

    // Cocos2d does not provide backdrop blur by itself. This palette supplies
    // translucent glass surfaces and highlights; a blur pass can be added later.
    m_palette.usesGlass = glass;
    m_palette.surfaceOpacity = glass ? 0.78f : 1.f;
    m_palette.glassOverlay = glass
        ? Color{1.f, 1.f, 1.f, dark ? 0.12f : 0.38f}
        : Color{0.f, 0.f, 0.f, 0.f};
    if (!glass) {
        m_palette.surface = raised;
        m_palette.surfaceRaised = dark ? Color{0.16f, 0.16f, 0.19f, 1.f} : raised;
    }
}
} // namespace sunrise::ui
