#include "Theme.hpp"
#include <algorithm>
#include <cmath>
namespace sunrise::ui {
namespace {
float clamp01(float v) { return std::clamp(v, 0.f, 1.f); }
Color mix(Color a, Color b, float t) { t=clamp01(t); return {a.r+(b.r-a.r)*t,a.g+(b.g-a.g)*t,a.b+(b.b-a.b)*t,a.a+(b.a-a.a)*t}; }
float lin(float c) { return c<=0.04045f?c/12.92f:std::pow((c+0.055f)/1.055f,2.4f); }
Color contrast(Color c) { return 0.2126f*lin(c.r)+0.7152f*lin(c.g)+0.0722f*lin(c.b)>0.42f?Color{.08f,.08f,.1f,1.f}:Color{1.f,1.f,1.f,1.f}; }
int digit(char c) { if(c>='0'&&c<='9')return c-'0'; if(c>='a'&&c<='f')return c-'a'+10; if(c>='A'&&c<='F')return c-'A'+10; return -1; }
bool byte(std::string_view s,std::size_t i,float& v){int a=digit(s[i]),b=digit(s[i+1]);if(a<0||b<0)return false;v=float(a*16+b)/255.f;return true;}
}
Color Color::fromHex(std::string_view s,float alpha){if(!s.empty()&&s.front()=='#')s.remove_prefix(1);if(s.size()!=6&&s.size()!=8)return{.54f,.4f,.84f,clamp01(alpha)};Color c;if(!byte(s,0,c.r)||!byte(s,2,c.g)||!byte(s,4,c.b))return{.54f,.4f,.84f,clamp01(alpha)};c.a=clamp01(alpha);if(s.size()==8&&!byte(s,6,c.a))c.a=clamp01(alpha);return c;}
std::uint32_t Color::toRGBA8()const{auto channel=[](float v){return std::uint32_t(std::lround(clamp01(v)*255.f));};return(channel(r)<<24)|(channel(g)<<16)|(channel(this->b)<<8)|channel(a);}
Theme::Theme(ThemeSettings s):m_settings(s){rebuild();}
void Theme::setSettings(ThemeSettings s){s.tintIntensity=clamp01(s.tintIntensity);m_settings=s;rebuild();}
const ThemeSettings& Theme::settings()const{return m_settings;}
const ThemePalette& Theme::palette()const{return m_palette;}
void Theme::rebuild(){
 const bool dark=m_settings.appearance==Appearance::Dark,glass=m_settings.surfaceStyle==SurfaceStyle::LiquidGlass;
 const Color base=dark?Color{.075f,.075f,.09f,1.f}:Color{.94f,.94f,.96f,1.f};
 const Color raised=dark?Color{.12f,.12f,.145f,1.f}:Color{1.f,1.f,1.f,1.f};
 const float tint=clamp01(m_settings.tintIntensity);
 m_palette.accent=m_settings.accent;m_palette.accent.a=1.f;
 m_palette.accentSoft=mix(base,m_settings.accent,.22f+tint*.48f);
 m_palette.accentStrong=mix(m_settings.accent,dark?Color{1,1,1,1}:Color{.04f,.04f,.05f,1},dark?.16f:.12f);
 m_palette.background=base;m_palette.surface=mix(raised,m_settings.accent,tint*.16f);
 m_palette.surfaceRaised=mix(dark?Color{.16f,.16f,.19f,1}:raised,m_settings.accent,tint*.22f);
 m_palette.surfaceTinted=mix(base,m_settings.accent,.08f+tint*.42f);
 m_palette.border=mix(dark?Color{.27f,.27f,.31f,1}:Color{.78f,.78f,.82f,1},m_settings.accent,tint*.3f);
 m_palette.text=dark?Color{.96f,.96f,.98f,1}:Color{.1f,.1f,.12f,1};
 m_palette.textMuted=dark?Color{.66f,.66f,.7f,1}:Color{.4f,.4f,.44f,1};
 m_palette.onAccent=contrast(m_settings.accent);m_palette.highlight=mix(m_settings.accent,Color{1,1,1,1},.24f);
 m_palette.pressed=mix(m_settings.accent,base,.2f);m_palette.disabled=mix(base,m_palette.textMuted,.18f);
 // Glass currently means translucent surfaces/highlights; true backdrop blur needs a separate renderer pass.
 m_palette.usesGlass=glass;m_palette.surfaceOpacity=glass?.78f:1.f;
 m_palette.glassOverlay=glass?Color{1,1,1,dark?.12f:.38f}:Color{0,0,0,0};
 if(!glass){m_palette.surface=raised;m_palette.surfaceRaised=dark?Color{.16f,.16f,.19f,1}:raised;}
}
} // namespace sunrise::ui
