#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <algorithm>
#include <cstdint>
#include <new>
#include <string.h>

// @f4 0x14250c320
// BSNavmeshGrid::BSNavmeshGrid   bsnavmeshgrid.cpp:29
namespace f4m_14250c330 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFieldsCAnd0And28(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 12) = 0x7f7fffff;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    return fields;
}
}   // namespace f4m_14250c330

// @f4 0x14250c340
// BSNavmeshGrid::Clear   bsnavmeshgrid.cpp:36
namespace f4m_14250c350 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, unsigned* state) throw();
void BSTArrayBase_dtor(void* base) throw();
void BSTArrayHeapAllocator_dtor(void* allocator) throw();
void BSTArrayHeapAllocator_Deallocate(void* allocator) throw();

struct Bucket : BSTArrayHeapAllocator, BSTArrayBase
{
    void destroy() throw()
    {
        if (data)
        {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
        BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator*>(this));
    }
};

class BSNavmeshGrid
{
public:
    unsigned iGridSize;              // 0x00
    float fColumnSectionLen;         // 0x04
    float fRowSectionLen;            // 0x08
    NiPoint3 GridBoundsMin;          // 0x0c
    NiPoint3 GridBoundsMax;          // 0x18
    Bucket* GridData;                // 0x28

    void Clear();  // src: PC_PDB_2019 0x14250c350
};

void BSNavmeshGrid::Clear()
{
    Bucket* b = GridData;
    if (b)
    {
        void* block = (char*)b - 8;
        int n = *(int*)block;
        Bucket* slot = b + n;
        while (--n >= 0)
        {
            --slot;
            slot->destroy();
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(block, false);
        GridData = 0;
    }
    iGridSize = 0;
    *(unsigned*)&GridBoundsMin.x = 0x7f7fffff;
}
}   // namespace f4m_14250c350

// @f4 0x14250c500
// BSNavmeshGrid::GetTriangleDataForAABB   bsnavmeshgrid.cpp:173
namespace f4m_14250c510 {
void BSNavmeshGrid_DoGetTriangleDataForAABB();

void BSNavmeshGrid_GetTriangleDataForAABB(void)
{
    BSNavmeshGrid_DoGetTriangleDataForAABB();
    return;
}
}   // namespace f4m_14250c510

// @f4 0x14250c510
// BSNavmeshGrid::GetTriangleDataForAABB   bsnavmeshgrid.cpp:183
namespace f4m_14250c520 {
void BSNavmeshGrid_DoGetTriangleDataForAABB_2();

void BSNavmeshGrid_GetTriangleDataForAABB_2(void)
{
    BSNavmeshGrid_DoGetTriangleDataForAABB_2();
    return;
}
}   // namespace f4m_14250c520

// @f4 0x14250c8b0
// BSNavmeshGrid::IsTriangleInGridCell   bsnavmeshgrid.cpp:293
namespace f4m_14250c8c0 {
// BSTArray<unsigned short, BSTArrayHeapAllocator> — layout from matched functions
class BSTArray_unsigned_short :
    public BSTArrayHeapAllocator,
    public BSTArrayBase
{
};

// src: PDB 1.10.155 (NiPoint3 = 3 floats, 12 bytes each)
class BSNavmeshGrid
{
public:
    unsigned int iGridSize;            // 00
    float fColumnSectionLen;           // 04
    float fRowSectionLen;              // 08
    char pad_0C[0x1C];                 // 0C
    BSTArray_unsigned_short* GridData; // 28
};

// BSNavmeshGrid::IsTriangleInGridCell  // src: PDB 1.10.155
bool BSNavmeshGrid_IsTriangleInGridCell(BSNavmeshGrid* self, unsigned short aiTriangle, unsigned int aiIndex)
{
    BSTArray_unsigned_short* pArray = &self->GridData[aiIndex];
    int iFound = -1;
    uint32_t iSize = pArray->size;
    uint32_t i = 0;
    if (iSize == 0)
        goto done;
    __int64 byteOffset = 0;
scan:
    if (iFound != -1)
        goto done;
    if (*((unsigned short*)((char*)pArray->data + byteOffset)) == aiTriangle)
        iFound = (int)i;
    ++i;
    byteOffset += 2;
    if (i < iSize)
        goto scan;
done:
    return iFound != -1;
}
}   // namespace f4m_14250c8c0

