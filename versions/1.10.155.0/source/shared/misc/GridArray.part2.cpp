#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

// @f4 0x1401d2760
// GridArray::DetachAll   gridarray.cpp:42
namespace f4m_1401d2770 {
// Detaches every cell of the grid, row by row.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (GridArray)
class GridArray
{
public:
    virtual ~GridArray();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(uint32_t x, uint32_t y);   // detaches one cell

    void GridArray_DetachAll();

    unsigned char unknown008[0x8];
    uint32_t sideLength;                 // cells along each side of the square grid
};

void GridArray::GridArray_DetachAll()
{
    for (uint32_t x = 0; x < sideLength; ++x)
    {
        for (uint32_t y = 0; y < sideLength; ++y)
            unknown028(x, y);
    }
}
}   // namespace f4m_1401d2770

// @f4 0x1401d27e0
// GridArray::SetCenter   gridarray.cpp:59
namespace f4m_1401d27f0 {
// Moves the grid to new coordinates: shifts it by the difference from the coordinates at +8 and +0xC (virtual at +0x20); whether it moved.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (GridArray); virtual slots and fields are named by their offset
class GridArray
{
public:
    virtual ~GridArray();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(int32_t dx, int32_t dy);

    bool GridArray_SetCenter(int32_t x, int32_t y);

    int32_t unknown008;   // 008
    int32_t unknown00C;   // 00C
};

bool GridArray::GridArray_SetCenter(int32_t x, int32_t y)
{
    int32_t dx = x - unknown008;
    int32_t dy = y - unknown00C;
    unknown020(dx, dy);
    return dx || dy;
}
}   // namespace f4m_1401d27f0

// @f4 0x1401d2a60
// GridArray::`scalar deleting destructor'
namespace f4m_1401d2a70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5efb8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* GridArray_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5efb8;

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
}   // namespace f4m_1401d2a70
