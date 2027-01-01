#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bSimpleLightingMode("bSimpleLighting:Display", false);
SettingT<INISettingCollection> bCompileOnRender("bCompileOnRender:Display", true);

namespace BSLightingShaderMacros {

unsigned int GetShaderVersion() {
    return 59;
}

}  // namespace BSLightingShaderMacros
