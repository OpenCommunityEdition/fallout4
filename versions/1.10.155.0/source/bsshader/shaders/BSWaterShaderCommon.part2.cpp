#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1428dfba0
// BSWaterShaderVertexConstants::GetString   bswatershadercommon.cpp:22
namespace f4m_1428dfbb0 {
// Returns the name of a water shader vertex constant by index.  src: a string in the executable (the default case
// names the function)

namespace BSWaterShaderVertexConstants
{
	const char* GetString(uint32_t a_index)
	{
		switch (a_index) {
		case 0:
			return "WorldViewProj";
		case 1:
			return "World";
		case 2:
			return "QPosAdjust";
		case 3:
			return "ObjectUV";
		case 4:
			return "NormalsScroll0";
		case 5:
			return "NormalsScroll1";
		case 6:
			return "NormalsScale";
		case 7:
			return "ClipVolume";
		default:
			return "Add-your-constant-to-BSWaterShaderVertexConstants::GetString()";
		}
	}
}
}   // namespace f4m_1428dfbb0

// @f4 0x1428dfc30
// BSWaterShaderVertexConstants::GetPerGeometryRegisterCount   bswatershadercommon.cpp:42
namespace f4m_1428dfc40 {
int BSWaterShaderVertexConstants_GetPerGeometryRegisterCount(unsigned int code)
{
    switch (code)
    {
    case 0:
        return 4;
    case 1:
        return 3;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    default:
        return 0;
    }
}
}   // namespace f4m_1428dfc40

// @f4 0x1428dfc90
// BSWaterShaderPixelConstants::GetString   bswatershadercommon.cpp:62
namespace f4m_1428dfca0 {
extern uint8_t DAT_143094048[];
extern uint8_t DAT_143094058[];
extern uint8_t DAT_143095aa0[];
extern uint8_t DAT_14309be20[];
extern uint8_t DAT_14309e708[];
extern uint8_t DAT_14309f678[];
extern uint8_t DAT_14309fc58[];
extern uint8_t DAT_1430a0348[];
extern uint8_t DAT_1430a0358[];
extern uint8_t DAT_1430a0368[];
extern uint8_t DAT_1430a0380[];
extern uint8_t DAT_1430a0390[];
extern uint8_t DAT_1430a03a0[];
extern uint8_t DAT_1430a03b0[];
extern uint8_t DAT_1430a03c0[];
extern uint8_t DAT_1430a03d0[];
extern uint8_t DAT_1430a03e0[];
extern uint8_t DAT_1430a03f0[];
extern uint8_t DAT_1430a03fc[];
extern uint8_t DAT_1430a0408[];
extern uint8_t DAT_1430a0418[];
extern uint8_t DAT_1430a0428[];
extern uint8_t DAT_1430a0438[];
extern uint8_t DAT_1430a0448[];
extern uint8_t DAT_1430a0458[];
extern uint8_t DAT_1430a0468[];
extern uint8_t DAT_1430a0480[];

uint8_t * BSWaterShaderPixelConstants_GetString(uint32_t argument1)

{
  switch(argument1) {
  case 0:
    return DAT_14309be20;
  case 1:
    return DAT_1430a0348;
  case 2:
    return DAT_1430a0358;
  case 3:
    return DAT_1430a0368;
  case 4:
    return DAT_1430a0380;
  case 5:
    return DAT_1430a0390;
  case 6:
    return DAT_1430a03a0;
  case 7:
    return DAT_1430a03b0;
  case 8:
    return DAT_1430a03c0;
  case 9:
    return DAT_14309fc58;
  case 10:
    return DAT_1430a03d0;
  case 0xb:
    return DAT_1430a03e0;
  case 0xc:
    return DAT_1430a03f0;
  case 0xd:
    return DAT_1430a03fc;
  case 0xe:
    return DAT_14309f678;
  case 0xf:
    return DAT_1430a0408;
  case 0x10:
    return DAT_1430a0418;
  case 0x11:
    return DAT_14309e708;
  case 0x12:
    return DAT_1430a0428;
  case 0x13:
    return DAT_1430a0438;
  case 0x14:
    return DAT_1430a0448;
  case 0x15:
    return DAT_1430a0458;
  case 0x16:
    return DAT_1430a0468;
  case 0x17:
    return DAT_143095aa0;
  case 0x18:
    return DAT_143094048;
  case 0x19:
    return DAT_143094058;
  default:
    return DAT_1430a0480;
  }
}
}   // namespace f4m_1428dfca0

// @f4 0x1428dfe00
// BSWaterShaderPixelConstants::GetSize   bswatershadercommon.cpp:103
namespace f4m_1428dfe10 {
// BSWaterShaderPixelConstants_GetSize (src: reasoned from jump-table dispatch in the executable).
// Returns a small category code for an unsigned selector.
int BSWaterShaderPixelConstants_GetSize(unsigned int x)
{
    switch (x)
    {
    case 0:  return 4;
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
    case 16: return 8;
    case 17: return 8;
    case 18: return 1;
    case 19: return 1;
    case 20: return 1;
    case 21: return 1;
    case 22: return 1;
    case 23: return 1;
    case 24: return 1;
    case 25: return 1;
    default: return 0;
    }
}
}   // namespace f4m_1428dfe10

