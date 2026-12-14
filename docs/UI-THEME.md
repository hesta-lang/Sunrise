# Sunrise UI theme

## Color tinting

Sunrise uses one freely selected accent color instead of a collection of fixed themes.
The theme derives component colors from that accent and the selected appearance:

- Dark or light surfaces
- Primary, soft and pressed accent states
- Borders, highlights and disabled states
- Text color chosen for contrast against the accent

Tint intensity controls how strongly the accent appears on surfaces. It does not reduce
the saturation of the main accent or change the selected color itself.

## Floating launcher

The launcher follows the proportions of a modern rounded-square mobile app icon:
rounded corners, a centered Sunrise symbol, a restrained shadow and a subtle top
highlight. It inherits the panel accent by default. Its shape and symbol remain Sunrise
branding rather than copying Apple's icon artwork.

Initial layout values are documented in `src/ui/floating/FloatingButtonStyle.hpp`.
Rendering, drag handling, viewport clamping and saved-position support are separate
implementation steps.

## Current implementation scope

`src/ui/theme/Theme.hpp` and `Theme.cpp` provide the platform-independent palette
generator. Persistence and Cocos2d rendering are intentionally kept outside this core
so the same theme rules can be used on Android, iOS, Windows and macOS.
