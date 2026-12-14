# Tab selector customization

Sunrise exposes two tab-selector styles through `TabSelectorStyle`:

- `VanillaButtons`: each tab has a visible rounded button surface.
- `TextOnly`: tabs are labels without button backgrounds.

In `TextOnly`, the active label grows, remains at the configured selected opacity, and the inactive labels fade. The selected label also creates extra spacing on either side; the positions animate with a sine easing curve when selection changes.

The initial API is `TabNavigation` plus `TabSelectorSettings`. It is a reusable UI component; the settings screen and persistent user-facing controls still need to be connected when the main panel is implemented.

| Setting | Meaning | Supported range |
|---|---|---:|
| `fontScale` | Base label size | 0.35–1.5 |
| `selectedScale` | Active label multiplier | 1.0–1.5 |
| `selectedOpacity` | Active label opacity | 0.65–1.0 |
| `inactiveOpacity` | Other labels opacity | 0.12–0.85 |
| `itemSpacing` | Normal distance between tabs | 4–64 |
| `selectedSeparation` | Extra gap around active tab | 0–48 |
| `animationDuration` | Transition duration in seconds | 0.05–0.8 |
| `buttonHorizontalPadding` | Horizontal padding in button mode | 4–32 |
| `buttonVerticalPadding` | Vertical padding in button mode | 2–20 |
