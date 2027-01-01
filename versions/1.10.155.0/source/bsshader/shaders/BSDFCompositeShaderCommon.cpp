#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1428de760
// BSDFCompositeShaderPixelConstants::GetSize   bsdfcompositeshadercommon.cpp:91
namespace f4m_1428de770 {
// src: PC_PDB_2019 0x1428de770 (BSDFCompositeShaderPixelConstants::GetSize)
//
// A namespace-scope function (the mangled name is
// ?GetSize@BSDFCompositeShaderPixelConstants@@YAIII@Z — namespace, not class).
// The cases are written as separate `return 1;` statements: that is what keeps
// cl's dense-switch jump table (13 identical entries into one block), while a
// grouped `case 0: … case 12:` falls to a `cmp/setbe` range test.
namespace BSDFCompositeShaderPixelConstants {

unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique)
{
    switch (auiIndex)
    {
    case 0: return 1;
    case 1: return 1;
    case 2: return 1;
    case 3: return 1;
    case 4: return 1;
    case 5: return 1;
    case 6: return 1;
    case 7: return 1;
    case 8: return 1;
    case 9: return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    default: return 0;
    }
}

}
}   // namespace f4m_1428de770

// @f4 0x1428de7c0
// BSDFCompositeShaderSamplers::GetString   bsdfcompositeshadercommon.cpp:122
namespace f4m_1428de7d0 {
extern uint8_t DAT_143094008[];
extern uint8_t DAT_1430941b8[];
extern uint8_t DAT_143095af0[];
extern uint8_t DAT_14309e810[];
extern uint8_t DAT_14309e830[];
extern uint8_t DAT_14309e8a8[];
extern uint8_t DAT_14309f708[];
extern uint8_t DAT_14309f718[];
extern uint8_t DAT_14309f728[];
extern uint8_t DAT_14309f738[];
extern uint8_t DAT_14309f748[];
extern uint8_t DAT_14309f758[];
extern uint8_t DAT_14309f768[];
extern uint8_t DAT_14309f780[];
extern uint8_t DAT_14309f798[];
extern uint8_t DAT_14309f7a8[];

uint8_t * BSDFCompositeShaderSamplers_GetString(uint32_t argument1)

{
  switch(argument1) {
  case 0:
    return DAT_14309e810;
  case 1:
    return DAT_1430941b8;
  case 2:
    return DAT_14309f708;
  case 3:
    return DAT_14309e830;
  case 4:
    return DAT_14309f718;
  case 5:
    return DAT_14309f728;
  case 6:
    return DAT_14309f738;
  case 7:
    return DAT_143094008;
  case 8:
    return DAT_14309f748;
  case 9:
    return DAT_143095af0;
  case 10:
    return DAT_14309f758;
  case 0xb:
    return DAT_14309f768;
  case 0xc:
    return DAT_14309f780;
  case 0xd:
    return DAT_14309f798;
  case 0xe:
    return DAT_14309f7a8;
  default:
    return DAT_14309e8a8;
  }
}
}   // namespace f4m_1428de7d0

// @f4 0x1428de8b0
// BSDFCompositeShaderMacros::Get   bsdfcompositeshadercommon.cpp:153
namespace f4m_1428de8c0 {
// One preprocessor define handed to the shader compiler: a name and its value, the list ending with an
// all-null entry.
struct ShaderDefine_1428de8c0
{
    const char* name;        // 0x00
    const char* definition;  // 0x08
};

extern bool DAT_146721bc6;   // emissive output goes to its own render target
extern bool DAT_146721bc7;   // specular output goes to its own render target

// Fills the define list for a deferred lighting shader technique from its flag bits and the output settings, and returns the list.
ShaderDefine_1428de8c0* BSDFCompositeShaderMacros_Get(uint32_t technique, ShaderDefine_1428de8c0* defines)
{
    uint32_t count = 0;

    if (technique & 0x1)
    {
        count = 1;
        defines[0].name = "TEXTURE";
        defines[0].definition = "";
    }
    if (technique & 0x8)
    {
        defines[count].name = "BASE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x10)
    {
        defines[count].name = "GEOMETRY";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x20)
    {
        defines[count].name = "ENVMAP";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x40)
    {
        defines[count].name = "FOG";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x800)
    {
        defines[count].name = "SSLR";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x80)
    {
        defines[count].name = "SSSSS_FIRST_PASS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x100)
    {
        defines[count].name = "SSSSS_SECOND_PASS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x10000)
    {
        defines[count].name = "TILED_LIGHTS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x1000)
    {
        defines[count].name = "DECAL";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x2000)
    {
        defines[count].name = "DECALPROJ_NORMAL";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x4000)
    {
        defines[count].name = "DEBUG_SIMPLELIGHTING";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x20000)
    {
        defines[count].name = "WETNESS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x40000)
    {
        defines[count].name = "PARALLAX_OCCLUSION_MAPPING";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x80000)
    {
        defines[count].name = "PARALLAX_OCCLUSION_MAPPING_SHADOWS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x100000)
    {
        defines[count].name = "WRITE_ALPHA_MASK";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x8000)
    {
        defines[count].name = "UNDERWATER";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x200)
    {
        defines[count].name = "APPLY_AO";
        defines[count].definition = "";
        ++count;
    }
    if (DAT_146721bc6)
    {
        defines[count].name = "RGBEMIT";
        defines[count].definition = "";
        ++count;
    }
    if (DAT_146721bc7)
    {
        defines[count].name = "RGBSPEC";
        defines[count].definition = "";
        ++count;
    }
    defines[count].name = NULL;
    defines[count].definition = NULL;
    return defines;
}
}   // namespace f4m_1428de8c0

// @f4 0x1428deb40
// BSDFCompositeShaderMacros::GetVertexShaderID   bsdfcompositeshadercommon.cpp:220
namespace f4m_1428deb50 {
uint32_t BSDFCompositeShaderMacros_GetVertexShaderID(uint32_t value)
{
    return value & 0xffe07011;
}
}   // namespace f4m_1428deb50

// @f4 0x1428deb50
// BSDFCompositeShaderMacros::GetPixelShaderID   bsdfcompositeshadercommon.cpp:247
namespace f4m_1428deb60 {
bool DrawWorld_QTiledLighting(uint32_t flags);

uint32_t BSDFCompositeShaderMacros_GetPixelShaderID(uint32_t flags)
{
    uint32_t result = flags & 0xfffffbe9;
    if (DrawWorld_QTiledLighting(flags))
        result |= 0x10000;
    else
        result &= ~0x10000;
    return result;
}
}   // namespace f4m_1428deb60
