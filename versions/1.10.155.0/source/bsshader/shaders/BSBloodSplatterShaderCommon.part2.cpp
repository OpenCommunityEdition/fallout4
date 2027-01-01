#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <functional>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>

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
