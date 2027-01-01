#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428df110
// BSEffectShaderVertexConstants::GetString   bseffectshadercommon.cpp:29
namespace f4m_1428df120 {
extern uint8_t DAT_142d2b7e0[];
extern uint8_t DAT_1430959f0[];
extern uint8_t DAT_14309bdb4[];
extern uint8_t DAT_14309bdc0[];
extern uint8_t DAT_14309bde0[];
extern uint8_t DAT_14309f0d8[];
extern uint8_t DAT_14309f0f0[];
extern uint8_t DAT_14309f118[];
extern uint8_t DAT_14309fc08[];
extern uint8_t DAT_14309fc18[];
extern uint8_t DAT_14309fc30[];
extern uint8_t DAT_14309fc48[];
extern uint8_t DAT_14309fc58[];
extern uint8_t DAT_14309fc68[];
extern uint8_t DAT_14309fc70[];
extern uint8_t DAT_14309fc80[];
extern uint8_t DAT_14309fca8[];
extern uint8_t DAT_14309fcc8[];
extern uint8_t DAT_14309fcd8[];
extern uint8_t DAT_14309fce8[];
extern uint8_t DAT_14309fcf8[];
extern uint8_t DAT_14309fd08[];
extern uint8_t DAT_14309fd20[];

uint8_t * BSEffectShaderVertexConstants_GetString(uint32_t argument1)

{
  switch(argument1) {
  case 0:
    return DAT_1430959f0;
  case 1:
    return DAT_142d2b7e0;
  case 2:
    return DAT_14309bdb4;
  case 3:
    return DAT_14309f118;
  case 4:
    return DAT_14309bdc0;
  case 5:
    return DAT_14309fc08;
  case 6:
    return DAT_14309fc18;
  case 7:
    return DAT_14309bde0;
  case 8:
    return DAT_14309fc30;
  case 9:
    return DAT_14309fc48;
  case 10:
    return DAT_14309fc58;
  case 0xb:
    return DAT_14309fc68;
  case 0xc:
    return DAT_14309fc70;
  case 0xd:
    return DAT_14309fc80;
  case 0xe:
    return DAT_14309fca8;
  case 0xf:
    return DAT_14309fcc8;
  case 0x10:
    return DAT_14309fcd8;
  case 0x11:
    return DAT_14309fce8;
  case 0x12:
    return DAT_14309fcf8;
  case 0x13:
    return DAT_14309f0d8;
  case 0x14:
    return DAT_14309f0f0;
  case 0x15:
    return DAT_14309fd08;
  default:
    return DAT_14309fd20;
  }
}
}   // namespace f4m_1428df120

// @f4 0x1428df250
// BSEffectShaderVertexConstants::GetPerGeometryRegisterCount   bseffectshadercommon.cpp:71
namespace f4m_1428df260 {
int BSEffectShaderVertexConstants_GetPerGeometryRegisterCount(uint32_t type) {
    switch (type) {
    case 0: return 4;
    case 21: return 4;
    case 4: return 1;
    case 10: return 1;
    case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: return 1;
    case 1: return 3;
    case 11: return 3;
    default: return 0;
    }
}
}   // namespace f4m_1428df260

// @f4 0x1428df2e0
// BSEffectShaderPixelConstants::GetString   bseffectshadercommon.cpp:112
namespace f4m_1428df2f0 {
// src: PC_PDB_2019 0x1428df2f0
namespace BSEffectShaderPixelConstants
{
const char* GetString(unsigned int auiIndex)
{
    switch (auiIndex)
    {
    case 18:
        return "BaseColor";
    case 19:
        return "BaseColorScale";
    case 0:
        return "PropertyColor";
    case 1:
        return "AlphaTestRef";
    case 2:
        return "MembraneRimColor";
    case 3:
        return "MembraneVars";
    case 4:
        return "PLightPositionX";
    case 5:
        return "PLightPositionY";
    case 6:
        return "PLightPositionZ";
    case 7:
        return "PSpotDirX";
    case 8:
        return "PSpotDirY";
    case 9:
        return "PSpotDirZ";
    case 10:
        return "PSpotPower";
    case 11:
        return "PSpotAngle";
    case 12:
        return "PLightingRadiusInverseSquared";
    case 13:
        return "PLightColorR";
    case 14:
        return "PLightColorG";
    case 15:
        return "PLightColorB";
    case 16:
        return "DLightColor";
    case 17:
        return "CameraData";
    case 20:
        return "LightingInfluence";
    case 21:
        return "EnvmapScale";
    case 22:
        return "PipboyParams";
    case 23:
        return "UIMaskRectParams";
    case 24:
        return "UIMaskRects";
    case 25:
        return "UIMaskRectColors";
    case 26:
        return "OcclusionMapSize";
    default:
        return "Add-your-constant-to-BSXShaderPixelConstants::GetString()";
    }
}
}
}   // namespace f4m_1428df2f0

// @f4 0x1428df460
// BSEffectShaderPixelConstants::GetSize   bseffectshadercommon.cpp:153
namespace f4m_1428df470 {
uint32_t BSEffectShaderPixelConstants_GetSize(uint32_t index)
{
    switch (index)
    {
    case 0:  return 1;
    case 1:  return 1;
    case 2:  return 1;
    case 3:  return 1;
    case 4:  return 1;
    case 5:  return 1;
    case 6:  return 1;
    case 7:  return 1;
    case 8:  return 1;
    case 9:  return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    case 13: return 1;
    case 14: return 1;
    case 15: return 1;
    case 16: return 1;
    case 22: return 1;
    case 23: return 1;
    case 24: return 0x10;
    case 25: return 0x10;
    case 26: return 0;
    default: return 0;
    }
}
}   // namespace f4m_1428df470

