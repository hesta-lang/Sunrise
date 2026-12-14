#include "Theme.hpp"

#include <algorithm>
#include <cmath>
#include <string>

namespace sunrise::ui {
namespace {

float clamp01(float value) {
    return std::clamp(value, 0.f, 1.f);
}

Color mix(Color from, Color to, float amount) {
    amount = clamp01(amount);
    return {
        from.r + (to.r - from.r) * amount,
        from.g + (to.g - from.g) * amount,
        from.b + (to.b - from.b) * amount,
        from.a + (to.a - from.a) * amount
    };
}

float linearize(float channel) {
    return channel <= 0.04045f
        ? channel / 12.92f
        : std::pow((channel + 0.055f) / 1.055f, 2.4f);
}

float luminance(Color color) {
    return 0.2126f * linearize(color.r)
         + 0.7152f * linearize(color.g)
         + 0.0722f * linearize(color.b);
}

Color contrastText(Color background) {
    return luminance(background) > 0.42f
        ? Color{0.08f, 0.08f, 0.10f, 1.f}
        : Color{1.f, 1.f, 1.f, 1.f};
}

int hexDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + c - 'a';
    if (c >= 'A' && c <= 'F') return 10 + c - 'A';
    return -1;
}

bool parseByte(std::string_view value, std::size_t offset, float& result) {
    const int high = hexDigit(value[offset]);
    const int low = hexDigit(value[offset + 1]);
    if (high < 0 || low < 0) return false;
    result = static_cast<float>(high * 16 + low) / 255.f;
    return true;
}

} // namespace

Color Color::fromHex(std::string_view hex, float alpha) {
    if (!hex.empty() && hex.front() == '#') hex.remove_prefix(1);
    if (hex.size() != 6 && hex.size() != 8) return {0.54f, 0.40f, 0.84f, clamp01(alpha)};

    Color color;
    if (!parseByte(hex, 0, color.r)
        || !parseByte(hex, 2, color.g)
        || !parseByte(hex, 4, color.b)) {
        return {0.54f, 0.40f, 0.84f, clamp01(alpha)};
    }

    color.a = clamp01(alpha);
    if (hex.size() == 8 && !parseByte(hex, 6, color.a)) {
        color.a = clamp01(alpha);
    }
    return color;
}

std::uint32_t Color::toRGBA8() const {
    const auto byte = [](float value) {
        return static_cast<std::uint32_t>(std::lround(clamp01(value) * 255.f));
    };
    return (byte(r) << 24) | (byte(g) << 16) | (byte(b) << 8) | byte(a);
}

Theme::Theme(ThemeSettings settings) : m_settings(settings) {
    rebuild();
}

void Theme::setSettings(ThemeSettings settings) {
    settings.tintIntensity = clamp01(settings.tintIntensity);
    m_settings = settings;
    rebuild();
}

const ThemeSettings& Theme::settings() const {
    return m_settings;
}

const ThemePalette& Theme::palette() const {
    return m_palette;
}

void Theme::rebuild() {
    const bool dark = m_settings.appearance == Appearance::Dark;
    const Color neutral = dark
        ? Color{0.075f, 0.075f, 0.09f, 1.f}
        : Color{0.94f, 0.94f, 0.96f, 1.f};
    const Color raised = dark
        ? Color{0.12f, 0.12f, 0.145f, 1.f}
        : Color{1.f, 1.f, 1.f, 1.f};
    const float tint = clamp01(m_settings.tintIntensity);

    m_palette.surfaceStyle = m_settings.surfaceStyle;
    m_palette.accent = m_settings.accent;
    m_palette.accent.a = 1.f;
    m_palette.accentSoft = mix(neutral, m_settings.accent, 0.22f + tint * 0.48f);
    m_palette.accentStrong = mix(m_settings.accent,
        dark ? Color{1.f, 1.f, 1.f, 1.f} : Color{0.04f, 0.04f, 0.05f, 1.f},
        dark ? 0.16f : 0.12f);
    m_palette.background = neutral;
    m_palette.surface = mix(raised, m_settings.accent, tint * 0.16f);
    m_palette.surfaceRaised = mix(dark
        ? Color{0.16f, 0.16f, 0.19f, 1.f}
        : Color{1.f, 1.f, 1.f, 1.f}, m_settings.accent, tint * 0.22f);
    m_palette.surfaceTinted = mix(neutral, m_settings.accent, 0.08f + tint * 0.42f);
    m_palette.border = mix(dark
        ? Color{0.27f, 0.27f, 0.31f, 1.f}
        : Color{0.78f, 0.78f, 0.82f, 1.f}, m_settings.accent, tint * 0.30f);
    m_palette.text = dark
        ? Color{0.96f, 0.96f, 0.98f, 1.f}
        : Color{0.10f, 0.10f, 0.12f, 1.f};
    m_palette.textMuted = dark
        ? Color{0.66f, 0.66f, 0.70f, 1.f}
        : Color{0.40f, 0.40f, 0.44f, 1.f};
    m_palette.onAccent = contrastText(m_settings.accent);
    m_palette.highlight = mix(m_settings.accent, Color{1.f, 1.f, 1.f, 1.f}, 0.24f);
    m_palette.pressed = mix(m_settings.accent, neutral, 0.20f);
    m_palette.disabled = mix(neutral, m_palette.textMuted, 0.18f);
}

} // namespace sunrise::ui
