#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428db990
// BSDFLightShaderVertexConstants::GetString   bsdflightshadercommon.cpp:41
namespace f4m_1428db9a0 {
// BSDFLightShaderVertexConstants_GetString: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* BSDFLightShaderVertexConstants_GetString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "WorldViewProj";
    default:
        return "Add-your-constant-to-BSDFLightShaderVertexConstants::GetString()";
    }
}
}   // namespace f4m_1428db9a0

// @f4 0x1428db9d0
// BSDFLightShaderPixelConstants::GetString   bsdflightshadercommon.cpp:66
namespace f4m_1428db9e0 {
namespace BSDFLightShaderPixelConstants {
    const char* GetString(uint32_t index);
}

// Returns the shader constant name for a BSDF light pixel shader constant index.
// src: PC_PDB_2019 0x1428db9e0
const char* BSDFLightShaderPixelConstants::GetString(uint32_t index)
{
    switch (index) {
    case 1:
        return "LightVector";
    case 2:
        return "LightColor";
    case 3:
        return "LightAttenuation";
    case 4:
        return "ProjectedLightVector";
    case 5:
        return "SpotData";
    case 6:
        return "DirectionalAmbient";
    case 7:
        return "SplitDistances";
    case 8:
        return "FadeDistances";
    case 9:
        return "ShadowMapProj";
    case 10:
        return "ShadowSampleParam";
    case 11:
        return "ShadowWorldScale";
    case 12:
        return "ShadowFadeParam";
    case 13:
        return "ShadowLightParam";
    case 0:
        return "VPOSOffset";
    case 14:
        return "CharacterLightParams";
    case 15:
        return "DynamicResolutionParam";
    case 16:
        return "WorldRainLevel";
    default:
        return "Add-your-constant-to-BSDFLightShaderPixelConstants::GetString()";
    }
}
}   // namespace f4m_1428db9e0

// @f4 0x1428dbad0
// BSDFLightShaderPixelConstants::GetSize   bsdflightshadercommon.cpp:96
namespace f4m_1428dbae0 {
// Maps a type code (with its flag byte) to a category: 9 depends on flag bit 1
uint32_t BSDFLightShaderPixelConstants_GetSize(uint32_t auiType, uint8_t aucFlags) {
    if (auiType == 9)
        return (aucFlags & 2) | 4;
    switch (auiType) {
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 7: case 8: case 10:
    case 12: case 13: case 14: case 15: case 16:
        return 1;
    case 6:
        return 4;
    case 9:
        return 6;
    case 11:
        return 2;
    default:
        return 0;
    }
}
}   // namespace f4m_1428dbae0

// @f4 0x1428dbb60
// BSDFLightShaderSamplers::GetString   bsdflightshadercommon.cpp:135
namespace f4m_1428dbb70 {
extern unsigned char DAT_14309e810[];
extern unsigned char DAT_1430941b8[];
extern unsigned char DAT_14309e830[];
extern unsigned char DAT_143094008[];
extern unsigned char DAT_14309e848[];
extern unsigned char DAT_14309e860[];
extern unsigned char DAT_14309e878[];
extern unsigned char DAT_14309e888[];
extern unsigned char DAT_14309e898[];
extern unsigned char DAT_14309e8a8[];

uint32_t BSDFLightShaderSamplers_GetString(uint64_t arg1)
{
    switch (static_cast<uint32_t>(arg1)) {
    case 0: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e810));
    }
    case 1: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_1430941b8));
    }
    case 2: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e830));
    }
    case 3: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_143094008));
    }
    case 4: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e848));
    }
    case 5: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e860));
    }
    case 6: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e878));
    }
    case 7: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e888));
    }
    case 8: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e898));
    }
    default: {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_14309e8a8));
    }
    }
}
}   // namespace f4m_1428dbb70