// @f4 0x1428dfea0
// BSWaterShaderSamplers::GetString   bswatershadercommon.cpp:144
namespace f4m_1428dfeb0 {
extern "C" char DAT_1430a0578[];

// BSWaterShaderSamplers_GetString (src: reasoned from the sampler-name jump table in the executable).
char const* BSWaterShaderSamplers_GetString(unsigned int x)
{
    switch (x)
    {
    case 0:  return "ReflectionSampler";
    case 1:  return "RefractionSampler";
    case 2:  return "DisplacementSampler";
    case 3:  return "CubeMapSampler";
    case 4:  return "Normals01Sampler";
    case 5:  return "Normals02Sampler";
    case 6:  return "Normals03Sampler";
    case 7:  return "DepthSampler";
    case 8:  return "HalfResDepthSampler";
    case 9:  return "SSRSampler";
    case 10: return "SSRBlendSampler";
    case 11: return "MaterialIdSampler";
    default: return (char const*)DAT_1430a0578;
    }
}
}   // namespace f4m_1428dfeb0

// @f4 0x1428dff60
// BSWaterShaderMacros::Get   bswatershadercommon.cpp:176
namespace f4m_1428dff70 {
struct ShaderMacro {
    const char* name;
    const char* definition;
};

extern const char* pnumSpecularLights[];

ShaderMacro* BSWaterShaderMacros_Get(unsigned flags, ShaderMacro* macros)
{
    unsigned count = 0;
    {
        ShaderMacro& macro = macros[count++];
        macro.name = "WATER";
        macro.definition = "";
    }
    if (flags & 0x1) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VC";
        macro.definition = "";
    }
    if (flags & 0x2) {
        ShaderMacro& macro = macros[count++];
        macro.name = "NORMAL_TEXCOORD";
        macro.definition = "";
    }
    if (flags & 0x4) {
        ShaderMacro& macro = macros[count++];
        macro.name = "REFLECTIONS";
        macro.definition = "";
    }
    if (flags & 0x8) {
        ShaderMacro& macro = macros[count++];
        macro.name = "REFRACTIONS";
        macro.definition = "";
    }
    if (flags & 0x10) {
        ShaderMacro& macro = macros[count++];
        macro.name = "DEPTH";
        macro.definition = "";
    }
    if (flags & 0x40) {
        ShaderMacro& macro = macros[count++];
        macro.name = "WADING";
        macro.definition = "";
    }
    if (flags & 0x20) {
        ShaderMacro& macro = macros[count++];
        macro.name = "INTERIOR";
        macro.definition = "";
    }
    if (flags & 0x80) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VERTEX_ALPHA_DEPTH";
        macro.definition = "";
    }
    if (flags & 0x100) {
        ShaderMacro& macro = macros[count++];
        macro.name = "CUBEMAP";
        macro.definition = "";
    }
    if (flags & 0x200) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SSLR";
        macro.definition = "";
    }
    if (flags & 0x400) {
        ShaderMacro& macro = macros[count++];
        macro.name = "CLIP_VOLUME";
        macro.definition = "";
    }
    if (flags & 0x1000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "UNDERWATER";
        macro.definition = "";
    }

    unsigned technique = (flags >> 13) & 15;
    switch (technique) {
    case 8: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LOD";
        macro.definition = "";
        break;
    }
    case 9: {
        ShaderMacro& macro = macros[count++];
        macro.name = "STENCIL";
        macro.definition = "";
        break;
    }
    case 10: {
        ShaderMacro& macro = macros[count++];
        macro.name = "STENCIL_DISPLACEMENT";
        macro.definition = "";
        break;
    }
    case 11: {
        ShaderMacro& macro = macros[count++];
        macro.name = "SIMPLE";
        macro.definition = "";
        break;
    }
    case 12: {
        ShaderMacro& macro = macros[count++];
        macro.name = "FOG";
        macro.definition = "";
        break;
    }
    }

    unsigned lightCount = technique < 8 ? technique : 0;
    if (lightCount) {
        ShaderMacro& specular = macros[count++];
        ShaderMacro& lights = macros[count++];
        specular.name = "SPECULAR";
        specular.definition = "";
        const char* lightCountText = pnumSpecularLights[lightCount];
        lights.name = "NUM_SPECULAR_LIGHTS";
        lights.definition = lightCountText;
    }
    macros[count].name = 0;
    macros[count].definition = 0;
    return macros;
}
}   // namespace f4m_1428dff70

// @f4 0x1428e01b0
// BSWaterShaderMacros::GetVertexShaderID   bswatershadercommon.cpp:253
namespace f4m_1428e01c0 {
// Returns argument 1 unchanged.
int BSWaterShaderMacros_GetVertexShaderID(int value) { return value; }
}   // namespace f4m_1428e01c0

// @f4 0x1428e01c0
// BSWaterShaderMacros::GetPixelShaderID   bswatershadercommon.cpp:259
namespace f4m_1428e01d0 {
// Keeps only the 4-bit field at bit 13 when it is 9 or 10; other values pass unchanged.
uint32_t BSWaterShaderMacros_GetPixelShaderID(uint32_t flags)
{
    uint32_t field = (flags >> 13) & 0xF;
    if (field - 9 <= 1) {
        return field << 13;
    }
    return flags;
}
}   // namespace f4m_1428e01d0

// @f4 0x1428e01e0
// BSWaterShaderMacros::GetShaderVersion   bswatershadercommon.cpp:270
namespace f4m_1428e01f0 {
int BSWaterShaderMacros_GetShaderVersion(void* self) { return 26; }
}   // namespace f4m_1428e01f0
