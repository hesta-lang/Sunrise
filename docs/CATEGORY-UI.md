# Category navigation and appearance

- Category tabs are arranged vertically, one above another.
- `CategoryPanelLayout` places the category column beside the hacks/content area.
- The default is `CategorySide::Left`; callers can switch to `CategorySide::Right`.
- Selection animates label scale, opacity, and spacing using a sine-out transition.
- The selected category is always fully opaque.
- `SurfaceStyle::LiquidGlass` and `SurfaceStyle::Normal` are global theme modes.

## Rendering limitation

Liquid Glass currently supplies translucent surface and highlight palette values. Cocos2d does not provide backdrop blur through this theme layer, so a true background blur pass is not implemented. The main panel and in-game settings screen still need to be connected to these components.
