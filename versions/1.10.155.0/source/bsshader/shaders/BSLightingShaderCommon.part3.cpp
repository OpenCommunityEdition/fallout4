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
