#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bSimpleLightingMode("bSimpleLighting:Display", false);
SettingT<INISettingCollection> bCompileOnRender("bCompileOnRender:Display", true);

namespace BSLightingShaderVertexConstants {

unsigned int GetPerGeometryRegisterCount(unsigned int auiIndex) {
    switch (auiIndex) {
    case 0:
        return 4;
    case 1:
        return 3;
    case 9:
        return 3;
    case 3:
        return 1;
    case 4:
        return 1;
    case 6:
        return 1;
    case 2:
        return 0;
    case 5:
        return 0;
    case 7:
        return 0;
    case 8:
        return 0;
    case 10:
        return 0;
    case 11:
        return 0;
    case 12:
        return 0;
    default:
        return 0;
    }
}

}  // namespace BSLightingShaderVertexConstants

namespace BSLightingShaderPixelConstants {

unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique) {
    switch (auiIndex) {
    case 4:
        return 3;
    case 0:
        return 6;
    case 1:
        return 6;
    case 16:
        return 12;
    case 5:
        return 0;
    case 18:
        return 0;
    case 19:
        return 0;
    case 20:
        return 0;
    case 21:
        return 0;
    case 24:
        return 0;
    case 25:
        return 0;
    case 26:
        return 0;
    case 27:
        return 0;
    case 28:
        return 0;
    default:
        return 1;
    }
}

}  // namespace BSLightingShaderPixelConstants

