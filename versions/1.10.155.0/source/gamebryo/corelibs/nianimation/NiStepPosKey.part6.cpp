#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c51540
// NiStepPosKey::SaveToStream   nistepposkey.cpp:155
namespace f4m_141c51550 {
struct Element
{
    uint8_t unknown000[0x10];
};

extern "C" void NiPosKey_SaveBinary(void* object, void* element);

void NiStepPosKey_SaveToStream(void* object, Element* elements, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    Element* current = elements;

    do
    {
        NiPosKey_SaveBinary(object, current);
        ++current;
    } while (--remaining);
}
}   // namespace f4m_141c51550

// @f4 0x141c515a0
// NiStepPosKey::Copy   nistepposkey.cpp:43
namespace f4m_141c515b0 {
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void NiStepPosKey_Copy_2(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace f4m_141c515b0

// @f4 0x141c51990
// NiStepPosKey::`vector deleting destructor'
namespace f4m_141c519a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepPosKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c519a0

// @f4 0x142af2180
// `dynamic initializer for 'theNiStepPosKeyautoloader''   nistepposkey.cpp:20
namespace f4m_142af2190 {
extern uint32_t NiStepPosKeyautoloaderresult;
uint32_t NiStepPosKey_RegisterLoader();

void init_theNiStepPosKeyautoloader()
{
    NiStepPosKeyautoloaderresult = NiStepPosKey_RegisterLoader();
}
}   // namespace f4m_142af2190
