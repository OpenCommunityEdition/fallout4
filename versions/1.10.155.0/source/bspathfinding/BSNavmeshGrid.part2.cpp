#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <xmmintrin.h>

// @f4 0x14250c960
// BSNavmeshGrid::SetBoundingExtents   bsnavmeshgrid.cpp:258
namespace f4m_14250c970 {
extern const float DAT_142c48d60;
extern const __m128 DAT_142c48f30;
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw(); // Q14:
extern void BSTArrayBase_ctor(BSTArrayBase* array) throw(); // Q14:

struct GridCell {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase arrayBase;

    GridCell()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }

    ~GridCell()
    {
    }

    static void* operator new[](size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

class BSNavmeshGrid {
public:
    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    GridCell* GridData;

    void SetBoundingExtents(const NiPoint3& aMin, const NiPoint3& aMax, unsigned int aiNumTriangles);
};

// src: PC_PDB_2019 0x14250c970
void BSNavmeshGrid::SetBoundingExtents(const NiPoint3& aMin, const NiPoint3& aMax, unsigned int aiNumTriangles)
{
    GridBoundsMin.x = aMin.x;
    GridBoundsMin.y = aMin.y;
    GridBoundsMin.z = aMin.z;
    GridBoundsMax.x = aMax.x;
    __m128 maxX = _mm_load_ss(&GridBoundsMax.x);
    GridBoundsMax.y = aMax.y;
    __m128 maxY = _mm_load_ss(&GridBoundsMax.y);
    GridBoundsMax.z = aMax.z;
    __m128 extentX = _mm_sub_ss(maxX, _mm_load_ss(&GridBoundsMin.x));
    __m128 extentY = _mm_sub_ss(maxY, _mm_load_ss(&GridBoundsMin.y));

    if (aiNumTriangles <= 0x10) {
        iGridSize = 1;
    } else {
        unsigned int gridSize = aiNumTriangles / 0x32 + 2;
        iGridSize = gridSize;
        if (gridSize > 0xC) {
            iGridSize = 12;
        } else {
            unsigned int& gridSizeRef = iGridSize;
            if (gridSize < 2)
                gridSizeRef = 2;
        }
    }

    float scaleValue = DAT_142c48d60 / (float)iGridSize;
    uint64_t cellCount = iGridSize * iGridSize;
    float columnProduct = _mm_cvtss_f32(extentX) * scaleValue;
    float rowProduct = _mm_cvtss_f32(extentY) * scaleValue;
    fColumnSectionLen = columnProduct < 0.0f ? -columnProduct : columnProduct;
    fRowSectionLen = rowProduct < 0.0f ? -rowProduct : rowProduct;

    GridData = new GridCell[cellCount];
}
}   // namespace f4m_14250c970

// @f4 0x14250cc20
// BSNavmeshGrid::Read   bsnavmeshgrid.cpp:323
namespace f4m_14250cc30 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;

    void BSTArrayBase_ctor(BSTArrayBase* self);
    void BSTArrayBase_dtor(BSTArrayBase* self);
    void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
    void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self);
}

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t a_size, unsigned int a_alignment, bool a_alignmentRequired);
    void Deallocate(void* a_mem, bool a_alignmentRequired);

protected:
    static void UpdateInitState(char* a_buffer, unsigned int* a_initFence);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray() {
        if (data != nullptr) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<BSTArrayBase*>(&size));
        BSTArrayHeapAllocator_dtor(this);
    }

    void* operator new[](size_t a_size) {
        return MemoryManager::GetSingleton()->Allocate(a_size, 0, false);
    }

    void operator delete[](void* a_ptr) {
        MemoryManager::GetSingleton()->Deallocate(a_ptr, false);
    }

    bool SetSize(unsigned int a_size);

    T& operator[](unsigned int a_index) {
        return static_cast<T*>(data)[a_index];
    }
};

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool DoReadFloat(float& arValue) = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual bool DoReadUInt32(unsigned int& arValue) = 0;
    virtual void Unk05() = 0;
    virtual bool DoReadUInt16(unsigned short& arValue) = 0;
};

struct BSNavmeshGrid {
    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;

    void Read(BSPathingStreamRead& arStream);
};

// src: PC_PDB_2019 0x14250cc30
void BSNavmeshGrid::Read(BSPathingStreamRead& arStream) {
    arStream.DoReadUInt32(iGridSize);
    arStream.DoReadFloat(fColumnSectionLen);
    arStream.DoReadFloat(fRowSectionLen);
    arStream.DoReadFloat(GridBoundsMin.x);
    arStream.DoReadFloat(GridBoundsMin.y);
    arStream.DoReadFloat(GridBoundsMin.z);
    arStream.DoReadFloat(GridBoundsMax.x);
    arStream.DoReadFloat(GridBoundsMax.y);
    arStream.DoReadFloat(GridBoundsMax.z);

    delete[] GridData;

    if (iGridSize == 0) {
        GridData = nullptr;
        return;
    }

    unsigned int uiGridCells = iGridSize * iGridSize;
    GridData = new BSTArray<unsigned short, BSTArrayHeapAllocator>[uiGridCells];

    for (unsigned int i = 0; i < uiGridCells; ++i) {
        BSTArray<unsigned short, BSTArrayHeapAllocator>& rCell = GridData[i];
        unsigned int uiCount;
        arStream.DoReadUInt32(uiCount);
        rCell.SetSize(uiCount);
        for (unsigned int j = 0; j < uiCount; ++j) {
            arStream.DoReadUInt16(rCell[j]);
        }
    }
}
}   // namespace f4m_14250cc30

// @f4 0x14250ce70
// BSNavmeshGrid::CopyTo   bsnavmeshgrid.cpp:358
namespace f4m_14250ce80 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

// One cell's list.
class CellList_14250ce80 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    CellList_14250ce80() throw() {}
    ~CellList_14250ce80() throw();

    void BSTArray_CopyTo(CellList_14250ce80* target) const;   // copies this list into target

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete[](void* memory);
};

// A square grid of lists.
class Grid_14250ce80
{
public:
    void BSNavmeshGrid_Clear();                               // releases the cells
    void BSNavmeshGrid_CopyTo(Grid_14250ce80* target) const;

    struct Settings
    {
        uint32_t dimension;     // 0x00
        uint32_t values[8];     // 0x04
    };

    Settings settings;          // 0x00
    uint32_t pad24;
    CellList_14250ce80* cells;  // 0x28
};

// Copies this grid, settings and every cell list, into target.
void Grid_14250ce80::BSNavmeshGrid_CopyTo(Grid_14250ce80* target) const
{
    target->BSNavmeshGrid_Clear();
    target->settings = settings;
    uint32_t count = target->settings.dimension * target->settings.dimension;
    target->cells = new CellList_14250ce80[count];
    for (uint32_t i = 0; i < count; ++i)
        cells[i].BSTArray_CopyTo(&target->cells[i]);
}
}   // namespace f4m_14250ce80
