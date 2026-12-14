# Category navigation and appearance

Sunrise's reusable `TabNavigation` supports horizontal and vertical layouts. The intended category layout defaults to a vertical selector on the **left** of the hack content.

- `TabNavigationOrientation::Vertical`: category labels stack vertically.
- `TabNavigationOrientation::Horizontal`: horizontal row.
- `TabBarSide::Left` / `TabBarSide::Right`: parent-panel placement setting. The parent owns the two-column layout.
- Defaults: `orientation = Vertical`, `side = Left`.

The selector retains animated selection: active text grows, inactive text fades, and neighboring labels move to create extra space. Scale, opacity, spacing, and animation duration remain configurable.

## Selector style

- `VanillaButtons`: visible button surfaces.
- `TextOnly`: labels without button backgrounds.

## Global surface appearance

`ThemeSettings::surfaceStyle` selects `SurfaceStyle::LiquidGlass` (default) or `SurfaceStyle::Normal`. The choice is exposed through `ThemePalette::surfaceStyle` for consistent use by panel and control renderers. Actual glass rendering and the user-facing settings screen are not yet connected.

## Tab settings

| Setting | Meaning | Supported range |
|---|---|---:|
| `fontScale` | Base label size | 0.35–1.5 |
| `selectedScale` | Active label multiplier | 1.0–1.5 |
| `selectedOpacity` | Active label opacity | 0.65–1.0 |
| `inactiveOpacity` | Other labels opacity | 0.12–0.85 |
| `itemSpacing` | Normal distance between tabs | 4–64 |
| `selectedSeparation` | Extra gap around active tab | 0–48 |
| `animationDuration` | Transition duration in seconds | 0.05–0.8 |
| `buttonHorizontalPadding` | Horizontal button padding | 4–32 |
| `buttonVerticalPadding` | Vertical button padding | 2–20 |
