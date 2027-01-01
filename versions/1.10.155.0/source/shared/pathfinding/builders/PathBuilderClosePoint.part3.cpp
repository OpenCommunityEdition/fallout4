#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x140799320
// BSPathingSolution::AddPathingNode   bspathingsolution.h:417
namespace f4m_140799330 {
struct PositionVector {
    float x;
    float y;
    float z;
};

struct PositionedEntryValue {
    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
    void* unknown10;
    void* unknown18;
    void* reference;
    uint16_t unknown28;
    uint8_t unknown2a;
    uint8_t unknown2b;
};

struct PositionedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

class PositionedEntryOwner;

PositionedEntryValue* BSPathingLocation_ctor(PositionedEntryValue* destination, const PositionedEntryValue* source);
uint32_t BSTArray_Add(PositionedEntryArray* entries, PositionedEntryValue* value, const PositionVector* position);

// src: reasoned name from copying the value and appending it with its position.
uint32_t AddPositionedEntry(PositionedEntryOwner* owner, const PositionedEntryValue* value,
                            const PositionVector& position)
{
    PositionVector coordinates;
    coordinates.x = position.x;
    coordinates.y = position.y;
    coordinates.z = position.z;

    PositionedEntryValue storage;
    PositionedEntryValue* copy = BSPathingLocation_ctor(&storage, value);
    PositionedEntryArray* entries = reinterpret_cast<PositionedEntryArray*>(
        reinterpret_cast<unsigned char*>(owner) + 0x90);
    return BSTArray_Add(entries, copy, &coordinates);
}
}   // namespace f4m_140799330

// @f4 0x142a66670
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathBuilderClosePointPath''   pathbuilderclosepoint.cpp:95
namespace f4m_142a66680 {
extern "C" {
int PathingRequestClosePoint_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* factory, int typeId);
int atexit_f(void* obj);
extern char DAT_145a07648[];
extern char destroy_autoRegisterPathBuilderClosePointPath[];
}

int init_autoRegisterPathBuilderClosePointPath() {
    int typeId = PathingRequestClosePoint_GetClassType();
    AutoRegisterPathBuilderFactory_ctor(DAT_145a07648, typeId);
    return atexit_f(destroy_autoRegisterPathBuilderClosePointPath);
}
}   // namespace f4m_142a66680

// @f4 0x142bbe5e0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathBuilderClosePointPath''
namespace f4m_142bbe5f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07648;

void destroy_autoRegisterPathBuilderClosePointPath_2()
{
    DAT_145a07648 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe5f0
