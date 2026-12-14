#include "UISettings.hpp"
namespace sunrise::ui {
namespace {
constexpr char STYLE_KEY[]="sunrise-surface-style";
constexpr char SIDE_KEY[]="sunrise-category-side";
}
UISettings UISettings::load(){
 UISettings s;
 auto mod=geode::Mod::get();
 s.surfaceStyle=mod->getSavedValue<bool>(STYLE_KEY,true)?SurfaceStyle::LiquidGlass:SurfaceStyle::Normal;
 s.categorySide=mod->getSavedValue<bool>(SIDE_KEY,false)?CategorySide::Right:CategorySide::Left;
 return s;
}
void UISettings::save()const{
 auto mod=geode::Mod::get();
 mod->setSavedValue<bool>(STYLE_KEY,surfaceStyle==SurfaceStyle::LiquidGlass);
 mod->setSavedValue<bool>(SIDE_KEY,categorySide==CategorySide::Right);
}
ThemeSettings UISettings::makeThemeSettings(ThemeSettings base)const{base.surfaceStyle=surfaceStyle;return base;}
} // namespace sunrise::ui
