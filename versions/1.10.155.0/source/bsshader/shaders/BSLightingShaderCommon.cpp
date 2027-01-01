#include "f4_common.h"
#include <string.h>

// @f4 0x1428bd450
// BSLightingShaderVertexConstants::GetString   bslightingshadercommon.cpp:35
namespace f4m_1428bd460 {
extern "C" const char DAT_14309be70[];

extern "C" const char* BSLightingShaderVertexConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0: return "WorldViewProj";
    case 1: return "World";
    case 2: return "Bones";
    case 3: return "EyePosition";
    case 4: return "LandBlendParams";
    case 5: return "TexcoordOffset";
    case 6: return "TreeParams";
    case 7: return "IndexScale";
    case 8: return "HighDetailRange";
    case 9: return "TextureProj";
    case 10: return "LeftEyeCenter";
    case 11: return "RightEyeCenter";
    case 12: return "WorldMapOverlayParameters";
    default: return DAT_14309be70;
    }
}
}   // namespace f4m_1428bd460

// @f4 0x1428bd520
// BSLightingShaderVertexConstants::GetPerGeometryRegisterCount   bslightingshadercommon.cpp:60
namespace f4m_1428bd530 {
// Maps a kind to a value (0 -> 4; 1,9 -> 3; 3,4,6 -> 1; anything else -> 0). Real names unknown.

int32_t BSLightingShaderVertexConstants_GetPerGeometryRegisterCount(uint32_t kind)
{
    switch (kind) {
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
}   // namespace f4m_1428bd530

// @f4 0x1428bd590
// BSLightingShaderPixelConstants::GetString   bslightingshadercommon.cpp:86
namespace f4m_1428bd5a0 {
extern const char DAT_14309beb8[];  // "PointLightPosition"
extern const char DAT_14309bed0[];  // "PointLightColor"
extern const char DAT_143095968[];  // "DirLightDirection"
extern const char DAT_143095980[];  // "DirLightColor"
extern const char DAT_14309bee0[];  // "DirectionalAmbient"
extern const char DAT_14309bef8[];  // "AmbientSpecularTintAndFresnelPower"
extern const char DAT_14309bf20[];  // "MaterialData"
extern const char DAT_14309bf30[];  // "SpecularParam"
extern const char DAT_14309bf40[];  // "ShadowSampleParam"
extern const char DAT_14309bf58[];  // "ShadowLightCounts"
extern const char DAT_14309bf70[];  // "DirShadowMapProj"
extern const char DAT_14309bf88[];  // "SplitDistances"
extern const char DAT_143095990[];  // "AmbientColor"
extern const char DAT_14309bf98[];  // "EmitColor"
extern const char DAT_14309bfa8[];  // "SpecularColor"
extern const char DAT_14309bfb8[];  // "EnvmapData"
extern const char DAT_14309bfc8[];  // "ParallaxOccData"
extern const char DAT_14309bfd8[];  // "LODTexParams"
extern const char DAT_14309bfe8[];  // "MultiLayerParallaxData"
extern const char DAT_14309c000[];  // "LightingEffectParams"
extern const char DAT_14309c018[];  // "MenuScreenParams"
extern const char DAT_143095a90[];  // "AlphaTestRef"
extern const char DAT_143095aa0[];  // "VPOSOffset"
extern const char DAT_14309c030[];  // "ProjectedUVParams"
extern const char DAT_14309c048[];  // "ProjectedUVParams2"
extern const char DAT_14309c060[];  // "TintColor"
extern const char DAT_14309c070[];  // "WorldWetnessLevel"
extern const char DAT_14309c088[];  // "WorldRainLevel"
extern const char DAT_14309c098[];  // "SplitDistance"
extern const char DAT_14309c0b0[];  // "Add-your-constant-to-BSLightingShaderPixelConstants::GetString"

namespace BSLightingShaderPixelConstants {

const char* GetString(unsigned int auiIndex)  // src: PC_PDB_2019 0x1428bd5a0
{
    switch (auiIndex)
    {
    case 0:  return DAT_14309beb8;   // PointLightPosition
    case 1:  return DAT_14309bed0;   // PointLightColor
    case 2:  return DAT_143095968;   // DirLightDirection
    case 3:  return DAT_143095980;   // DirLightColor
    case 4:  return DAT_14309bee0;   // DirectionalAmbient
    case 5:  return DAT_14309bef8;   // AmbientSpecularTintAndFresnelPower
    case 6:  return DAT_14309bf20;   // MaterialData
    case 14: return DAT_14309bf30;   // SpecularParam
    case 15: return DAT_14309bf40;   // ShadowSampleParam
    case 13: return DAT_14309bf58;   // ShadowLightCounts
    case 16: return DAT_14309bf70;   // DirShadowMapProj
    case 17: return DAT_14309bf88;   // SplitDistances
    case 18: return DAT_143095990;   // AmbientColor
    case 7:  return DAT_14309bf98;   // EmitColor
    case 25: return DAT_14309bfa8;   // SpecularColor
    case 19: return DAT_14309bfb8;   // EnvmapData
    case 20: return DAT_14309bfc8;   // ParallaxOccData
    case 24: return DAT_14309bfd8;   // LODTexParams
    case 26: return DAT_14309bfe8;   // MultiLayerParallaxData
    case 27: return DAT_14309c000;   // LightingEffectParams
    case 28: return DAT_14309c018;   // MenuScreenParams
    case 8:  return DAT_143095a90;   // AlphaTestRef
    case 9:  return DAT_143095aa0;   // VPOSOffset
    case 10: return DAT_14309c030;   // ProjectedUVParams
    case 11: return DAT_14309c048;   // ProjectedUVParams2
    case 21: return DAT_14309c060;   // TintColor
    case 22: return DAT_14309c070;   // WorldWetnessLevel
    case 23: return DAT_14309c088;   // WorldRainLevel
    case 12: return DAT_14309c098;   // SplitDistance
    default: return DAT_14309c0b0;   // Add-your-constant...
    }
}

}  // namespace BSLightingShaderPixelConstants
}   // namespace f4m_1428bd5a0

// @f4 0x1428bd720
// BSLightingShaderPixelConstants::GetSize   bslightingshadercommon.cpp:132
namespace f4m_1428bd730 {
namespace BSLightingShaderPixelConstants {
    unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique);
}

// src: PC_PDB_2019 0x1428bd730
unsigned int BSLightingShaderPixelConstants::GetSize(unsigned int auiIndex, unsigned int auiTechnique)
{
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
}   // namespace f4m_1428bd730

// @f4 0x1428bd7e0
// BSLightingShaderMacros::Get   bslightingshadercommon.cpp:169
namespace f4m_1428bd7f0 {
struct ShaderMacro {
    const char* name;
    const char* definition;
};

ShaderMacro* BSLightingShaderMacros_Get(unsigned flags, ShaderMacro* macros)
{
    unsigned count = 0;
    if (flags & 0x1) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VC";
        macro.definition = "";
    }
    if (flags & 0x2) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKINNED";
        macro.definition = "";
    }
    if (flags & 0x4) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MODELSPACENORMALS";
        macro.definition = "";
    }
    if (flags & 0x8) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PROJECTED_UV";
        macro.definition = "";
    }
    if (flags & 0x10) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ANISO_LIGHTING";
        macro.definition = "";
    }
    if (flags & 0x20) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PIPBOY_SCREEN";
        macro.definition = "";
    }
    if (flags & 0x80) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MENU_SCREEN";
        macro.definition = "";
    }
    if (flags & 0x40) {
        ShaderMacro& macro = macros[count++];
        macro.name = "GRADIENT_REMAP";
        macro.definition = "";
    }
    switch ((flags >> 8) & 0x3f) {
    case 1: {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVMAP";
        macro.definition = "";
        break;
    }
    case 2: {
        ShaderMacro& macro = macros[count++];
        macro.name = "GLOWMAP";
        macro.definition = "";
        break;
    }
    case 3: {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARALLAX";
        macro.definition = "";
        break;
    }
    case 4: {
        ShaderMacro& macro = macros[count++];
        macro.name = "FACE";
        macro.definition = "";
        break;
    }
    case 5: {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKIN_TINT";
        macro.definition = "";
        break;
    }
    case 6: {
        ShaderMacro& macro = macros[count++];
        macro.name = "HAIR";
        macro.definition = "";
        break;
    }
    case 7: {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARALLAX_OCC";
        macro.definition = "";
        break;
    }
    case 14: {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTI_INDEX";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "SPARKLE";
        extraMacro.definition = "";
        break;
    }
    case 9: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODLANDSCAPE";
        macro.definition = "";
        break;
    }
    case 18: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODLANDSCAPE";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "LODLANDNOISE";
        extraMacro.definition = "";
        break;
    }
    case 13: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODOBJECTS";
        macro.definition = "";
        break;
    }
    case 15: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODOBJECTSHD";
        macro.definition = "";
        break;
    }
    case 11: {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTI_LAYER_PARALLAX";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "ENVMAP";
        extraMacro.definition = "";
        break;
    }
    case 12: {
        ShaderMacro& macro = macros[count++];
        macro.name = "TREE_ANIM";
        macro.definition = "";
        break;
    }
    case 16: {
        ShaderMacro& macro = macros[count++];
        macro.name = "EYE";
        macro.definition = "";
        break;
    }
    case 17: {
        ShaderMacro& macro = macros[count++];
        macro.name = "CLOUD";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "INSTANCED";
        extraMacro.definition = "";
        break;
    }
    }
    macros[count].name = "DIRSPLITS";
    macros[count++].definition = "2";
    ShaderMacro& end = macros[count++];
    end.name = 0;
    end.definition = 0;
    return macros;
}
}   // namespace f4m_1428bd7f0

