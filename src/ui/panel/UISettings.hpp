#pragma once
#include <Geode/Geode.hpp>
#include "../theme/Theme.hpp"
#include "CategoryPanelLayout.hpp"
namespace sunrise::ui {
struct UISettings {
 SurfaceStyle surfaceStyle=SurfaceStyle::LiquidGlass;
 CategorySide categorySide=CategorySide::Left;
 static UISettings load();
 void save()const;
 [[nodiscard]] ThemeSettings makeThemeSettings(ThemeSettings base={})const;
};
} // namespace sunrise::ui
