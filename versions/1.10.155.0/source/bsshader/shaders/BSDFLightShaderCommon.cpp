#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshadermanager.h"

namespace BSDFLightShaderCommonFeatures {

unsigned int ConvertFilterSettingToFeature(unsigned int auiSetting) {
    if (auiSetting == 0)
        return 0;
    return 1 << auiSetting + 18;
}

}  // namespace BSDFLightShaderCommonFeatures

namespace BSDFLightShaderVertexConstants {

unsigned int GetSize(unsigned int auiIndex) {
    return auiIndex != 0 ? 0 : 4;
}

}  // namespace BSDFLightShaderVertexConstants

namespace BSDFLightShaderMacros {

BSGraphics::ShaderMacro *Get(unsigned int auiTechniqueID, BSGraphics::ShaderMacro *apMacros) {
    unsigned int uicurrentMacro = 0;
    if (auiTechniqueID & 1)
        apMacros[uicurrentMacro++].Set("DIRECTIONAL", "");
    if (auiTechniqueID & 2) {
        apMacros[uicurrentMacro++].Set("DIRECTIONAL", "");
        apMacros[uicurrentMacro++].Set("SHADOW", "");
    }
    if (auiTechniqueID & 4)
        apMacros[uicurrentMacro++].Set("POINTOMNI", "");
    if (auiTechniqueID & 8) {
        apMacros[uicurrentMacro++].Set("POINTOMNI", "");
        apMacros[uicurrentMacro++].Set("SHADOW", "");
    }
    if (auiTechniqueID & 0x2000) {
        apMacros[uicurrentMacro++].Set("POINTOMNI", "");
        apMacros[uicurrentMacro++].Set("HALFOMNI", "");
    }
    if (auiTechniqueID & 0x10) {
        apMacros[uicurrentMacro++].Set("POINTOMNI", "");
        apMacros[uicurrentMacro++].Set("SHADOW", "");
        apMacros[uicurrentMacro++].Set("HALFOMNI", "");
    }
    if (auiTechniqueID & 0x20) {
        apMacros[uicurrentMacro++].Set("POINTSPOT", "");
        apMacros[uicurrentMacro++].Set("SHADOW", "");
    }
    if (auiTechniqueID & 0x140)
        apMacros[uicurrentMacro++].Set("OVERDRAW", "");
    if (auiTechniqueID & 0x800) {
        apMacros[uicurrentMacro++].Set("ATTENUATION_ONLY", "");
    } else if (auiTechniqueID & 0x200)
        apMacros[uicurrentMacro++].Set("SPECULAR", "");
    if (auiTechniqueID & 0x400)
        apMacros[uicurrentMacro++].Set("SPOT", "");
    if (auiTechniqueID & 0x1000)
        apMacros[uicurrentMacro++].Set("GOBOPROJECTION", "");
    if (auiTechniqueID & 0x4000)
        apMacros[uicurrentMacro++].Set("IGNOREROUGHNESS", "");
    if (auiTechniqueID & 0x8000)
        apMacros[uicurrentMacro++].Set("IGNORERIM", "");
    if (auiTechniqueID & 0x20000)
        apMacros[uicurrentMacro++].Set("AMBIENT", "");
    if (auiTechniqueID & 0x40000)
        apMacros[uicurrentMacro++].Set("SHADOW_ONLY", "");
    if (auiTechniqueID & 0x1000000)
        apMacros[uicurrentMacro++].Set("BLENDSPLIT", "");
    if (auiTechniqueID & 0x80000) {
        apMacros[uicurrentMacro++].Set("FILTER_PCF1", "");
    } else if (auiTechniqueID & 0x100000) {
        apMacros[uicurrentMacro++].Set("FILTER_PCF9", "");
    } else if (auiTechniqueID & 0x200000) {
        apMacros[uicurrentMacro++].Set("FILTER_POISSON", "");
    } else if (auiTechniqueID & 0x400000) {
        apMacros[uicurrentMacro++].Set("FILTER_PCSS", "");
    } else if (auiTechniqueID & 0x800000)
        apMacros[uicurrentMacro++].Set("FILTER_PCSSPOISSON", "");
    if (auiTechniqueID & 0x4000000)
        apMacros[uicurrentMacro++].Set("CHARACTER_LIGHT", "");
    if (BSShaderManager::QState().bDeferredRGBSpec)
        apMacros[uicurrentMacro++].Set("RGBSPEC", "");
    if (auiTechniqueID & 0x10000)
        apMacros[uicurrentMacro++].Set("DIRSPLITS", "1");
    else
        apMacros[uicurrentMacro++].Set("DIRSPLITS", auiTechniqueID & 0x8000000 ? "3" : "2");
    apMacros[uicurrentMacro].Set(0, 0);
    return apMacros;
}

unsigned int GetVertexShaderID(unsigned int auiID) {
    return 0;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    unsigned int uiValue = (auiID & 0x140) != 0 ? auiID & ~0x7FEDA80 : auiID;
    if ((uiValue & 0x4003A) == 0)
        return uiValue & ~0x3F80080;
    return uiValue;
}

unsigned int GetShaderVersion() {
    return 0;
}

}  // namespace BSDFLightShaderMacros
