#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141c4abb0
// NiBezFloatKey::RegisterLoader   nibezfloatkey.cpp:23
namespace f4m_141c4abc0 {
extern uint8_t bRegistered;
extern uint8_t DAT_145c0b7e2;

typedef void (*Fn)();
void NiBezFloatKey_CreateFromStream();
void NiBezFloatKey_SaveToStream();
void NiBezFloatKey_CreateArray();
void NiBezFloatKey_DeleteArray();
void NiBezFloatKey_Interpolate();
void NiBezFloatKey_Equal();
void NiBezFloatKey_Insert();
extern char NiBezFloatKey_Copy[];
extern char NiBezFloatKey_FillDerivedVals[];

extern Fn DAT_145c0aa70;
extern Fn DAT_145c0b5b0;
extern void* DAT_145c0ab90;
extern void* DAT_145c0b130;
extern void* DAT_145c0add0;
extern Fn DAT_145c0b250;
extern void* DAT_145c0aef0;
extern Fn DAT_145c0b370;
extern Fn DAT_145c0acb0;
extern Fn DAT_145c0b010;
extern void* DAT_145c0b6d0;
extern Fn DAT_145c0b490;

int NiBezFloatKey_RegisterLoader()
{
    if (bRegistered)
        return 0;
    bRegistered = 1;
    DAT_145c0aa70 = NiBezFloatKey_CreateFromStream;
    DAT_145c0b7e2 = 0x10;
    DAT_145c0b5b0 = NiBezFloatKey_SaveToStream;
    DAT_145c0ab90 = 0;
    DAT_145c0b130 = NiBezFloatKey_Copy;
    DAT_145c0add0 = 0;
    DAT_145c0b250 = NiBezFloatKey_CreateArray;
    DAT_145c0aef0 = 0;
    DAT_145c0b370 = NiBezFloatKey_DeleteArray;
    DAT_145c0acb0 = NiBezFloatKey_Interpolate;
    DAT_145c0b010 = NiBezFloatKey_Equal;
    DAT_145c0b6d0 = NiBezFloatKey_FillDerivedVals;
    DAT_145c0b490 = NiBezFloatKey_Insert;
    return 1;
}
}   // namespace f4m_141c4abc0

// @f4 0x142af1f10
// `dynamic initializer for 'theNiBezFloatKeyautoloader''   nibezfloatkey.cpp:23
namespace f4m_142af1f20 {
extern uint32_t NiBezFloatKeyautoloaderresult;
uint32_t NiBezFloatKey_RegisterLoader();

void init_theNiBezFloatKeyautoloader()
{
    NiBezFloatKeyautoloaderresult = NiBezFloatKey_RegisterLoader();
}
}   // namespace f4m_142af1f20
