#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14028c510
// TESRegionData::SetPriority   tesregiondata.cpp:81
namespace f4m_14028c520 {
struct Record_14028c520
{
    unsigned __int64 field00;
    unsigned short field08;
    unsigned char value;
};

// src: reasoned - stores a percentage up to one hundred and returns whether it was accepted.
bool SetPercentageIfValid(Record_14028c520* record, unsigned char value)
{
    bool accepted = value <= 100;
    if (accepted)
        record->value = value;
    return accepted;
}
}   // namespace f4m_14028c520

// @f4 0x14028c520
// TESRegionData::`scalar deleting destructor'
namespace f4m_14028c530 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a098;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionData_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a098;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14028c530