// @f4 0x1428bda80
// BSLightingShaderMacros::GetVertexShaderID   bslightingshadercommon.cpp:263
namespace f4m_1428bda90 {
uint32_t BSLightingShaderMacros_GetVertexShaderID(uint32_t value)
{
    return value & 0x3f0f;
}
}   // namespace f4m_1428bda90

// @f4 0x1428bda90
// BSLightingShaderMacros::GetHullShaderID   bslightingshadercommon.cpp:293
namespace f4m_1428bdaa0 {
uint32_t BSLightingShaderMacros_GetHullShaderID(uint32_t value)
{
    return value;
}
}   // namespace f4m_1428bdaa0

// @f4 0x1428bdaa0
// BSLightingShaderMacros::GetDomainShaderID   bslightingshadercommon.cpp:298
namespace f4m_1428bdab0 {
int BSLightingShaderMacros_GetDomainShaderID(int value)
{
    return value;
}
}   // namespace f4m_1428bdab0

// @f4 0x1428bdab0
// BSLightingShaderMacros::GetPixelShaderID   bslightingshadercommon.cpp:281
namespace f4m_1428bdac0 {
// Reasoned: sets flag 1, and clears flag 2 unless flag 4 is set.
uint32_t BSLightingShaderMacros_GetPixelShaderID(uint32_t flags)
{
    if (!(flags & 4))
        flags &= ~2u;
    flags |= 1;
    return flags;
}
}   // namespace f4m_1428bdac0