// @f4 0x1428df500
// BSEffectShaderSamplers::GetString   bseffectshadercommon.cpp:194
namespace f4m_1428df510 {
extern const char DAT_14309ffd8[];

const char* BSEffectShaderSamplers_GetString(uint32_t index)
{
    switch (index)
    {
    case 0: return "BaseSampler";
    case 1: return "NormalSampler";
    case 2: return "NoiseSampler";
    case 3: return "DepthSampler";
    case 4: return "GrayscaleSampler";
    case 5: return "EnvmapSampler";
    case 6: return "PipboyScreenSampler";
    case 7: return "EnvmapMaskSampler";
    case 8: return "OcclusionSampler";
    default: return DAT_14309ffd8;
    }
}
}   // namespace f4m_1428df510

// @f4 0x1428df5a0
// BSEffectShaderMacros::Get   bseffectshadercommon.cpp:228
namespace f4m_1428df5b0 {
struct ShaderMacro {
    const char* name;
    const char* definition;
};

ShaderMacro* BSEffectShaderMacros_Get(unsigned flags, ShaderMacro* macros)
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
        macro.name = "TEXTURE";
        macro.definition = "";
    }
    if (flags & 0x8) {
        ShaderMacro& macro = macros[count++];
        macro.name = "INDEXED_TEXTURE";
        macro.definition = "";
    }
    if (flags & 0x10) {
        ShaderMacro& macro = macros[count++];
        macro.name = "FALLOFF";
        macro.definition = "";
    }
    if (flags & 0x200000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "RGB_FALLOFF";
        macro.definition = "";
    }
    if (flags & 0x20) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ADDBLEND";
        macro.definition = "";
    }
    if (flags & 0x40) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTBLEND";
        macro.definition = "";
    }
    if (flags & 0x80) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARTICLES";
        macro.definition = "";
    }
    if (flags & 0x100) {
        ShaderMacro& macro = macros[count++];
        macro.name = "STRIP_PARTICLES";
        macro.definition = "";
    }
    if (flags & 0x200) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MEMBRANE";
        macro.definition = "";
    }
    if (flags & 0x400) {
        ShaderMacro& macro = macros[count++];
        macro.name = "LIGHTING";
        macro.definition = "";
    }
    if (flags & 0x800) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PROJECTED_UV";
        macro.definition = "";
    }
    if (flags & 0x1000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SOFT";
        macro.definition = "";
    }
    if (flags & 0x2000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "GRAYSCALE_TO_COLOR";
        macro.definition = "";
    }
    if (flags & 0x4000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "GRAYSCALE_TO_ALPHA";
        macro.definition = "";
    }
    if (flags & 0x8000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "IGNORE_TEX_ALPHA";
        macro.definition = "";
    }
    if (flags & 0x10000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTBLEND_DECAL";
        macro.definition = "";
    }
    if (flags & 0x20000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ALPHA_TEST";
        macro.definition = "";
    }
    if (flags & 0x40000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKY_OBJECT";
        macro.definition = "";
    }
    if (flags & 0x80000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVMAP";
        macro.definition = "";
    }
    if (flags & 0x100000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PIPBOY_SCREEN";
        macro.definition = "";
    }
    if (flags & 0x400000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARTICLE_DISTORTION";
        macro.definition = "";
    }
    if (flags & 0x800000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "NORMALS";
        macro.definition = "";
    }
    if (flags & 0x1000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVCUBE_RAIN";
        macro.definition = "";
    }
    if (flags & 0x2000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVCUBE_SNOW";
        macro.definition = "";
    }
    if (flags & 0x4000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "EYE";
        macro.definition = "";
    }
    if (flags & 0x8000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "UI_MASK_RECTS";
        macro.definition = "";
    }
    if (flags & 0x10000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "DECAL";
        macro.definition = "";
    }
    if (flags & 0x20000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MERGE_INSTANCED";
        macro.definition = "";
    }
    if (flags & 0x40000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PREMULTIPLY_ALPHA";
        macro.definition = "";
    }
    macros[count].name = 0;
    macros[count].definition = 0;
    return macros;
}
}   // namespace f4m_1428df5b0

// @f4 0x1428df980
// BSEffectShaderMacros::GetVertexShaderID   bseffectshadercommon.cpp:306
namespace f4m_1428df990 {
uint32_t BSEffectShaderMacros_GetVertexShaderID(uint32_t value)
{
    return value & 0xb7ff1fff;
}
}   // namespace f4m_1428df990

// @f4 0x1428df990
// BSEffectShaderMacros::GetPixelShaderID   bseffectshadercommon.cpp:320
namespace f4m_1428df9a0 {
uint32_t BSEffectShaderMacros_GetPixelShaderID(uint32_t flags)
{
    if ((flags & 0x200) == 0)
        flags &= 0xfffffffd;
    return flags & 0xdffbffff;
}
}   // namespace f4m_1428df9a0

// @f4 0x1428df9b0
// BSEffectShaderMacros::GetShaderVersion   bseffectshadercommon.cpp:351
namespace f4m_1428df9c0 {
int BSEffectShaderMacros_GetShaderVersion(void* self) { return 27; }
}   // namespace f4m_1428df9c0