namespace BSLightingShaderMacros {

BSGraphics::ShaderMacro *Get(unsigned int auiTechniqueID, BSGraphics::ShaderMacro *apMacros) {
    unsigned int uicurrentMacro = 0;
    if (auiTechniqueID & 1)
        apMacros[uicurrentMacro++].Set("VC", "");
    if (auiTechniqueID & 2)
        apMacros[uicurrentMacro++].Set("SKINNED", "");
    if (auiTechniqueID & 4)
        apMacros[uicurrentMacro++].Set("MODELSPACENORMALS", "");
    if (auiTechniqueID & 8)
        apMacros[uicurrentMacro++].Set("PROJECTED_UV", "");
    if (auiTechniqueID & 0x10)
        apMacros[uicurrentMacro++].Set("ANISO_LIGHTING", "");
    if (auiTechniqueID & 0x20)
        apMacros[uicurrentMacro++].Set("PIPBOY_SCREEN", "");
    if (auiTechniqueID & 0x80)
        apMacros[uicurrentMacro++].Set("MENU_SCREEN", "");
    if (auiTechniqueID & 0x40)
        apMacros[uicurrentMacro++].Set("GRADIENT_REMAP", "");
    switch (auiTechniqueID >> 8 & 0x3F) {
    case 1:
        apMacros[uicurrentMacro++].Set("ENVMAP", "");
        break;
    case 2:
        apMacros[uicurrentMacro++].Set("GLOWMAP", "");
        break;
    case 3:
        apMacros[uicurrentMacro++].Set("PARALLAX", "");
        break;
    case 4:
        apMacros[uicurrentMacro++].Set("FACE", "");
        break;
    case 5:
        apMacros[uicurrentMacro++].Set("SKIN_TINT", "");
        break;
    case 6:
        apMacros[uicurrentMacro++].Set("HAIR", "");
        break;
    case 7:
        apMacros[uicurrentMacro++].Set("PARALLAX_OCC", "");
        break;
    case 14:
        apMacros[uicurrentMacro++].Set("MULTI_INDEX", "");
        apMacros[uicurrentMacro++].Set("SPARKLE", "");
        break;
    case 9:
        apMacros[uicurrentMacro++].Set("LODLANDSCAPE", "");
        break;
    case 18:
        apMacros[uicurrentMacro++].Set("LODLANDSCAPE", "");
        apMacros[uicurrentMacro++].Set("LODLANDNOISE", "");
        break;
    case 13:
        apMacros[uicurrentMacro++].Set("LODOBJECTS", "");
        break;
    case 15:
        apMacros[uicurrentMacro++].Set("LODOBJECTSHD", "");
        break;
    case 11:
        apMacros[uicurrentMacro++].Set("MULTI_LAYER_PARALLAX", "");
        apMacros[uicurrentMacro++].Set("ENVMAP", "");
        break;
    case 12:
        apMacros[uicurrentMacro++].Set("TREE_ANIM", "");
        break;
    case 16:
        apMacros[uicurrentMacro++].Set("EYE", "");
        break;
    case 17:
        apMacros[uicurrentMacro++].Set("CLOUD", "");
        apMacros[uicurrentMacro++].Set("INSTANCED", "");
        break;
    }
    apMacros[uicurrentMacro].Name = "DIRSPLITS";
    apMacros[uicurrentMacro++].Definition = "2";
    apMacros[uicurrentMacro++].Set(0, 0);
    return apMacros;
}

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

char *GetBaseIDName(unsigned int auiBaseID, char *apBuffer, unsigned int auiBufferSize) {
    *apBuffer = '\0';
    if (auiBaseID == 0xFFFFFFFF) {
        BSstrcat(apBuffer, auiBufferSize, "Required ");
        return apBuffer;
    }
    switch (auiBaseID >> 8 & 0x3F) {
    case 0:
        BSstrcat(apBuffer, auiBufferSize, "None ");
        break;
    case 1:
        BSstrcat(apBuffer, auiBufferSize, "EnvMap ");
        break;
    case 2:
        BSstrcat(apBuffer, auiBufferSize, "Glowmap ");
        break;
    case 3:
        BSstrcat(apBuffer, auiBufferSize, "Parallax ");
        break;
    case 4:
        BSstrcat(apBuffer, auiBufferSize, "Face ");
        break;
    case 5:
        BSstrcat(apBuffer, auiBufferSize, "SkinTint");
        break;
    case 6:
        BSstrcat(apBuffer, auiBufferSize, "HairTint ");
        break;
    case 7:
        BSstrcat(apBuffer, auiBufferSize, "ParallaxOcc ");
        break;
    case 9:
        BSstrcat(apBuffer, auiBufferSize, "LODLand ");
        break;
    case 18:
        BSstrcat(apBuffer, auiBufferSize, "LODLandNoise ");
        break;
    case 15:
        BSstrcat(apBuffer, auiBufferSize, "LODObjectsHD ");
        break;
    case 11:
        BSstrcat(apBuffer, auiBufferSize, "MultiLayerParallax ");
        break;
    case 14:
        BSstrcat(apBuffer, auiBufferSize, "MultiIndexTriShapeSnow ");
        break;
    case 12:
        BSstrcat(apBuffer, auiBufferSize, "TreeAnim ");
        break;
    case 16:
        BSstrcat(apBuffer, auiBufferSize, "Eye ");
        break;
    case 17:
        BSstrcat(apBuffer, auiBufferSize, "Cloud");
        break;
    case 20:
        BSstrcat(apBuffer, auiBufferSize, "Dismember");
        break;
    default:
        BSstrcat(apBuffer, auiBufferSize, "UNKNOWN ");
        break;
    }
    BSstrcat(apBuffer, auiBufferSize, " - ");
    if (auiBaseID & 4)
        BSstrcat(apBuffer, auiBufferSize, "Msn ");
    if (auiBaseID & 8)
        BSstrcat(apBuffer, auiBufferSize, "Projuv ");
    if (auiBaseID & 0x10)
        BSstrcat(apBuffer, auiBufferSize, "Aniso ");
    if (auiBaseID & 0x40)
        BSstrcat(apBuffer, auiBufferSize, "GradientRemap ");
    return apBuffer;
}

unsigned int GetShaderVersion() {
    return 59;
}

}  // namespace BSLightingShaderMacros
