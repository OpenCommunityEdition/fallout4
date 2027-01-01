#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bSimpleLightingMode("bSimpleLighting:Display", false);
SettingT<INISettingCollection> bCompileOnRender("bCompileOnRender:Display", true);

namespace BSLightingShaderMacros {

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID & 0x3F0F;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    if ((static_cast<unsigned char>(auiID) & 4) == 0)
        return (auiID & ~0x2) | 1;
    return auiID | 1;
}

unsigned int GetHullShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetDomainShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetBaseID(unsigned int auiID) {
    return auiID;
}

unsigned int GetShaderVersion() {
    return 59;
}

}  // namespace BSLightingShaderMacros