// @f4 0x14250c910
// BSNavmeshGrid::GetGridPosition   bsnavmeshgrid.cpp:247
namespace f4m_14250c920 {
struct Vec3_14250c920
{
    float x, y, z;
    Vec3_14250c920(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct GridMap_14250c920
{
    float pad0;
    float scaleX;
    float scaleY;
    float offsetX;
    float offsetY;
    float height;

    Vec3_14250c920 BSNavmeshGrid_GetGridPosition(uint32_t x, uint32_t y) const;
};

Vec3_14250c920 GridMap_14250c920::BSNavmeshGrid_GetGridPosition(uint32_t x, uint32_t y) const
{
    return Vec3_14250c920((float)x * scaleX + offsetX, (float)y * scaleY + offsetY, height);
}
}   // namespace f4m_14250c920

// @f4 0x14250cae0
// BSNavmeshGrid::Write   bsnavmeshgrid.cpp:302
namespace f4m_14250caf0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void* vf1(float);
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(int) throw();
    virtual void vf5();
    virtual void* vf6(int) throw();
};

struct Object2
{
    uint32_t m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    uint8_t pad24[4];
    void BSNavmeshGrid_Write(Object* __restrict apArg2);
    void* __restrict m28;
};

void Object2::BSNavmeshGrid_Write(Object* apArg2)
{
    apArg2->vf4((&this->m0)[0]);
    apArg2->vf1((&this->m4)[0]);
    apArg2->vf1(this->m8);
    apArg2->vf1(((&this->mc)[0]));
    auto t2 = this->m10;
    apArg2->vf1(t2);
    apArg2->vf1((&this->m14)[0]);
    apArg2->vf1(this->m18);
    apArg2->vf1(this->m1c);
    apArg2->vf1(this->m20);
    if ((this->m0 * this->m0) != 0)
    {
        int32_t r14;
        r14 = 0;
        unsigned __int64 r15 = (unsigned int)(this->m0 * this->m0);
        void* rbp;
        do
        {
            rbp = (&this->m28)[0];
            uint32_t esi;
            esi = (*(int32_t*)(0x10u + ((uint8_t*)rbp) + r14));
            auto t1 = (uint8_t*)rbp;
            apArg2->vf4((*(int*)(t1 + r14 + 0x10)));
            if (esi)
            {
                unsigned __int64 rsi;
                uint64_t rbx = 0;
                rsi = (unsigned int)esi;
                do
                {
                    apArg2->vf6((*(uint16_t*)((uint8_t*)(*(void**)((uint8_t*)rbp + r14)) + rbx)));
                    rbx = rbx + 0x2;
                    rsi = rsi - 1;
                } while (0 != (rsi));
            }
            r14 = 0x18 + r14;
            r15 = r15 - 1u;
        } while (0 != (r15));
    }
}
}   // namespace f4m_14250caf0

// @f4 0x14250ded0
// BSTArray<unsigned short,BSTArrayHeapAllocator>::`vector deleting destructor'
namespace f4m_14250dee0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, void* state);
void BSTArrayBase_dtor(void* allocator);
void BSTArrayHeapAllocator_dtor(void* array);

struct Element_14250dee0 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ArrayHeader_14250dee0
{
    int32_t count;              
    int32_t unk04;              
};

void* BSTArray_vector_deleting_destructor(Element_14250dee0* elements, uint32_t flags)
{
    if ((flags & 2) != 0)
    {
        int32_t count = ((ArrayHeader_14250dee0*)elements)[-1].count;
        Element_14250dee0* element = elements + count;
        ArrayHeader_14250dee0* header = &((ArrayHeader_14250dee0*)elements)[-1];
        while (--count >= 0)
        {
            --element;
            if (element->data != 0)
            {
                element->Deallocate();
                element->size = 0;
            }
            BSTArrayBase_dtor(&element->size);
            BSTArrayHeapAllocator_dtor(element);
        }
        if ((flags & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(header, false);
        }
        return header;
    }
    Element_14250dee0* element = elements;
    if (element->data != 0)
    {
        element->Deallocate();
        element->size = 0;
    }
    BSTArrayBase_dtor(&element->size);
    BSTArrayHeapAllocator_dtor(element);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(element, false);
    }
    return element;
}
}   // namespace f4m_14250dee0

// @f4 0x14250e060
// `anonymous namespace'::AddTriangleArray   bsnavmeshgrid.cpp:191
namespace f4m_14250e070 {
// A grid cell; the grid stores them 0x18 bytes apart.  src: reasoned name
struct Cell
{
    char pad0[0x18];
};

// The lookup grid: its width and the cell block.  src: reasoned name
struct Grid
{
    int m_iWidth;      // +0x00
    char pad04[0x24];
    Cell* m_pCells;    // +0x28
};

// The list of cells reached so far.  src: reasoned name
struct CellList
{
    BSTArrayHeapAllocator m_allocator;  // +0x00
    BSTArrayBase m_base;                // +0x10
};

// Records the cell at (x, y) in the list, if the coordinates are inside the grid.
// src: reasoned name
void AddTriangleArray_f(CellList* self, Grid* grid, int x, int y)
{
    if (x < 0)
        return;
    int width = grid->m_iWidth;
    if (x >= width)
        return;
    if (y < 0)
        return;
    if (y >= width)
        return;

    unsigned int cellIndex = (unsigned int)(y * width + x);
    Cell* cell = &grid->m_pCells[cellIndex];

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&self->m_allocator);
    uint32_t index = self->m_base.AddUninitialized(allocator, self->m_allocator.capacity, sizeof(Cell*));
    Cell** slot = &((Cell**)self->m_allocator.data)[index];
    if (slot)
        *slot = cell;
}
}   // namespace f4m_14250e070