// @f4 0x1428bdad0
// BSLightingShaderMacros::GetBaseID   bslightingshadercommon.cpp:304
namespace f4m_1428bdae0 {
uint32_t BSLightingShaderMacros_GetBaseID(uint32_t value)
{
    return value;
}
}   // namespace f4m_1428bdae0

// @f4 0x1428bdae0
// BSLightingShaderMacros::GetBaseIDName   bslightingshadercommon.cpp:314
namespace f4m_1428bdaf0 {
char* BSLightingShaderMacros_GetBaseIDName(unsigned flags, char* name, unsigned capacity)
{
    name[0] = '\0';
    if (flags == 0xffffffffu) {
        strcat_s(name, capacity, "Required ");
        return name;
    }

    switch ((flags >> 8) & 0x3f) {
    case 0:
        strcat_s(name, capacity, "None ");
        break;
    case 1:
        strcat_s(name, capacity, "EnvMap ");
        break;
    case 2:
        strcat_s(name, capacity, "Glowmap ");
        break;
    case 3:
        strcat_s(name, capacity, "Parallax ");
        break;
    case 4:
        strcat_s(name, capacity, "Face ");
        break;
    case 5:
        strcat_s(name, capacity, "SkinTint");
        break;
    case 6:
        strcat_s(name, capacity, "HairTint ");
        break;
    case 7:
        strcat_s(name, capacity, "ParallaxOcc ");
        break;
    case 9:
        strcat_s(name, capacity, "LODLand ");
        break;
    case 18:
        strcat_s(name, capacity, "LODLandNoise ");
        break;
    case 15:
        strcat_s(name, capacity, "LODObjectsHD ");
        break;
    case 11:
        strcat_s(name, capacity, "MultiLayerParallax ");
        break;
    case 14:
        strcat_s(name, capacity, "MultiIndexTriShapeSnow ");
        break;
    case 12:
        strcat_s(name, capacity, "TreeAnim ");
        break;
    case 16:
        strcat_s(name, capacity, "Eye ");
        break;
    case 17:
        strcat_s(name, capacity, "Cloud");
        break;
    case 20:
        strcat_s(name, capacity, "Dismember");
        break;
    default:
        strcat_s(name, capacity, "UNKNOWN ");
        break;
    }
    strcat_s(name, capacity, " - ");
    if (flags & 0x4)
        strcat_s(name, capacity, "Msn ");
    if (flags & 0x8)
        strcat_s(name, capacity, "Projuv ");
    if (flags & 0x10)
        strcat_s(name, capacity, "Aniso ");
    if (flags & 0x40)
        strcat_s(name, capacity, "GradientRemap ");
    return name;
}
}   // namespace f4m_1428bdaf0
