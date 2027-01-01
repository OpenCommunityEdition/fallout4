#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

// @f4 0x1401d2700
// GridArray::GridArray   gridarray.cpp:16
namespace f4m_1401d2710 {
struct DispatchObject1401d2710 { const void* dispatch; };
extern const char DAT_142c5efb8[];

DispatchObject1401d2710* GridArray_ctor(DispatchObject1401d2710* self)
{
    self->dispatch = DAT_142c5efb8;
    return self;
}
}   // namespace f4m_1401d2710

// @f4 0x1401d2720
// GridArray::~GridArray   gridarray.cpp:21
namespace f4m_1401d2730 {
// Object whose vtable is installed here (src: RTTI GridArray).
struct GridArray {
    const void* const* vtable;
};

// vtable of GridArray (src: RTTI .?AVGridArray@@)
extern const void* const DAT_142c5efb8[];

// src: RTTI (constructor of GridArray with nothing to do but install its vtable)
void ConstructGridArray(GridArray* object)
{
    object->vtable = DAT_142c5efb8;
}
}   // namespace f4m_1401d2730

// @f4 0x1401d2740
// GridArray::Init   gridarray.cpp:29
namespace f4m_1401d2750 {
struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
};


void GridArray_Init(Object* apThis)
{
	apThis->uc = 0xffffd8f0;
	apThis->u8 = 0xffffd8f0;
}
}   // namespace f4m_1401d2750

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

// @f4 0x1401d27d0
// GridArray::KillAll   gridarray.cpp:36
namespace f4m_1401d27e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void GridArray_KillAll(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_1401d27e0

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

// @f4 0x1401d2830
// GridArray::Shift   gridarray.cpp:80
namespace f4m_1401d2840 {
// Source: FNV fallout_shared/gridarray.cpp; target virtual layout verified.
class GridArray
{
  public:
    GridArray();
    virtual ~GridArray();
    int GetCenterX() const;
    int m_fCenterY() const;
    unsigned int GetGridDimension() const;
    void SetDimension(unsigned int dimension);
    virtual void DetachAllCells();
    virtual void AttachAllCells();
    virtual bool SetGridPosition(int x, int y);
    virtual void Shift(int x, int y);
    void GridArray_Shift(int,int);
    virtual void Detach(unsigned int, unsigned int) = 0;
    virtual void ClearTileExtraPair(unsigned int, unsigned int) = 0;
    virtual void MoveItem(unsigned int, unsigned int, unsigned int, unsigned int) = 0;
    virtual void SwapTileExtraPair(unsigned int, unsigned int, unsigned int, unsigned int) = 0;

  protected:
    int iHorizontalPixelCenterObj;
    int iCenterPixelY;
    unsigned int uiDimension;
};

void GridArray::GridArray_Shift(int aiShiftX, int aiShiftY)

{

    unsigned int j = 0;

    unsigned int i = 0;

    iHorizontalPixelCenterObj += aiShiftX;

    iCenterPixelY += aiShiftY;

    if ((unsigned int)abs(aiShiftX) >= uiDimension || (unsigned int)abs(aiShiftY) >= uiDimension)

    {

        DetachAllCells();

        return;

    }

    while (aiShiftX != 0)

    {

        if (aiShiftX < 0)

        {

            for (i = 0; i < uiDimension; ++i)

            {

                j = uiDimension - 1;

                Detach(j, i);

                for (; j > 0; --j)

                    MoveItem(j - 1, i, j, i);

                ClearTileExtraPair(j, i);

            }

            ++aiShiftX;

        }

        else

        {

            for (i = 0; i < uiDimension; ++i)

            {

                j = 0;

                Detach(j, i);

                for (; j < uiDimension - 1; ++j)

                    MoveItem(j + 1, i, j, i);

                ClearTileExtraPair(j, i);

            }

            --aiShiftX;

        }

    }

    while (aiShiftY != 0)

    {

        if (aiShiftY < 0)

        {

            for (j = 0; j < uiDimension; ++j)

            {

                i = uiDimension - 1;

                Detach(j, i);

                for (; i > 0; --i)

                    MoveItem(j, i - 1, j, i);

                ClearTileExtraPair(j, i);

            }

            ++aiShiftY;

        }

        else

        {

            for (j = 0; j < uiDimension; ++j)

            {

                i = 0;

                Detach(j, i);

                for (; i < uiDimension - 1; ++i)

                    MoveItem(j, i + 1, j, i);

                ClearTileExtraPair(j, i);

            }

            --aiShiftY;

        }

    }

}
}   // namespace f4m_1401d2840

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
