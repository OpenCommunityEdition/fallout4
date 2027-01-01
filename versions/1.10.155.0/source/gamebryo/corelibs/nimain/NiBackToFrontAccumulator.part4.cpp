#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bdaa50
// NiBackToFrontAccumulator::RegisterObjectArray   nibacktofrontaccumulator.cpp:44
namespace f4m_141bdaa60 {
class NiAVObject;

// src: modding community (Gamebryo NiTListItem: next, previous, element)
struct NiTListItem {
    NiTListItem* next;      // 00
    NiTListItem* previous;  // 08
    NiAVObject* element;    // 10
};

// src: modding community (Gamebryo NiTPointerAllocator: hands out list nodes and counts them)
struct NiTPointerAllocator {
    uint32_t count;  // 00
};

NiTListItem* BSPointerAllocator_Allocate(NiTPointerAllocator* allocator);  // NiTPointerAllocator::Allocate

// src: modding community (Gamebryo NiVisibleArray: the objects and their count)
struct NiVisibleArray {
    NiAVObject** objects;  // 00
    uint32_t count;        // 08
};

// src: RTTI (.?AVNiBackToFrontAccumulator@@); fields from this function, names from the modding community (Gamebryo)
class NiBackToFrontAccumulator {
public:
    virtual ~NiBackToFrontAccumulator();

    void* unk08;
    void* unk10;
    NiTListItem* head;                // 18
    NiTListItem* tail;                // 20
    NiTPointerAllocator allocator;    // 28
};

// src: modding community (NiAccumulator::RegisterObjectArray, slot 42, overridden by NiBackToFrontAccumulator) and
// RTTI. Appends every visible object to the accumulator's list, to be sorted back to front later.
void RegisterObjectArray(NiBackToFrontAccumulator* accumulator, NiVisibleArray& array)
{
    uint32_t count = array.count;
    for (uint32_t i = 0; i < count; ++i) {
        NiAVObject* object = array.objects[i];
        NiTListItem* item = BSPointerAllocator_Allocate(&accumulator->allocator);
        item->element = object;
        item->next = 0;
        item->previous = accumulator->tail;
        if (accumulator->tail) {
            accumulator->tail->next = item;
        } else {
            accumulator->head = item;
        }
        ++accumulator->allocator.count;
        accumulator->tail = item;
    }
}
}   // namespace f4m_141bdaa60

// @f4 0x142af03c0
// `dynamic initializer for 'NiBackToFrontAccumulator::ms_RTTI''   nibacktofrontaccumulator.cpp:20
namespace f4m_142af03d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBackToFrontAccumulator_ms_RTTI;
extern TypeInfo NiAccumulator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBackToFrontAccumulator type by name.  src: STRING "NiBackToFrontAccumulator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBackToFrontAccumulator_ms_RTTI, "NiBackToFrontAccumulator", &NiAccumulator_ms_RTTI);
}
}   // namespace f4m_142af03d0
