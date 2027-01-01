#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c2cf60
// NiFloatKey::RegisterLoader   nifloatkey.cpp:22
namespace f4m_141c2cf70 {
extern uint8_t bRegistered;
extern unsigned char NiFloatKey_CreateFromStream[];
extern uint64_t NiAnimationKey_ms_loaders;
extern unsigned char NiFloatKey_SaveToStream[];
extern uint8_t NiAnimationKey_ms_keysizes;
extern uint64_t NiAnimationKey_ms_saves;
extern unsigned char NiFloatKey_Copy[];
extern uint64_t NiAnimationKey_ms_curves;
extern uint64_t NiAnimationKey_ms_copies;
extern unsigned char NiFloatKey_CreateArray[];
extern uint64_t NiAnimationKey_ms_interpd1s;
extern uint64_t NiAnimationKey_ms_arrays;
extern unsigned char NiFloatKey_DeleteArray[];
extern uint64_t NiAnimationKey_ms_interpd2s;
extern uint64_t NiAnimationKey_ms_deletes;
extern unsigned char NiFloatKey_Interpolate[];
extern uint64_t NiAnimationKey_ms_inserts;
extern uint64_t NiAnimationKey_ms_interps;
extern unsigned char NiFloatKey_Equal[];
extern uint64_t NiAnimationKey_ms_equals;
extern unsigned char NiFloatKey_FillDerivedVals[];
extern uint64_t NiAnimationKey_ms_fillderived;

uint32_t NiFloatKey_RegisterLoader()
{
    const uint8_t value1 = bRegistered;
    if (!(value1 == 0)) {
        return 0;
    }
    bRegistered = 1;
    NiAnimationKey_ms_loaders = reinterpret_cast<uintptr_t>(NiFloatKey_CreateFromStream);
    NiAnimationKey_ms_keysizes = 8;
    NiAnimationKey_ms_saves = reinterpret_cast<uintptr_t>(NiFloatKey_SaveToStream);
    NiAnimationKey_ms_curves = static_cast<uint64_t>(0);
    NiAnimationKey_ms_copies = reinterpret_cast<uintptr_t>(NiFloatKey_Copy);
    NiAnimationKey_ms_interpd1s = static_cast<uint64_t>(0);
    NiAnimationKey_ms_arrays = reinterpret_cast<uintptr_t>(NiFloatKey_CreateArray);
    NiAnimationKey_ms_interpd2s = static_cast<uint64_t>(0);
    NiAnimationKey_ms_deletes = reinterpret_cast<uintptr_t>(NiFloatKey_DeleteArray);
    NiAnimationKey_ms_inserts = static_cast<uint64_t>(0);
    NiAnimationKey_ms_interps = reinterpret_cast<uintptr_t>(NiFloatKey_Interpolate);
    NiAnimationKey_ms_equals = reinterpret_cast<uintptr_t>(NiFloatKey_Equal);
    NiAnimationKey_ms_fillderived = reinterpret_cast<uintptr_t>(NiFloatKey_FillDerivedVals);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace f4m_141c2cf70

// @f4 0x142af1200
// `dynamic initializer for 'theNiFloatKeyautoloader''   nifloatkey.cpp:22
namespace f4m_142af1210 {
extern int NiFloatKeyautoloaderresult;
int NiFloatKey_RegisterLoader();

void init_theNiFloatKeyautoloader()
{
    NiFloatKeyautoloaderresult = NiFloatKey_RegisterLoader();
}
}   // namespace f4m_142af1210
