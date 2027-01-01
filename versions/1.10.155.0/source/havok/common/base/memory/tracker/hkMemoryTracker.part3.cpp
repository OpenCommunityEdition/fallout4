#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141ac3400
// hkMemoryTracker::isBasicType   hkmemorytracker.cpp:68
namespace f4m_141ac3410 {
void* hkMemoryTracker_findTypeDefinition(void* a1, void* a2);

struct ResultFlag_141ac3410
{
    uint8_t value;      
};

struct Object_141ac3410
{
    char unk00[0x13];   
    uint8_t check;      
};

ResultFlag_141ac3410* hkMemoryTracker_isBasicType(void* a1, ResultFlag_141ac3410* flag, void* a2)
{
    Object_141ac3410* entry = (Object_141ac3410*)hkMemoryTracker_findTypeDefinition(a1, a2);
    if (entry == 0) {
        flag->value = 0;
    } else {
        flag->value = (entry->check == 0);
    }
    return flag;
}
}   // namespace f4m_141ac3410

// @f4 0x141ac34a0
// hkMemoryTracker::getInstance   hkmemorytracker.cpp:33
namespace f4m_141ac34b0 {
extern void* hkMemoryTracker_s_singleton;
extern void* dummy_f;
extern uint32_t DAT_145b0d120;
extern uint8_t getInstance_5_destroy_dummy;
extern void* DAT_142e08968;

void atexit_f(void* object);

void* hkMemoryTracker_getInstance()
{
    void* result = hkMemoryTracker_s_singleton;
    if (result == 0)
    {
        if ((DAT_145b0d120 & 1) == 0)
        {
            DAT_145b0d120 |= 1;
            dummy_f = &DAT_142e08968;
            atexit_f(&getInstance_5_destroy_dummy);
        }
        result = &dummy_f;
    }
    return result;
}
}   // namespace f4m_141ac34b0

// @f4 0x141ac3550
// hkDummyMemoryTrackerImpl::`scalar deleting destructor'
namespace f4m_141ac3560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e088f8[];

Object* hkDummyMemoryTrackerImpl_scalar_deleting_destructor(Object* apArg1)
{
    apArg1->m0 = DAT_142e088f8;
    return apArg1;
}
}   // namespace f4m_141ac3560

// @f4 0x142bfcb30
// `hkMemoryTracker::getInstance'::`5'::`dynamic atexit destructor for 'dummy''
namespace f4m_142bfcb40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e088f8;
extern void* dummy_f;

void getInstance_5_destroy_dummy_2()
{
    dummy_f = &DAT_142e088f8;
}
}   // namespace f4m_142bfcb40
