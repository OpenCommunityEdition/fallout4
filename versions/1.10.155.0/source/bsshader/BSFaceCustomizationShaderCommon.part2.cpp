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

// @f4 0x1428defe0
// BSFaceCustomizationShaderVertexConstants::GetSize   bsfacecustomizationshadercommon.cpp:44
namespace f4m_1428deff0 {
// 4 for 0, 1 for 1, 0 otherwise.
uint32_t BSFaceCustomizationShaderVertexConstants_GetSize(uint32_t value)
{
    switch (value) {
    case 0:
        return 4;
    case 1:
        return 1;
    }
    return 0;
}
}   // namespace f4m_1428deff0

// @f4 0x1428df000
// BSFaceCustomizationShaderPixelConstants::GetString   bsfacecustomizationshadercommon.cpp:58
namespace f4m_1428df010 {
extern const char DAT_14309e7d0[];

const char* BSFaceCustomizationShaderPixelConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "Params";
    case 1:
        return "TextureFlags";
    case 2:
        return "TintColors";
    case 3:
        return "BlendMult";
    case 4:
        return "MapIndex";
    default:
        return DAT_14309e7d0;
    }
}
}   // namespace f4m_1428df010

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

// @f4 0x1428df0c0
// BSFaceCustomizationShaderMacros::Get   bsfacecustomizationshadercommon.cpp:112
namespace f4m_1428df0d0 {
struct Obj {
    char m_pad[1];
};
void* BSFaceCustomizationShaderMacros_Get(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428df0d0

// @f4 0x1428df0e0
// BSFaceCustomizationShaderMacros::GetVertexShaderID   bsfacecustomizationshadercommon.cpp:122
namespace f4m_1428df0f0 {
// Returns the value it was given unchanged.
int BSFaceCustomizationShaderMacros_GetVertexShaderID(int value)
{
    return value;
}
}   // namespace f4m_1428df0f0

// @f4 0x1428df0f0
// BSFaceCustomizationShaderMacros::GetPixelShaderID   bsfacecustomizationshadercommon.cpp:128
namespace f4m_1428df100 {
// Returns the value it was given unchanged.
int BSFaceCustomizationShaderMacros_GetPixelShaderID(int value)
{
    return value;
}
}   // namespace f4m_1428df100

// @f4 0x1428df100
// BSFaceCustomizationShaderMacros::GetShaderVersion   bsfacecustomizationshadercommon.cpp:134
namespace f4m_1428df110 {
// Reports that no element was found.
int BSFaceCustomizationShaderMacros_GetShaderVersion(int value)
{
    (void)value;
    return 0;
}
}   // namespace f4m_1428df110
