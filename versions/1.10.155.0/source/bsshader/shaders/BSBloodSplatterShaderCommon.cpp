#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <functional>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>

// @f4 0x1428dbff0
// BSBloodSplatterShaderTechniques::GetString   bsbloodsplattershadercommon.cpp:29
namespace f4m_1428dc000 {
extern const char DAT_14309ea38[];

// The name of texture slot index (0 "Splatter", 1 "Flare").
const char* BSBloodSplatterShaderTechniques_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "Splatter";
    case 1:
        return "Flare";
    }
    return DAT_14309ea38;
}
}   // namespace f4m_1428dc000

// @f4 0x1428dc020
// BSBloodSplatterShaderVertexConstants::GetString   bsbloodsplattershadercommon.cpp:43
namespace f4m_1428dc030 {
extern const char DAT_14309be70[];

// The name of constant index (0 "WorldViewProj", 1 "LightLoc", 2 "Ctrl").
const char* BSBloodSplatterShaderVertexConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "WorldViewProj";
    case 1:
        return "LightLoc";
    case 2:
        return "Ctrl";
    }
    return DAT_14309be70;
}
}   // namespace f4m_1428dc030

// @f4 0x1428dc060
// BSBloodSplatterShaderVertexConstants::GetSize   bsbloodsplattershadercommon.cpp:58
namespace f4m_1428dc070 {
// 4 for 0, 1 for 1 or 2, 0 otherwise.
uint32_t BSBloodSplatterShaderVertexConstants_GetSize(uint32_t value)
{
    switch (value) {
    case 0:
        return 4;
    case 1:
        return 1;
    case 2:
        return 1;
    }
    return 0;
}
}   // namespace f4m_1428dc070

// @f4 0x1428dc090
// BSBloodSplatterShaderPixelConstants::GetString   bsbloodsplattershadercommon.cpp:73
namespace f4m_1428dc0a0 {
// BSBloodSplatterShaderPixelConstants_GetString: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* BSBloodSplatterShaderPixelConstants_GetString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "Alpha";
    default:
        return "Add-your-constant-to-BSLightingShaderPixelConstants::GetString()";
    }
}
}   // namespace f4m_1428dc0a0

// @f4 0x1428dc0b0
// BSBloodSplatterShaderPixelConstants::GetSize   bsbloodsplattershadercommon.cpp:86
namespace f4m_1428dc0c0 {
// BSBloodSplatterShaderPixelConstants_GetSize: returns 1 when a_value is zero, otherwise 0.

int BSBloodSplatterShaderPixelConstants_GetSize(int a_value)
{
    return a_value == 0;
}
}   // namespace f4m_1428dc0c0

// @f4 0x1428dc0c0
// BSBloodSplatterShaderSamplers::GetString   bsbloodsplattershadercommon.cpp:99
namespace f4m_1428dc0d0 {
extern const char DAT_14309ead0[];

// The name of texture index (0 "BloodColor", 1 "BloodAlpha", 2 "FlareColor", 3 "FlareHDR").
const char* BSBloodSplatterShaderSamplers_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "BloodColor";
    case 1:
        return "BloodAlpha";
    case 2:
        return "FlareColor";
    case 3:
        return "FlareHDR";
    }
    return DAT_14309ead0;
}
}   // namespace f4m_1428dc0d0

// @f4 0x1428dc100
// BSBloodSplatterShaderMacros::Get   bsbloodsplattershadercommon.cpp:121
namespace f4m_1428dc110 {
extern char DAT_142c4bb83[];
struct Names_1428dc110 {
    const char* name;
    const char* detail;
    void* a;
    void* b;
};

// The names of decal pass index (0 SPLATTER, 1 FLARE; empty otherwise).
Names_1428dc110* BSBloodSplatterShaderMacros_Get(uint32_t index, Names_1428dc110* names)
{
    const char* name;
    switch (index) {
    case 0:
        name = "SPLATTER";
        break;
    case 1:
        name = "FLARE";
        break;
    default:
        names->name = DAT_142c4bb83;
        names->detail = DAT_142c4bb83;
        names->a = 0;
        names->b = 0;
        return names;
    }
    names->name = name;
    names->detail = DAT_142c4bb83;
    names->a = 0;
    names->b = 0;
    return names;
}
}   // namespace f4m_1428dc110

// @f4 0x1428dc160
// BSBloodSplatterShaderMacros::GetVertexShaderID   bsbloodsplattershadercommon.cpp:142
namespace f4m_1428dc170 {
// Returns the value it was given unchanged.
int BSBloodSplatterShaderMacros_GetVertexShaderID(int value)
{
    return value;
}
}   // namespace f4m_1428dc170

// @f4 0x1428dc170
// BSBloodSplatterShaderMacros::GetPixelShaderID   bsbloodsplattershadercommon.cpp:148
namespace f4m_1428dc180 {
// Returns the handle it was given unchanged.
int BSBloodSplatterShaderMacros_GetPixelShaderID(int handle)
{
    return handle;
}
}   // namespace f4m_1428dc180

// @f4 0x1428dc180
// BSBloodSplatterShaderMacros::GetShaderVersion   bsbloodsplattershadercommon.cpp:154
namespace f4m_1428dc190 {
int BSBloodSplatterShaderMacros_GetShaderVersion(void* self) { return 1; }
}   // namespace f4m_1428dc190
