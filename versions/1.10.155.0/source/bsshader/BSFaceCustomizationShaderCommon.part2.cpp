#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1428defb0
// BSFaceCustomizationShaderVertexConstants::GetString   bsfacecustomizationshadercommon.cpp:31
namespace f4m_1428defc0 {
extern const char DAT_14309fae0[];

// The name of constant index (0 "World", 1 "QuadTransform").
const char* BSFaceCustomizationShaderVertexConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "World";
    case 1:
        return "QuadTransform";
    }
    return DAT_14309fae0;
}
}   // namespace f4m_1428defc0

// @f4 0x1428df050
// BSFaceCustomizationShaderPixelConstants::GetSize   bsfacecustomizationshadercommon.cpp:73
namespace f4m_1428df060 {
int BSFaceCustomizationShaderPixelConstants_GetSize(int type)
{
    switch (type) {
    case 0:
        return 1;
    case 1:
        return 0;
    case 2:
        return 0;
    case 3:
        return 0;
    case 4:
        return 0;
    default:
        return 0;
    }
}
}   // namespace f4m_1428df060

// @f4 0x1428df070
// BSFaceCustomizationShaderSamplers::GetString   bsfacecustomizationshadercommon.cpp:91
namespace f4m_1428df080 {
extern const char DAT_14309fbc0[];

const char* BSFaceCustomizationShaderSamplers_GetString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "MaskSampler";
    case 1:
        return "DiffuseSampler";
    case 2:
        return "NormalSampler";
    case 3:
        return "SmoothSpecMaskSampler";
    case 4:
        return "ColorLookupSampler";
    default:
        return DAT_14309fbc0;
    }
}
}   // namespace f4m_1428df080
