#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <atomic>
#include <string.h>
#include <math.h>
#include <cstdint>
#include <cstring>
#include <stddef.h>
#include <cstddef>

// @f4 0x14236f040
// Scaleform::Alg::InsertionSortSliced<Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::IntersectionType,4,4>,bool (__cdecl*)(Scaleform::Render::Tessellator::IntersectionType const &,Scalefo   sf_alg.h:446
namespace f4m_14236f050 {
// src: PC_PDB_2019 0x14236f050 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (class)
        class Tessellator
        {
        public:
            // src: PDB 1.10.155 (members)
            struct IntersectionType
            {
                unsigned pos1;
                unsigned pos2;
                float y;
            };
        };

        // src: PDB 1.10.155 (members, the page enumerators, operator[] and its parameter): an array kept in pages of
        // 1 << PageShift elements
        template <class Element, unsigned PageBits, unsigned PoolStep>
        class ArrayPaged
        {
        public:
            enum PageScale_e
            {
                PageShift = PageBits,
                PageSize = 1 << PageShift,
                PageMask = PageSize - 1
            };

            Element& operator[](unsigned __int64 i) { return Pages[i >> PageShift][i & PageMask]; }
            const Element& operator[](unsigned __int64 i) const { return Pages[i >> PageShift][i & PageMask]; }

        private:
            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            Element** Pages;
        };
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (function name and parameters)
        template <class Element>
        inline void Swap(Element& a, Element& b)
        {
            Element held(a);
            a = b;
            b = held;
        }

        template <class Sequence, class Ordering>
        void InsertionSortSliced(Sequence& arr, unsigned __int64 start, unsigned __int64 end, Ordering less);

        // Sorts the elements start .. end - 1 of arr (end is exclusive) by insertion: each element in turn is swapped
        // down while less says it goes before its neighbour.
        template <>
        void InsertionSortSliced<Render::ArrayPaged<Render::Tessellator::IntersectionType, 4, 4>,
                                 bool (*)(const Render::Tessellator::IntersectionType&,
                                          const Render::Tessellator::IntersectionType&)>(
            Render::ArrayPaged<Render::Tessellator::IntersectionType, 4, 4>& arr, unsigned __int64 start,
            unsigned __int64 end,
            bool (*less)(const Render::Tessellator::IntersectionType&, const Render::Tessellator::IntersectionType&))
        {
            unsigned __int64 compared = start;
            unsigned __int64 inserted = compared + 1;

            for (; inserted < end; compared = inserted, inserted++)
            {
                for (; less(arr[compared + 1], arr[compared]); compared--)
                {
                    Swap(arr[compared + 1], arr[compared]);
                    if (compared <= start)
                    {
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14236f050

// @f4 0x14236f220
// Scaleform::Alg::LowerBound<Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::OuterEdgeType,4,16>,Scaleform::Render::Tessellator::OuterEdgeType,bool (__cdecl*)(Scaleform::Render::Tessellato   sf_alg.h:564
namespace f4m_14236f230 {
void Scaleform_Alg_LowerBoundSliced(void* apThis, int aiA, void* apB, void* apC, void* apD);

void Scaleform_Alg_LowerBound(void** apThis, void* apA, void* apB)
{
	Scaleform_Alg_LowerBoundSliced(apThis, 0, apThis[1], apA, apB);
}
}   // namespace f4m_14236f230

// @f4 0x14236f240
// Scaleform::Alg::LowerBound<Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType,4,16>,unsigned int,bool (__cdecl*)(Scaleform::Render::Tessellator::StrokerEdgeType const &,unsi   sf_alg.h:564
namespace f4m_14236f250 {
void Scaleform_Alg_LowerBoundSliced_2(void* apThis, int aiA, void* apB, void* apC, void* apD);

void Scaleform_Alg_LowerBound_2(void** apThis, void* apA, void* apB)
{
	Scaleform_Alg_LowerBoundSliced_2(apThis, 0, apThis[1], apA, apB);
}
}   // namespace f4m_14236f250

// @f4 0x14236f260
// Scaleform::Alg::LowerBound<Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType,4,16>,Scaleform::Render::Tessellator::StrokerEdgeType,bool (__cdecl*)(Scaleform::Render::Tessel   sf_alg.h:564
namespace f4m_14236f270 {
void Scaleform_Alg_LowerBoundSliced_3(void* apThis, int aiA, void* apB, void* apC, void* apD);

void Scaleform_Alg_LowerBound_3(void** apThis, void* apA, void* apB)
{
	Scaleform_Alg_LowerBoundSliced_3(apThis, 0, apThis[1], apA, apB);
}
}   // namespace f4m_14236f270

// @f4 0x14236f280
// Scaleform::Alg::LowerBoundSliced<Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::OuterEdgeType,4,16>,Scaleform::Render::Tessellator::OuterEdgeType,bool (__cdecl*)(Scaleform::Render::Tess   sf_alg.h:515
namespace f4m_14236f290 {
struct Elem16 {
    uint64_t a;
    uint64_t b;
};

struct Deque16 {
    char pad[0x20];
    Elem16** map;

    Elem16* At(int64_t i) { return &map[(uint64_t)i >> 4][i & 0xf]; }
};

typedef bool (*Pred16)(const Elem16*, const void*);

int64_t Scaleform_Alg_LowerBoundSliced(Deque16* d, int64_t first, int64_t last, const void* value, Pred16 pred)
{
    int64_t count = last - first;
    while (count > 0) {
        int64_t half = count >> 1;
        int64_t mid = first + half;
        if (pred(d->At(mid), value)) {
            first = mid + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_14236f290

// @f4 0x14236f330
// Scaleform::Alg::LowerBoundSliced<Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType,4,16>,unsigned int,bool (__cdecl*)(Scaleform::Render::Tessellator::StrokerEdgeType const    sf_alg.h:515
namespace f4m_14236f340 {
typedef bool (*CompareFn_14236f340)(void* item, int key);

struct Container_14236f340
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void*** buckets;   
};

int64_t Scaleform_Alg_LowerBoundSliced_2(Container_14236f340* self, int64_t low, int64_t high, int* key, CompareFn_14236f340 compare)
{
    int64_t count = high - low;
    int64_t index = low;

    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t mid = half + index;

        void*** bucket = self->buckets;
        void* item = &bucket[(uint64_t)mid >> 4][mid & 0xf];

        if (compare(item, *key))
        {
            index = mid + 1;
            count = count - half - 1;
        }
        else
        {
            count = half;
        }
    }

    return index;
}
}   // namespace f4m_14236f340

// @f4 0x14236f3e0
// Scaleform::Alg::LowerBoundSliced<Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType,4,16>,Scaleform::Render::Tessellator::StrokerEdgeType,bool (__cdecl*)(Scaleform::Render::   sf_alg.h:515
namespace f4m_14236f3f0 {
struct SearchContainer_14236f3f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void*** blocks;   
};

typedef bool (*SearchPredicate_14236f3f0)(void* element, void* context);

int64_t Scaleform_Alg_LowerBoundSliced_3(SearchContainer_14236f3f0* container, int64_t low, int64_t high, void* context, SearchPredicate_14236f3f0 predicate)
{
    int64_t count = high - low;
    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t mid = half + low;
        void** block = container->blocks[(uint64_t)mid >> 4];
        void* element = &block[mid & 0xf];
        if (predicate(element, context))
        {
            low = mid + 1;
            count = count - half - 1;
        }
        else
        {
            count = half;
        }
    }
    return low;
}
}   // namespace f4m_14236f3f0

// @f4 0x14236f5f0
// Scaleform::Alg::QuickSort<Scaleform::Render::ArrayPaged<unsigned int,4,16>,Scaleform::Render::Tessellator::CmpScanbeams>   sf_alg.h:401
namespace f4m_14236f600 {
// Sorts a paged array of unsigned indices by handing the full range to the sliced quicksort.
// Scaleform::Alg::QuickSort<Scaleform::Render::ArrayPaged<unsigned int,4,16>,Scaleform::Render::Tessellator::CmpScanbeams>  // src: PDB 1.10.155

// Scaleform::Render::ArrayPaged<unsigned int,4,16>  // src: PDB 1.10.155
struct ArrayPaged
{
    void* data;
    uint64_t Size;   // 0x08
};

// Scaleform::Render::Tessellator::CmpScanbeams  // src: PDB 1.10.155
struct CmpScanbeams
{
    uint64_t context;   // 0x00
};

void Scaleform_Alg_QuickSortSliced(ArrayPaged* arr, int32_t first, uint64_t count, CmpScanbeams less);

void Scaleform_Alg_QuickSort(ArrayPaged* arr, CmpScanbeams less)
{
    Scaleform_Alg_QuickSortSliced(arr, 0, arr->Size, less);
}
}   // namespace f4m_14236f600

// @f4 0x14236f650
// Scaleform::Alg::QuickSort<Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType,4,16>::ArrayAdaptor,Scaleform::Render::Tessellator::CmpVer1>   sf_alg.h:401
namespace f4m_14236f660 {
// The value forwarded to the callee; passed by value.
struct Arg
{
    void* value;
};

extern "C" void Scaleform_Alg_QuickSortSliced_2(void* self, int32_t mode, void* value, Arg arg);

// Forwards the stored value with a zero mode selector.
extern "C" void Scaleform_Alg_QuickSort_2(void* self, Arg arg)
{
    Scaleform_Alg_QuickSortSliced_2(self, 0, *(void**)self, arg);
}
}   // namespace f4m_14236f660

// @f4 0x142371ef0
// Scaleform::Render::ArrayPaged<unsigned int,3,4>::operator[]   render_containers.h:230
namespace f4m_142371f00 {
// Scaleform::Render::ArrayPaged<unsigned int,3,4>::operator[]  // src: PDB 1.10.155
struct LinearHeap;

struct ArrayPagedUInt
{
    LinearHeap* pHeap;           // src: PDB 1.10.155
    unsigned __int64 Size;       // src: PDB 1.10.155
    unsigned __int64 NumPages;   // src: PDB 1.10.155
    unsigned __int64 MaxPages;   // src: PDB 1.10.155
    unsigned int** Pages;        // src: PDB 1.10.155
};

unsigned int* Render_ArrayPaged_op_at(ArrayPagedUInt* self, unsigned __int64 i)
{
    return &self->Pages[i >> 3][i & 7];
}
}   // namespace f4m_142371f00

// @f4 0x142371f10
// Scaleform::Render::ArrayPaged<unsigned int,4,16>::operator[]   render_containers.h:230
namespace f4m_142371f20 {
// One 4-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x4];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_2(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_2(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142371f20

// @f4 0x142371f30
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType *,4,8>::operator[]   render_containers.h:230
namespace f4m_142371f40 {
struct Object
{
    uint8_t unknown000[0x20];
    uint64_t** unknown020;
};

uint64_t* Render_ArrayPaged_op_at_3(Object* object, uint64_t index)
{
    return &object->unknown020[index >> 4][index & 0xf];
}
}   // namespace f4m_142371f40

// @f4 0x142371f50
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType *,4,8>::operator[]   render_containers.h:225
namespace f4m_142371f60 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_4(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_4(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142371f60

// @f4 0x142371f70
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *,4,2>::operator[]   render_containers.h:230
namespace f4m_142371f80 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_5(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_5(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142371f80

// @f4 0x142371f90
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *,4,8>::operator[]   render_containers.h:225
namespace f4m_142371fa0 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_6(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_6(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142371fa0

// @f4 0x142371fb0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::BaseLineType,4,4>::operator[]   render_containers.h:230
namespace f4m_142371fc0 {
extern "C" uint64_t Render_ArrayPaged_op_at_7(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
    
    uint64_t array_idx = rdx >> 4;
    uint32_t element_offset = static_cast<uint32_t>(rdx & 0xF);
    
    uint64_t base_val = array[array_idx];
    
    return base_val + (static_cast<uint64_t>(element_offset) * 0x1C);
}
}   // namespace f4m_142371fc0

// @f4 0x142371fd0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::EdgeType,4,16>::operator[]   render_containers.h:230
namespace f4m_142371fe0 {
struct PagedArray_142371fe0
{
    char pad00[0x20];
    void*** pages;              // 0x20: 16 slots per page
};

// Address of the slot at the index (16 slots per page).
void** Render_ArrayPaged_op_at_8(PagedArray_142371fe0* array, uint64_t index)
{
    return &array->pages[index >> 4][index & 15];
}
}   // namespace f4m_142371fe0

// @f4 0x142371ff0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::InnerQuadType,4,16>::operator[]   render_containers.h:230
namespace f4m_142372000 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x20];
    Entry** blocks;
};

Entry* Render_ArrayPaged_op_at_9(Object* object, uint64_t index)
{
    Entry* block = object->blocks[index >> 4];
    return &block[index & 0xf];
}
}   // namespace f4m_142372000

// @f4 0x142372010
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::IntersectionType,4,4>::operator[]   render_containers.h:230
namespace f4m_142372020 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_10(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_10(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372020

// @f4 0x142372030
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType,4,16>::operator[]   render_containers.h:230
namespace f4m_142372040 {
extern "C" uint64_t Render_ArrayPaged_op_at_11(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) * 0x2C);
}
}   // namespace f4m_142372040

// @f4 0x142372050
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType,4,16>::operator[]   render_containers.h:230
namespace f4m_142372060 {
// src: PDB 1.10.155
struct MonoVertexType {};

// src: PDB 1.10.155
class ArrayPaged_MonoVertexType_4_16
{
public:
    char pad[0x20];
    uint64_t* Pages;
};

MonoVertexType* Render_ArrayPaged_op_at_12(ArrayPaged_MonoVertexType_4_16* thisPtr, uint64_t idx)
{
    uint64_t* pages = thisPtr->Pages;
    uint64_t pageIdx = idx >> 4;
    uint64_t off = idx & 0xF;
    uint64_t pageBase = pages[pageIdx];
    return (MonoVertexType*)(pageBase + (off << 4));
}
}   // namespace f4m_142372060

// @f4 0x142372070
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType,4,16>::operator[]   render_containers.h:225
namespace f4m_142372080 {
extern "C" uint64_t Render_ArrayPaged_op_at_13(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_142372080

// @f4 0x142372090
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonotoneType,4,16>::operator[]   render_containers.h:230
namespace f4m_1423720a0 {
extern "C" uint64_t Render_ArrayPaged_op_at_14(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
    
    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    
    uint64_t base_val = array[array_idx];
    
    return base_val + (static_cast<uint64_t>(offset_bits) << 5);
}
}   // namespace f4m_1423720a0

// @f4 0x1423720b0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::OuterEdgeType,4,16>::operator[]   render_containers.h:230
namespace f4m_1423720c0 {
extern "C" uint64_t Render_ArrayPaged_op_at_15(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_1423720c0

// @f4 0x1423720d0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::OuterEdgeType,4,16>::operator[]   render_containers.h:225
namespace f4m_1423720e0 {
extern "C" uint64_t Render_ArrayPaged_op_at_16(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_1423720e0

// @f4 0x1423720f0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PathType,4,4>::operator[]   render_containers.h:230
namespace f4m_142372100 {
extern "C" uint64_t Render_ArrayPaged_op_at_17(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_142372100

// @f4 0x142372110
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PendingEndType,4,4>::operator[]   render_containers.h:230
namespace f4m_142372120 {
extern "C" uint64_t Render_ArrayPaged_op_at_18(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_142372120

// @f4 0x142372130
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::ScanChainType,4,8>::operator[]   render_containers.h:230
namespace f4m_142372140 {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_19(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_19(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372140

// @f4 0x142372150
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::ScanChainType,4,8>::operator[]   render_containers.h:225
namespace f4m_142372160 {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_20(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_20(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372160

// @f4 0x142372170
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType,4,16>::operator[]   render_containers.h:230
namespace f4m_142372180 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_21(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_21(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372180

// @f4 0x142372190
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType,4,16>::operator[]   render_containers.h:225
namespace f4m_1423721a0 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_22(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_22(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_1423721a0

// @f4 0x1423721b0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StarVertexType,4,16>::operator[]   render_containers.h:230
namespace f4m_1423721c0 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_23(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_23(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_1423721c0

// @f4 0x1423721d0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType,4,16>::operator[]   render_containers.h:230
namespace f4m_1423721e0 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_24(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_24(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_1423721e0

// @f4 0x1423721f0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType,4,16>::operator[]   render_containers.h:225
namespace f4m_142372200 {
// One 8-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x8];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_25(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_25(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372200

// @f4 0x142372210
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessMesh,4,4>::operator[]   render_containers.h:230
namespace f4m_142372220 {
extern "C" uint64_t Render_ArrayPaged_op_at_26(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
    
    uint64_t array_idx = rdx >> 4;
    uint32_t element_offset = static_cast<uint32_t>(rdx & 0xF);
    
    uint64_t base_val = array[array_idx];
    
    return base_val + (static_cast<uint64_t>(element_offset) * 0x1C);
}
}   // namespace f4m_142372220

// @f4 0x142372230
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessMesh,4,4>::operator[]   render_containers.h:225
namespace f4m_142372240 {
extern "C" uint64_t Render_ArrayPaged_op_at_27(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
    
    uint64_t array_idx = rdx >> 4;
    uint32_t element_offset = static_cast<uint32_t>(rdx & 0xF);
    
    uint64_t base_val = array[array_idx];
    
    return base_val + (static_cast<uint64_t>(element_offset) * 0x1C);
}
}   // namespace f4m_142372240

// @f4 0x142372250
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessVertex,4,16>::operator[]   render_containers.h:230
namespace f4m_142372260 {
// src: REASONED splits the index into a block number and the entry within that block.
const uint32_t* GetPagedDwordEntryAt20Shift4Stride14(const uint32_t* const* const* fields, size_t index) {
    return fields[4][index >> 4] + (index & 0xf) * 5;
}
}   // namespace f4m_142372260

// @f4 0x142372270
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessVertex,4,16>::operator[]   render_containers.h:225
namespace f4m_142372280 {
// src: REASONED splits the index into a block number and the entry within that block.
const uint32_t* GetPagedDwordEntryAt20Shift4Stride14_142372280(const uint32_t* const* const* fields, size_t index) {
    return fields[4][index >> 4] + (index & 0xf) * 5;
}
}   // namespace f4m_142372280

// @f4 0x142372290
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::TmpEdgeAAType,3,4>::operator[]   render_containers.h:230
namespace f4m_1423722a0 {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 8, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Render_ArrayPaged_op_at_28(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Render_ArrayPaged_op_at_28(uint64_t index) const
{
    return &pages[index >> 3][index & 7];
}
}   // namespace f4m_1423722a0

// @f4 0x1423722b0
// Scaleform::Render::ArrayUnsafe<int>::operator[]   render_containers.h:536
namespace f4m_1423722c0 {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun_1423722c0
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* Render_ArrayUnsafe_op_at(unsigned __int64 a_index);
};

struct UIntRun_1423722d0
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* Render_ArrayUnsafe_op_at_2(unsigned __int64 a_index);
};

struct FloatRun_1423722e0
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* Render_ArrayUnsafe_op_at_3(unsigned __int64 a_index);
};

struct PointerRun_1423722f0
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** Render_ArrayUnsafe_op_at_4(unsigned __int64 a_index);
};

// Address of element a_index.
int* IntRun_1423722c0::Render_ArrayUnsafe_op_at(unsigned __int64 a_index)
{
	return &m_data[a_index];
}
}   // namespace f4m_1423722c0

// @f4 0x1423722c0
// Scaleform::Render::ArrayUnsafe<int>::operator[]   render_containers.h:535
namespace f4m_1423722d0 {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun_1423722c0
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* Render_ArrayUnsafe_op_at(unsigned __int64 a_index);
};

struct UIntRun_1423722d0
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* Render_ArrayUnsafe_op_at_2(unsigned __int64 a_index);
};

struct FloatRun_1423722e0
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* Render_ArrayUnsafe_op_at_3(unsigned __int64 a_index);
};

struct PointerRun_1423722f0
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** Render_ArrayUnsafe_op_at_4(unsigned __int64 a_index);
};

// Address of element a_index.
unsigned int* UIntRun_1423722d0::Render_ArrayUnsafe_op_at_2(unsigned __int64 a_index)
{
	return &m_data[a_index];
}
}   // namespace f4m_1423722d0

// @f4 0x1423722d0
// Scaleform::Render::ArrayUnsafe<unsigned long>::operator[]   render_containers.h:536
namespace f4m_1423722e0 {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun_1423722c0
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* Render_ArrayUnsafe_op_at(unsigned __int64 a_index);
};

struct UIntRun_1423722d0
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* Render_ArrayUnsafe_op_at_2(unsigned __int64 a_index);
};

struct FloatRun_1423722e0
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* Render_ArrayUnsafe_op_at_3(unsigned __int64 a_index);
};

struct PointerRun_1423722f0
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** Render_ArrayUnsafe_op_at_4(unsigned __int64 a_index);
};

// Address of element a_index.
float* FloatRun_1423722e0::Render_ArrayUnsafe_op_at_3(unsigned __int64 a_index)
{
	return &m_data[a_index];
}
}   // namespace f4m_1423722e0

// @f4 0x1423722e0
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::Tessellator::MonoChainType *>::operator[]   render_containers.h:536
namespace f4m_1423722f0 {
// Four runs in this unit, each with its data pointer at +0x10, indexed by a pointer-sized element number.
struct IntRun_1423722c0
{
	void* unk00;
	void* unk08;
	int* m_data;  // 10

	int* Render_ArrayUnsafe_op_at(unsigned __int64 a_index);
};

struct UIntRun_1423722d0
{
	void* unk00;
	void* unk08;
	unsigned int* m_data;  // 10

	unsigned int* Render_ArrayUnsafe_op_at_2(unsigned __int64 a_index);
};

struct FloatRun_1423722e0
{
	void* unk00;
	void* unk08;
	float* m_data;  // 10

	float* Render_ArrayUnsafe_op_at_3(unsigned __int64 a_index);
};

struct PointerRun_1423722f0
{
	void* unk00;
	void* unk08;
	void** m_data;  // 10

	void** Render_ArrayUnsafe_op_at_4(unsigned __int64 a_index);
};

// Address of element a_index.
void** PointerRun_1423722f0::Render_ArrayUnsafe_op_at_4(unsigned __int64 a_index)
{
	return &m_data[a_index];
}
}   // namespace f4m_1423722f0

// @f4 0x1423722f0
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::Tessellator::EdgeAAType>::operator[]   render_containers.h:536
namespace f4m_142372300 {
// A 24-byte element.
struct Element24_142372300
{
	void* unk00;
	void* unk08;
	void* unk10;
};

// An object whose array of 24-byte elements starts at the pointer held at +0x10.
struct ElementArrayOwner_142372300
{
	void* unk00;
	void* unk08;
	Element24_142372300* m_elements;  // 10

	Element24_142372300* Render_ArrayUnsafe_op_at_5(unsigned __int64 a_index);
};

// Returns the address of element a_index.
Element24_142372300* ElementArrayOwner_142372300::Render_ArrayUnsafe_op_at_5(unsigned __int64 a_index)
{
	return &m_elements[a_index];
}
}   // namespace f4m_142372300

// @f4 0x142372300
// Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType,4,16>::ArrayAdaptor::operator[]   render_containers.h:325
namespace f4m_142372310 {
// One 24-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0x18];
};

// Entries stored in pages of 16, the page table at +0x8.  src: reasoned name
struct PagedArray {
    char unknown000[0x8];
    Entry** pages;

    Entry* ArrayJagged_ArrayAdaptor_op_at(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::ArrayJagged_ArrayAdaptor_op_at(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142372310

// @f4 0x1423723f0
// Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType,4,16>::AddArray   render_containers.h:346
namespace f4m_142372400 {
// Render_ArrayJagged_AddArray: appends a zeroed 32-byte element to an arena-backed vector, doubling its
// capacity (starting at 16) when full, and returns the new element.

struct ArenaElement
{
    void* a;
    void* b;
    void* c;
    void* d;
};

struct Arena;

void* Render_LinearHeap_Alloc(Arena* a_arena, unsigned long long a_bytes);

struct ArenaVector
{
    ArenaElement* Render_ArrayJagged_AddArray();

    Arena* arena;
    ArenaElement* data;
    unsigned long long size;
    unsigned long long capacity;
};

ArenaElement* ArenaVector::Render_ArrayJagged_AddArray()
{
    if (size >= capacity) {
        if (size) {
            ArenaElement* grown = static_cast<ArenaElement*>(Render_LinearHeap_Alloc(arena, capacity * 64));
            memcpy(grown, data, size * 32);
            data = grown;
            capacity = capacity * 2;
        } else {
            capacity = 16;
            data = static_cast<ArenaElement*>(Render_LinearHeap_Alloc(arena, 0x200));
        }
    }
    ArenaElement* e = data + size;
    e->a = 0;
    e->b = 0;
    e->c = 0;
    e->d = 0;
    ++size;
    return e;
}
}   // namespace f4m_142372400

// @f4 0x142373210
// Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType,4,16>::GetSize   render_containers.h:376
namespace f4m_142373220 {
// A 32-byte element whose first member is a pointer.
struct Element32_142373220
{
	void* m_value;  // 00
	void* unk08;
	void* unk10;
	void* unk18;
};

// An object whose array of 32-byte elements starts at the pointer held at +8.
struct Element32Owner_142373220
{
	void* unk00;
	Element32_142373220* m_elements;  // 08

	void* Render_ArrayJagged_GetSize(unsigned __int64 a_index);
};

// Returns the first member of element a_index.
void* Element32Owner_142373220::Render_ArrayJagged_GetSize(unsigned __int64 a_index)
{
	return m_elements[a_index].m_value;
}
}   // namespace f4m_142373220

// @f4 0x142373220
// Scaleform::Render::ArrayPaged<unsigned int,3,4>::GetSize   render_containers.h:220
namespace f4m_142373230 {
struct Getter142373230 {
    void* f00;
    void* value08;
};

void* Render_ArrayPaged_GetSize(Getter142373230* self) {
    return self->value08;
}
}   // namespace f4m_142373230

// @f4 0x142373230
// Scaleform::Render::ArrayPaged<unsigned int,4,16>::GetSize   render_containers.h:220
namespace f4m_142373240 {
// Object accessor: returns the pointer held at offset 8.
class Unk142373240 {
public:
    void* unk00;
    void* unk08;
    void* Render_ArrayPaged_GetSize_2();
};

void* Unk142373240::Render_ArrayPaged_GetSize_2() {
    return unk08;
}
}   // namespace f4m_142373240

// @f4 0x142373240
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType *,4,8>::GetSize   render_containers.h:220
namespace f4m_142373250 {
// Render_ArrayPaged_GetSize_3 (0x142373250): returns the 8-byte member at offset 0x8.
// The class is not yet in include/ (owner unknown), so a stand-in class carries the
// layout; only the member's offset matters for this getter.  src: reasoned name
struct F4Block142373250 {
    void* unk00;  // offset 0x0
    void* unk08;  // offset 0x8

    void* Render_ArrayPaged_GetSize_3();
};

void* F4Block142373250::Render_ArrayPaged_GetSize_3() {
    return unk08;
}
}   // namespace f4m_142373250

// @f4 0x142373250
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *,4,2>::GetSize   render_containers.h:220
namespace f4m_142373260 {
struct Getter142373260 {
    void* f00;
    void* value08;
};

void* Render_ArrayPaged_GetSize_4(Getter142373260* self) {
    return self->value08;
}
}   // namespace f4m_142373260

// @f4 0x142373260
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *,4,8>::GetSize   render_containers.h:220
namespace f4m_142373270 {
struct ObjectWithPointer8 {
  void *unk00;
  void *pointer8;
};

void *Render_ArrayPaged_GetSize_5(ObjectWithPointer8 *object) { return object->pointer8; }
}   // namespace f4m_142373270

// @f4 0x142373270
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::EdgeType,4,16>::GetSize   render_containers.h:220
namespace f4m_142373280 {
struct Getter142373280 {
    void* f00;
    void* value08;
};

void* Render_ArrayPaged_GetSize_6(Getter142373280* self) {
    return self->value08;
}
}   // namespace f4m_142373280

// @f4 0x142373280
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::InnerQuadType,4,16>::GetSize   render_containers.h:220
namespace f4m_142373290 {
struct Getter142373290 {
    void* f00;
    void* value08;
};

void* Render_ArrayPaged_GetSize_7(Getter142373290* self) {
    return self->value08;
}
}   // namespace f4m_142373290

// @f4 0x142373290
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::IntersectionType,4,4>::GetSize   render_containers.h:220
namespace f4m_1423732a0 {
struct Getter1423732a0 {
    void* f00;
    void* value08;
};

void* Render_ArrayPaged_GetSize_8(Getter1423732a0* self) {
    return self->value08;
}
}   // namespace f4m_1423732a0

// @f4 0x1423732a0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType,4,16>::GetSize   render_containers.h:220
namespace f4m_1423732b0 {
struct Getter1423732b0 {
    void* f00;
    void* value08;
};

void* Render_ArrayPaged_GetSize_9(Getter1423732b0* self) {
    return self->value08;
}
}   // namespace f4m_1423732b0

// @f4 0x1423732b0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType,4,16>::GetSize   render_containers.h:220
namespace f4m_1423732c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayPaged_GetSize_10(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423732c0

// @f4 0x1423732c0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonotoneType,4,16>::GetSize   render_containers.h:220
namespace f4m_1423732d0 {
struct Getter1423732d0 {
    void* f00;
    void* value08;
};

void* Render_ArrayPaged_GetSize_11(Getter1423732d0* self) {
    return self->value08;
}
}   // namespace f4m_1423732d0

// @f4 0x1423732d0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::OuterEdgeType,4,16>::GetSize   render_containers.h:220
namespace f4m_1423732e0 {
// The holder whose second pointer field this accessor returns.
struct Holder {
    void* unk00;
    void* unk08;
};

// Return the pointer stored at offset 8 of the holder.
void* Render_ArrayPaged_GetSize_12(Holder* self)
{
    return self->unk08;
}
}   // namespace f4m_1423732e0

// @f4 0x1423732e0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PathType,4,4>::GetSize   render_containers.h:220
namespace f4m_1423732f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayPaged_GetSize_13(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423732f0

// @f4 0x1423732f0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PendingEndType,4,4>::GetSize   render_containers.h:220
namespace f4m_142373300 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayPaged_GetSize_14(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373300

// @f4 0x142373300
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::ScanChainType,4,8>::GetSize   render_containers.h:220
namespace f4m_142373310 {
struct Object
{
    void *field00;
    void *value;
};

void *Render_ArrayPaged_GetSize_15(const Object *object)
{
    return object->value;
}
}   // namespace f4m_142373310

// @f4 0x142373310
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StarVertexType,4,16>::GetSize   render_containers.h:220
namespace f4m_142373320 {
struct Getter142373320 {
    void* f00;
    void* value08;
};

void* Render_ArrayPaged_GetSize_16(Getter142373320* self) {
    return self->value08;
}
}   // namespace f4m_142373320

// @f4 0x142373320
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType,4,16>::GetSize   render_containers.h:220
namespace f4m_142373330 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayPaged_GetSize_17(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373330

// @f4 0x142373330
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessMesh,4,4>::GetSize   render_containers.h:220
namespace f4m_142373340 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayPaged_GetSize_18(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373340

// @f4 0x142373340
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessVertex,4,16>::GetSize   render_containers.h:220
namespace f4m_142373350 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayPaged_GetSize_19(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373350

// @f4 0x142373350
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::TmpEdgeAAType,3,4>::GetSize   render_containers.h:220
namespace f4m_142373360 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayPaged_GetSize_20(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373360

// @f4 0x142373360
// Scaleform::Render::ArrayUnsafe<int>::GetSize   render_containers.h:531
namespace f4m_142373370 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayUnsafe_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373370

// @f4 0x142373370
// Scaleform::Render::ArrayUnsafe<unsigned long>::GetSize   render_containers.h:531
namespace f4m_142373380 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayUnsafe_GetSize_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373380

// @f4 0x142373380
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::Tessellator::MonoChainType *>::GetSize   render_containers.h:531
namespace f4m_142373390 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayUnsafe_GetSize_3(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373390

// @f4 0x142373390
// Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType,4,16>::ArrayAdaptor::GetSize   render_containers.h:319
namespace f4m_1423733a0 {
struct Object_1423733a0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t ArrayJagged_ArrayAdaptor_GetSize(const Object_1423733a0* object)
{
    return object->value;
}
}   // namespace f4m_1423733a0

// @f4 0x1423739e0
// Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType,4,16>::PushBack   render_containers.h:381
namespace f4m_1423739f0 {
struct Entry_1423739f0
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Arena_1423739f0
{
    uint64_t count;                 // 0x00: low 4 bits = slot, rest = block
    uint64_t blocks;                // 0x08
    uint64_t pad10;
    Entry_1423739f0** table;        // 0x18
};

void InsertSplitArenaPointerTableBlock(void* const* self, uint64_t* arena, uint64_t block);

struct ArenaSet_1423739f0
{
    void* first;                    // 0x00
    Arena_1423739f0* arenas;        // 0x08

    void Render_ArrayJagged_PushBack(uint64_t index, const Entry_1423739f0* value);
};

void ArenaSet_1423739f0::Render_ArrayJagged_PushBack(uint64_t index, const Entry_1423739f0* value)
{
    Arena_1423739f0* arena = &arenas[index];
    uint64_t block = arena->count >> 4;
    if (block >= arena->blocks)
        InsertSplitArenaPointerTableBlock(&first, &arena->count, block);
    Entry_1423739f0* slot = &arena->table[block][arena->count & 0xf];
    *slot = *value;
    ++arenas[index].count;
}
}   // namespace f4m_1423739f0

// @f4 0x142373a80
// Scaleform::Render::ArrayPaged<unsigned int,3,4>::PushBack   render_containers.h:204
namespace f4m_142373a90 {
struct IntegerBlockStorage
{
    void* owner;
    unsigned __int64 size;
    unsigned __int64 blockCount;
    void* allocator;
    int** blocks;
};

extern void Render_ArrayPaged_allocPage_2(IntegerBlockStorage* storage, unsigned __int64 blockIndex);

// src: reasoned name; appends an integer to segmented storage with eight integers per block.
void AppendIntegerToBlockStorage(IntegerBlockStorage* storage, const int* value)
{
    unsigned __int64 blockIndex = storage->size >> 3;
    if (blockIndex >= storage->blockCount)
        Render_ArrayPaged_allocPage_2(storage, blockIndex);
    unsigned int offset = static_cast<unsigned int>(storage->size) & 7;
    storage->blocks[blockIndex][offset] = *value;
    ++storage->size;
}
}   // namespace f4m_142373a90

// @f4 0x142373ae0
// Scaleform::Render::ArrayPaged<unsigned int,4,16>::PushBack   render_containers.h:204
namespace f4m_142373af0 {
extern "C" void Render_ArrayPaged_allocPage_3(void* self, uint64_t count);

struct Cls_142373af0 {
    uint8_t unk00[8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unk18[8];
    uint32_t** blocks;
};

extern "C" void Render_ArrayPaged_PushBack(Cls_142373af0* self, uint32_t* value)
{
    uint64_t index = self->count >> 4;
    if (index >= self->capacity) {
        Render_ArrayPaged_allocPage_3(self, index);
    }
    uint32_t offset = static_cast<uint32_t>(self->count) & 0xF;
    uint32_t* block = self->blocks[index];
    block[offset] = *value;
    ++self->count;
}
}   // namespace f4m_142373af0

// @f4 0x142373b40
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType *,4,8>::PushBack   render_containers.h:204
namespace f4m_142373b50 {
// A segmented array of pointers: 16 items per block.
struct BlockList142373b50 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Render_ArrayPaged_PushBack_2(void* const& item);
};
// Make room for block `block`.
void Render_ArrayPaged_allocPage_4(BlockList142373b50* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142373b50::Render_ArrayPaged_PushBack_2(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Render_ArrayPaged_allocPage_4(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142373b50

// @f4 0x142373ba0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *,4,2>::PushBack   render_containers.h:204
namespace f4m_142373bb0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    uint64_t** blocks;
};

void Render_ArrayPaged_allocPage_5(Object* object, uint64_t blockIndex);

void Render_ArrayPaged_PushBack_3(Object* object, uint64_t* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
        Render_ArrayPaged_allocPage_5(object, blockIndex);
    object->blocks[blockIndex][(uint32_t)object->count & 0xf] = *value;
    object->count++;
}
}   // namespace f4m_142373bb0

// @f4 0x142373c00
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *,4,8>::PushBack   render_containers.h:204
namespace f4m_142373c10 {
struct QueuedItem;

// Queue of pointers stored in pages of 16.
struct PagedQueue
{
    void* header;
    size_t count;          // 0x08
    size_t pageCount;      // 0x10
    void* unk18;
    QueuedItem*** pages;   // 0x20

    void Render_ArrayPaged_allocPage_6(size_t page);
    void Render_ArrayPaged_PushBack_4(QueuedItem* const* item);
};

// Appends the item, adding a page when the last one is full.
void PagedQueue::Render_ArrayPaged_PushBack_4(QueuedItem* const* item)
{
    size_t page = count >> 4;
    if (page >= pageCount)
        Render_ArrayPaged_allocPage_6(page);
    pages[page][count & 15] = *item;
    ++count;
}
}   // namespace f4m_142373c10

// @f4 0x142373ce0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::EdgeType,4,16>::PushBack   render_containers.h:204
namespace f4m_142373cf0 {
// A segmented array of pointers: 16 items per block.
struct BlockList142373cf0 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Render_ArrayPaged_PushBack_6(void* const& item);
};
// Make room for block `block`.
void Render_ArrayPaged_allocPage_8(BlockList142373cf0* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142373cf0::Render_ArrayPaged_PushBack_6(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Render_ArrayPaged_allocPage_8(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142373cf0

// @f4 0x142373d40
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::InnerQuadType,4,16>::PushBack   render_containers.h:204
namespace f4m_142373d50 {
extern "C" void Render_ArrayPaged_allocPage_9(void* aOwner, size_t aIndex);

struct Elem {
    uint64_t first;
    uint64_t second;
};

struct Chunk {
    Elem items[16];
};

struct SegArray {
    void*   allocator;     // 0x00
    size_t  count;         // 0x08
    size_t  chunkCount;    // 0x10
    size_t  mapCapacity;   // 0x18
    Chunk** chunks;        // 0x20
};

void Render_ArrayPaged_PushBack_7(SegArray* aThis, const Elem* aValue)
{
    size_t idx = aThis->count >> 4;
    if (idx >= aThis->chunkCount)
        Render_ArrayPaged_allocPage_9(aThis, idx);

    Chunk* chunk = aThis->chunks[idx];
    size_t slot = aThis->count & 0xf;
    chunk->items[slot].first = aValue->first;
    chunk->items[slot].second = aValue->second;
    ++aThis->count;
}
}   // namespace f4m_142373d50

// @f4 0x142373da0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::IntersectionType,4,4>::PushBack   render_containers.h:204
namespace f4m_142373db0 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_10(Container* container, uint64_t index);

void Render_ArrayPaged_PushBack_8(Container* container, Element* source)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        Render_ArrayPaged_allocPage_10(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[index];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown004 = source->unknown004;
    dest->unknown008 = source->unknown008;
    ++container->count;
}
}   // namespace f4m_142373db0

// @f4 0x142373e10
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType,4,16>::PushBack   render_containers.h:204
namespace f4m_142373e20 {
struct PackedRecord_142373e20 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    uint32_t unk0c;  
    uint32_t unk10;  
    uint32_t unk14;  
    uint32_t unk18;  
    uint32_t unk1c;  
    uint32_t unk20;  
    uint32_t unk24;  
    uint32_t unk28;  
};

struct RecordBlock_142373e20 {
    PackedRecord_142373e20* records;  
};

struct RecordPool_142373e20 {
    uint64_t unk00;                    
    uint64_t count;                    
    uint64_t blockCapacity;            
    uint64_t unk18;                    
    RecordBlock_142373e20** blocks;    
};

void Render_ArrayPaged_allocPage_11(void* pool, uint64_t blockIndex);

void Render_ArrayPaged_PushBack_9(RecordPool_142373e20* pool, const PackedRecord_142373e20* source)
{
    uint64_t blockIndex = pool->count >> 4;
    if (blockIndex >= pool->blockCapacity)
        Render_ArrayPaged_allocPage_11(pool, blockIndex);

    uint32_t slot = (uint32_t)pool->count & 0xf;
    PackedRecord_142373e20* block = (PackedRecord_142373e20*)pool->blocks[blockIndex];
    PackedRecord_142373e20* dest = block + slot;

    *dest = *source;
    pool->count++;
}
}   // namespace f4m_142373e20

// @f4 0x142373eb0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType,4,16>::PushBack   render_containers.h:204
namespace f4m_142373ec0 {
struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_12(Object* object, uint64_t blockIndex);

void Render_ArrayPaged_PushBack_10(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Render_ArrayPaged_allocPage_12(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    block[slot] = *value;
    ++object->count;
}
}   // namespace f4m_142373ec0

// @f4 0x142373f10
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonotoneType,4,16>::PushBack   render_containers.h:204
namespace f4m_142373f20 {
// A 32-byte queued record.
struct Record
{
    uint64_t data[4];
};

// Growable sequence stored in fixed blocks of 16 records.
struct BlockList
{
    uint64_t unk00;
    size_t count;        // 0x08
    size_t blockCount;   // 0x10
    uint64_t unk18;
    Record** blocks;     // 0x20

    void Render_ArrayPaged_PushBack_11(const Record& record);
};

void Render_ArrayPaged_allocPage_13(BlockList* list, size_t blockIndex);

// Appends a record, adding a block first when the last one is full.
void BlockList::Render_ArrayPaged_PushBack_11(const Record& record)
{
    size_t block = count / 16;
    if (block >= blockCount)
        Render_ArrayPaged_allocPage_13(this, block);
    blocks[block][count % 16] = record;
    ++count;
}
}   // namespace f4m_142373f20

// @f4 0x142373f90
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::OuterEdgeType,4,16>::PushBack   render_containers.h:204
namespace f4m_142373fa0 {
struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_14(Object* object, uint64_t blockIndex);

void Render_ArrayPaged_PushBack_12(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Render_ArrayPaged_allocPage_14(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    block[slot] = *value;
    ++object->count;
}
}   // namespace f4m_142373fa0

// @f4 0x142373ff0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PathType,4,4>::PushBack   render_containers.h:204
namespace f4m_142374000 {
struct Element
{
    uint32_t fields[4];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_15(Object* object, uint64_t blockIndex);

void Render_ArrayPaged_PushBack_13(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Render_ArrayPaged_allocPage_15(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    block[slot] = *value;
    ++object->count;
}
}   // namespace f4m_142374000

// @f4 0x142374060
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PendingEndType,4,4>::PushBack   render_containers.h:204
namespace f4m_142374070 {
struct ScriptStackEntry {
    uint64_t value;
    uint64_t type;
};

struct ScriptStack {
    uint64_t allocatorState;
    size_t size;
    size_t blockCapacity;
    size_t blockCount;
    ScriptStackEntry** blocks;

    void Render_ArrayPaged_allocPage_16(size_t blockIndex);
    void Render_ArrayPaged_PushBack_14(const ScriptStackEntry& entry);
};

void ScriptStack::Render_ArrayPaged_PushBack_14(const ScriptStackEntry& entry)
{
    const size_t blockIndex = size / 16;
    if (blockIndex >= blockCapacity) {
        Render_ArrayPaged_allocPage_16(blockIndex);
    }

    ScriptStackEntry* block = blocks[blockIndex];
    const size_t slot = size % 16;
    block[slot] = entry;
    ++size;
}
}   // namespace f4m_142374070

// @f4 0x1423740c0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::ScanChainType,4,8>::PushBack   render_containers.h:204
namespace f4m_1423740d0 {
struct BlockPool;

struct Record
{
    uint64_t payload[3];
};

struct RecordPage
{
    enum { Capacity = 16 };
    Record records[Capacity];
};

struct PagedRecords
{
    BlockPool* pool;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    RecordPage** pages;

    void Render_ArrayPaged_allocPage_17(size_t pageIndex);
    void Render_ArrayPaged_PushBack_15(const Record& record);
};

void PagedRecords::Render_ArrayPaged_PushBack_15(const Record& record)
{
    const size_t pageIndex = size / RecordPage::Capacity;
    if (pageIndex >= pageCount)
    {
        Render_ArrayPaged_allocPage_17(pageIndex);
    }
    pages[pageIndex]->records[size % RecordPage::Capacity] = record;
    ++size;
}
}   // namespace f4m_1423740d0

// @f4 0x142374130
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType,4,16>::PushBack   render_containers.h:204
namespace f4m_142374140 {
struct AllocationPool;
struct Entry;

struct PagedArray
{
    AllocationPool* pool;
    size_t size;
    size_t blockCount;
    size_t blockCapacity;
    Entry*** blocks;

    void Render_ArrayPaged_allocPage(size_t block);
    void Render_ArrayPaged_PushBack_16(Entry* const& value);
};

void PagedArray::Render_ArrayPaged_PushBack_16(Entry* const& value)
{
    const size_t block = size / 16;
    if (block >= blockCount)
        Render_ArrayPaged_allocPage(block);

    blocks[block][size % 16] = value;
    ++size;
}
}   // namespace f4m_142374140

// @f4 0x142374190
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StarVertexType,4,16>::PushBack   render_containers.h:204
namespace f4m_1423741a0 {
// A segmented array of pointers: 16 items per block.
struct BlockList1423741a0 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Render_ArrayPaged_PushBack_17(void* const& item);
};
// Make room for block `block`.
void Render_ArrayPaged_allocPage_18(BlockList1423741a0* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList1423741a0::Render_ArrayPaged_PushBack_17(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Render_ArrayPaged_allocPage_18(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_1423741a0

// @f4 0x1423741f0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType,4,16>::PushBack   render_containers.h:204
namespace f4m_142374200 {
// A segmented array of pointers: 16 items per block.
struct BlockList142374200 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Render_ArrayPaged_PushBack_18(void* const& item);
};
// Make room for block `block`.
void Render_ArrayPaged_allocPage_19(BlockList142374200* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142374200::Render_ArrayPaged_PushBack_18(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Render_ArrayPaged_allocPage_19(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142374200

// @f4 0x142374250
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessMesh,4,4>::PushBack   render_containers.h:204
namespace f4m_142374260 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t unknown018;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_20(Object* object, uint64_t blockIndex);

void Render_ArrayPaged_PushBack_19(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
        Render_ArrayPaged_allocPage_20(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 0xf;
    object->blocks[blockIndex][slot] = *value;
    ++object->count;
}
}   // namespace f4m_142374260

// @f4 0x1423742d0
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessVertex,4,16>::PushBack   render_containers.h:204
namespace f4m_1423742e0 {
struct Elem20_1423742e0 {
    uint32_t d[5];
};

void InsertArenaPointerTableBlockOfSize140(uint64_t* p, uint64_t blockIdx);

struct Table_1423742e0 {
    uint64_t unk00;
    uint64_t count;
    uint64_t blockCap;
    uint64_t unk18;
    Elem20_1423742e0** pages;
};

void target_1423742e0(Table_1423742e0* self, const Elem20_1423742e0& item) {
    uint64_t block = self->count >> 4;
    if (block >= self->blockCap) {
        InsertArenaPointerTableBlockOfSize140(&self->unk00, block);
    }
    self->pages[block][self->count & 0xF] = item;
    ++self->count;
}
}   // namespace f4m_1423742e0

// @f4 0x142374350
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::TmpEdgeAAType,3,4>::PushBack   render_containers.h:204
namespace f4m_142374360 {
extern "C" void Render_ArrayPaged_allocPage_21(void* self, uint64_t count);

struct Cls_142374360 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    void** unk20;
};

struct Item_142374360 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void Render_ArrayPaged_PushBack_20(Cls_142374360* self, Item_142374360* item)
{
    uint64_t idx = self->unk08 >> 3;
    if (idx >= self->unk10) {
        Render_ArrayPaged_allocPage_21(self, idx);
    }
    uint32_t slot = static_cast<uint32_t>(self->unk08) & 7;
    uint64_t offset = static_cast<uint64_t>(slot) * 3;
    Item_142374360* dst = reinterpret_cast<Item_142374360*>(
        reinterpret_cast<uint8_t*>(self->unk20[idx]) + offset * 8);
    dst->unk00 = item->unk00;
    dst->unk08 = item->unk08;
    dst->unk10 = item->unk10;
    ++self->unk08;
}
}   // namespace f4m_142374360

// @f4 0x1423743c0
// Scaleform::Render::ArrayMatrix<unsigned short>::Resize   render_containers.h:565
namespace f4m_1423743d0 {
extern "C" void* Render_LinearHeap_Alloc(void* ptr, uint64_t size);
extern "C" void* memset_f(void* dest, int value, uint64_t count);

struct FUN_1423743d0_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" void* Render_ArrayMatrix_Resize(FUN_1423743d0_Struct* self, uint64_t count)
{
    self->unk08 = count;
    uint64_t size = count * count * 2;
    void* ptr = Render_LinearHeap_Alloc(self->unk00, size);
    self->unk10 = ptr;
    return memset_f(ptr, 0xFF, size);
}
}   // namespace f4m_1423743d0

// @f4 0x142374410
// Scaleform::Render::ArrayUnsafe<int>::Resize   render_containers.h:511
namespace f4m_142374420 {
extern "C" void* Render_LinearHeap_Alloc(void* ptr, uint64_t size);
extern "C" void* memset_f(void* dest, int value, uint64_t size);
extern "C" void* memcpy_f(void* dest, const void* src, uint64_t size);

struct Container_142374420 {
    void* unk00;
    uint64_t count;
    void* data;
};

extern "C" void Render_ArrayUnsafe_Resize(Container_142374420* self, uint64_t newCount)
{
    if (newCount > self->count) {
        uint64_t bytes = newCount * 4;
        void* block = Render_LinearHeap_Alloc(self->unk00, bytes);
        memset_f(block, 0, bytes);
        if (self->data != nullptr && self->count != 0) {
            memcpy_f(block, self->data, self->count * 4);
        }
        self->data = block;
        self->count = newCount;
    } else {
        self->count = newCount;
    }
}
}   // namespace f4m_142374420

// @f4 0x1423744b0
// Scaleform::Render::ArrayUnsafe<unsigned long>::Resize   render_containers.h:511
namespace f4m_1423744c0 {
// Scaleform::Render::ArrayUnsafe<unsigned long>  // src: PDB 1.10.155
struct ArrayUnsafe_ulong {
    void* pHeap;        // +0
    uint64_t Size;      // +8
    void* Array;        // +0x10
};

void* Render_LinearHeap_Alloc(void* pHeap, uint64_t size);
void memset_f(void* dst, int val, uint64_t count);
void memcpy_f(void* dst, void* src, uint64_t count);

void Render_ArrayUnsafe_Resize_2(ArrayUnsafe_ulong* pArr, uint64_t size) {
    if (size > pArr->Size) {
        uint64_t byteSize = size * 4;
        void* pNew = Render_LinearHeap_Alloc(pArr->pHeap, byteSize);
        memset_f(pNew, 0, byteSize);
        void* pOld = pArr->Array;
        if (pOld != nullptr && pArr->Size != 0) {
            memcpy_f(pNew, pOld, pArr->Size * 4);
        }
        pArr->Array = pNew;
    }
    pArr->Size = size;
}
}   // namespace f4m_1423744c0

// @f4 0x142374550
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::Tessellator::MonoChainType *>::Resize   render_containers.h:511
namespace f4m_142374560 {
// An arena that hands out blocks it frees all at once.
struct Arena {
    void* Render_LinearHeap_Alloc(size_t bytes);
};

// A pointer array whose storage comes from an arena.
struct ArenaPointerArray {
    void Render_ArrayUnsafe_Resize_3(size_t count);

    Arena* arena;
    size_t capacity;
    void** data;
};

// Sets the capacity, moving the pointers into a larger zero-filled block from the arena when it grows.
void ArenaPointerArray::Render_ArrayUnsafe_Resize_3(size_t count)
{
    if (count > capacity) {
        void** block = static_cast<void**>(arena->Render_LinearHeap_Alloc(count * sizeof(void*)));
        memset(block, 0, count * sizeof(void*));
        if (data && capacity) {
            memcpy(block, data, capacity * sizeof(void*));
        }
        data = block;
    }
    capacity = count;
}
}   // namespace f4m_142374560

// @f4 0x1423745f0
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::Tessellator::EdgeAAType>::Resize   render_containers.h:511
namespace f4m_142374600 {
extern "C" void* Render_LinearHeap_Alloc(void* ptr, uint64_t size);
extern "C" void* memset_f(void* dst, int val, uint64_t size);
extern "C" void* memcpy_f(void* dst, const void* src, uint64_t size);

struct Cls_142374600 {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" void Render_ArrayUnsafe_Resize_4(Cls_142374600* self, uint64_t count)
{
    if (count > self->unk08) {
        void* old = self->unk00;
        uint64_t bytes = count * 0x18;
        void* mem = Render_LinearHeap_Alloc(old, bytes);
        memset_f(mem, 0, bytes);
        void* src = self->unk10;
        if (src != nullptr) {
            uint64_t oldCount = self->unk08;
            if (oldCount != 0) {
                memcpy_f(mem, src, oldCount * 0x18);
            }
        }
        self->unk10 = mem;
        self->unk08 = count;
        return;
    }
    self->unk08 = count;
}
}   // namespace f4m_142374600

// @f4 0x142375180
// Scaleform::Render::ArrayMatrix<unsigned short>::ValueAt   render_containers.h:573
namespace f4m_142375190 {
// A matrix of 16-bit values allocated from a linear heap; elements are
// addressed row-major through Size. // src: PDB 1.10.155
struct ArrayMatrixUShort
{
    void* pHeap; // Scaleform::Render::LinearHeap*
    unsigned __int64 Size;
    unsigned short* Array;
};

// Returns the element at row i, column j of the matrix.
// Scaleform::Render::ArrayMatrix<unsigned short>::ValueAt // src: PDB 1.10.155
unsigned short Render_ArrayMatrix_ValueAt(ArrayMatrixUShort* m, unsigned __int64 i, unsigned __int64 j)
{
    return m->Array[j + i * m->Size];
}
}   // namespace f4m_142375190

// @f4 0x1423751a0
// Scaleform::Render::ArrayUnsafe<int>::Zero   render_containers.h:526
namespace f4m_1423751b0 {
// Reasoned: clears an array of 32-bit values (count at 0x08, data at 0x10).
struct FUN_1423751b0_Array
{
    void Render_ArrayUnsafe_Zero();

    uint64_t  unk00;
    uint64_t  count; // 0x08
    uint32_t* data;  // 0x10
};

void FUN_1423751b0_Array::Render_ArrayUnsafe_Zero()
{
    memset(data, 0, count * sizeof(uint32_t));
}
}   // namespace f4m_1423751b0

// @f4 0x142375fd0
// Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType,4,16>::allocPage   render_containers.h:453
namespace f4m_142375fe0 {
extern void* Render_LinearHeap_Alloc(void*, size_t);
// src: REASONED from the split arena and table arguments, doubling growth, and installed pointer.
void InsertSplitArenaPointerTableBlock(void* const* arena, uintptr_t* table, size_t index) {
    if(index >= table[2]) {
        if(table[3]) {
            void* storage=Render_LinearHeap_Alloc(*arena, 16*table[2]);
            memcpy(storage,reinterpret_cast<const void*>(table[3]),8*table[1]);
            table[3]=reinterpret_cast<uintptr_t>(storage);
            table[2]*=2;
        } else {
            table[2]=16;
            table[3]=reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(*arena,128));
        }
    }
    void* entry=Render_LinearHeap_Alloc(*arena,0x180);
    reinterpret_cast<void**>(table[3])[index]=entry;
    ++table[1];
}
}   // namespace f4m_142375fe0

// @f4 0x142376080
// Scaleform::Render::ArrayPaged<unsigned int,3,4>::allocPage   render_containers.h:250
namespace f4m_142376090 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize20(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376090

// @f4 0x142376260
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *,4,2>::allocPage   render_containers.h:250
namespace f4m_142376270 {
// A pointer table with a capacity that doubles when a slot beyond the end is requested.
struct PointerTable {
    void* allocator;      // +0x00
    uint64_t unk08;       // +0x08
    uint64_t count;       // +0x10
    uint64_t capacity;    // +0x18
    void** entries;       // +0x20
};

extern "C" void* Render_LinearHeap_Alloc(void* allocator, size_t bytes);

void Render_ArrayPaged_allocPage_5(PointerTable* self, uint64_t index) {
    if (index >= self->capacity) {
        if (self->entries) {
            void* grown = Render_LinearHeap_Alloc(self->allocator, self->capacity * 16);
            memcpy(grown, self->entries, self->count * 8);
            self->entries = (void**)grown;
            self->capacity = self->capacity * 2;
        } else {
            self->capacity = 2;
            self->entries = (void**)Render_LinearHeap_Alloc(self->allocator, 16);
        }
    }
    void* element = Render_LinearHeap_Alloc(self->allocator, 128);
    self->entries[index] = element;
    ++self->count;
}
}   // namespace f4m_142376270

// @f4 0x142376300
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *,4,8>::allocPage   render_containers.h:250
namespace f4m_142376310 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80_142376310(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x8;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x40));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376310

// @f4 0x1423763a0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::BaseLineType,4,4>::allocPage   render_containers.h:250
namespace f4m_1423763b0 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize1C0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x1c0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_1423763b0

// @f4 0x142376440
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::EdgeType,4,16>::allocPage   render_containers.h:250
namespace f4m_142376450 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80_142376450(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376450

// @f4 0x1423764e0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::InnerQuadType,4,16>::allocPage   render_containers.h:250
namespace f4m_1423764f0 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_1423764f0

// @f4 0x142376580
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::IntersectionType,4,4>::allocPage   render_containers.h:250
namespace f4m_142376590 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376590

// @f4 0x142376620
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType,4,16>::allocPage   render_containers.h:250
namespace f4m_142376630 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize2C0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x2c0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376630

// @f4 0x1423766c0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType,4,16>::allocPage   render_containers.h:250
namespace f4m_1423766d0 {
// Render_ArrayPaged_allocPage_12: adds page a_page (256 bytes from the arena) to the page table, doubling the
// table (starting at 16 entries) when the page index is beyond its capacity.

struct Arena;

void* Render_LinearHeap_Alloc(Arena* a_arena, unsigned long long a_bytes);

struct PageTable
{
    void Render_ArrayPaged_allocPage_12(unsigned long long a_page);

    Arena* arena;
    void* unk08;
    unsigned long long pageCount;
    unsigned long long capacity;
    void** pages;
};

void PageTable::Render_ArrayPaged_allocPage_12(unsigned long long a_page)
{
    if (a_page >= capacity) {
        if (pages) {
            void** grown = static_cast<void**>(Render_LinearHeap_Alloc(arena, capacity * 16));
            memcpy(grown, pages, pageCount * 8);
            pages = grown;
            capacity = capacity * 2;
        } else {
            capacity = 16;
            pages = static_cast<void**>(Render_LinearHeap_Alloc(arena, 0x80));
        }
    }
    pages[a_page] = Render_LinearHeap_Alloc(arena, 0x100);
    ++pageCount;
}
}   // namespace f4m_1423766d0

// @f4 0x142376760
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonotoneType,4,16>::allocPage   render_containers.h:250
namespace f4m_142376770 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize200(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x200);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376770

// @f4 0x142376800
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::OuterEdgeType,4,16>::allocPage   render_containers.h:250
namespace f4m_142376810 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100_142376810(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376810

// @f4 0x1423768a0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PathType,4,4>::allocPage   render_containers.h:250
namespace f4m_1423768b0 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100_1423768b0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_1423768b0

// @f4 0x142376940
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PendingEndType,4,4>::allocPage   render_containers.h:250
namespace f4m_142376950 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100_142376950(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376950

// @f4 0x1423769e0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::ScanChainType,4,8>::allocPage   render_containers.h:250
namespace f4m_1423769f0 {
struct BlockPool;

void* Render_LinearHeap_Alloc(BlockPool* pool, size_t size);

struct BlockMap
{
    BlockPool* pool;
    uint64_t unk08;
    size_t blockCount;
    size_t capacity;
    void** blocks;

    void Render_ArrayPaged_allocPage_17(size_t index);
};

// Stores a newly allocated block at the index, growing the block table first when it is full.
void BlockMap::Render_ArrayPaged_allocPage_17(size_t index)
{
    if (index >= capacity)
    {
        if (blocks)
        {
            void** grown = static_cast<void**>(Render_LinearHeap_Alloc(pool, capacity * 16));
            memcpy(grown, blocks, blockCount * sizeof(void*));
            blocks = grown;
            capacity *= 2;
        }
        else
        {
            capacity = 8;
            blocks = static_cast<void**>(Render_LinearHeap_Alloc(pool, 0x40));
        }
    }
    blocks[index] = Render_LinearHeap_Alloc(pool, 0x180);
    ++blockCount;
}
}   // namespace f4m_1423769f0

// @f4 0x142376a80
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType,4,16>::allocPage   render_containers.h:250
namespace f4m_142376a90 {
// Allocates a new 0x80-byte block for slot a_index from the arena, first growing the block table (to 16 entries, then
// doubling, copying the existing pointers) when the index is past its capacity.

struct Arena;

void* Render_LinearHeap_Alloc(Arena* a_arena, uint64_t a_size);

struct BlockTable
{
	void Render_ArrayPaged_allocPage(uint64_t a_index);

	Arena* arena;       // 00
	uint64_t unk08;     // 08
	uint64_t count;     // 10
	uint64_t capacity;  // 18
	void** blocks;      // 20
};

void BlockTable::Render_ArrayPaged_allocPage(uint64_t a_index)
{
	if (a_index >= capacity) {
		if (blocks) {
			void** grown = static_cast<void**>(Render_LinearHeap_Alloc(arena, capacity * 2 * sizeof(void*)));
			memcpy(grown, blocks, count * sizeof(void*));
			blocks = grown;
			capacity *= 2;
		} else {
			capacity = 16;
			blocks = static_cast<void**>(Render_LinearHeap_Alloc(arena, 16 * sizeof(void*)));
		}
	}
	blocks[a_index] = Render_LinearHeap_Alloc(arena, 0x80);
	++count;
}
}   // namespace f4m_142376a90

// @f4 0x142376b20
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StarVertexType,4,16>::allocPage   render_containers.h:250
namespace f4m_142376b30 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80_142376b30(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376b30

// @f4 0x142376bc0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType,4,16>::allocPage   render_containers.h:250
namespace f4m_142376bd0 {
void* Render_LinearHeap_Alloc(void* allocator, uint64_t size);

struct BlockArray_142376bd0 {
    void* allocator;
    uint64_t pad08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;

    void Render_ArrayPaged_allocPage_19(uint64_t index);
};

void BlockArray_142376bd0::Render_ArrayPaged_allocPage_19(uint64_t index)
{
    if (index >= capacity) {
        if (blocks) {
            void** newBlocks = (void**)Render_LinearHeap_Alloc(allocator, capacity * 16);
            memcpy(newBlocks, blocks, count * 8);
            blocks = newBlocks;
            capacity = capacity * 2;
        } else {
            capacity = 16;
            blocks = (void**)Render_LinearHeap_Alloc(allocator, 0x80);
        }
    }
    blocks[index] = Render_LinearHeap_Alloc(allocator, 0x80);
    ++count;
}
}   // namespace f4m_142376bd0

// @f4 0x142376c60
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessMesh,4,4>::allocPage   render_containers.h:250
namespace f4m_142376c70 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize1C0_142376c70(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x1c0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376c70

// @f4 0x142376d00
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessVertex,4,16>::allocPage   render_containers.h:250
namespace f4m_142376d10 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize140(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x140);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376d10

// @f4 0x142376da0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::TmpEdgeAAType,3,4>::allocPage   render_containers.h:250
namespace f4m_142376db0 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0_142376db0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x4;
            fields[4] = reinterpret_cast<uintptr_t>(Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x20));
        }
    }
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142376db0

// @f4 0x14237c4b0
// Scaleform::Render::ArrayJagged<Scaleform::Render::Tessellator::TriangleType,4,16>::dataPtr   render_containers.h:473
namespace f4m_14237c4c0 {
extern "C" void Render_ArrayJagged_allocPage(void* self, void* block, uint64_t count);

struct Cls_14237c4c0 {
    uint8_t unk00[8];
    void* data;
};

struct Block_14237c4c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void* Render_ArrayJagged_dataPtr(Cls_14237c4c0* self, uint64_t index)
{
    Block_14237c4c0* block = reinterpret_cast<Block_14237c4c0*>(
        reinterpret_cast<uint8_t*>(self->data) + (index << 5));
    uint64_t slot = block->unk00 >> 4;
    if (slot >= block->unk08) {
        Render_ArrayJagged_allocPage(self, block, slot);
    }
    uint64_t flags = static_cast<uint32_t>(block->unk00) & 0xF;
    void** table = static_cast<void**>(block->unk18);
    uint8_t* base = static_cast<uint8_t*>(table[slot]);
    return base + flags * 24;
}
}   // namespace f4m_14237c4c0

// @f4 0x14237c500
// Scaleform::Render::ArrayPaged<unsigned int,3,4>::dataPtr   render_containers.h:271
namespace f4m_14237c510 {
extern "C" void Render_ArrayPaged_allocPage_2(void* self, uint64_t index);

struct FUN_14237c510_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void* Render_ArrayPaged_dataPtr(FUN_14237c510_Struct* self)
{
    uint64_t index = self->unk08 >> 3;
    if (index >= self->unk10) {
        Render_ArrayPaged_allocPage_2(self, index);
    }
    uint32_t sub = static_cast<uint32_t>(self->unk08) & 7;
    uint8_t* base = static_cast<uint8_t*>(self->unk20);
    uint8_t* entry = *reinterpret_cast<uint8_t**>(base + index * 8);
    return entry + static_cast<uint64_t>(sub) * 4;
}
}   // namespace f4m_14237c510

// @f4 0x14237c540
// Scaleform::Render::ArrayPaged<unsigned int,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237c550 {
struct Element
{
    uint32_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_3(Object* object, uint64_t blockIndex);

Element* Render_ArrayPaged_dataPtr_2(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Render_ArrayPaged_allocPage_3(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c550

// @f4 0x14237c580
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType *,4,8>::dataPtr   render_containers.h:271
namespace f4m_14237c590 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Render_ArrayPaged_allocPage_4(PagedStorage* storage, size_t pageIndex);

uint64_t* Render_ArrayPaged_dataPtr_3(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Render_ArrayPaged_allocPage_4(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c590

// @f4 0x14237c5c0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *,4,2>::dataPtr   render_containers.h:271
namespace f4m_14237c5d0 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Render_ArrayPaged_allocPage_5(PagedStorage* storage, size_t pageIndex);

uint64_t* Render_ArrayPaged_dataPtr_4(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Render_ArrayPaged_allocPage_5(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c5d0

// @f4 0x14237c600
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType *,4,8>::dataPtr   render_containers.h:271
namespace f4m_14237c610 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Render_ArrayPaged_allocPage_6(PagedStorage* storage, size_t pageIndex);

uint64_t* Render_ArrayPaged_dataPtr_5(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Render_ArrayPaged_allocPage_6(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c610

// @f4 0x14237c640
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::BaseLineType,4,4>::dataPtr   render_containers.h:271
namespace f4m_14237c650 {
extern "C" void Render_ArrayPaged_allocPage_7(void* self, uint64_t index);

struct FUN_14237c650_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Render_ArrayPaged_dataPtr_6(FUN_14237c650_Struct* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        Render_ArrayPaged_allocPage_7(self, index);
    }
    uint32_t low = static_cast<uint32_t>(self->unk08) & 0xF;
    uint64_t* base = self->unk20;
    return reinterpret_cast<void*>(base[index] + static_cast<uint64_t>(low) * 0x1C);
}
}   // namespace f4m_14237c650

// @f4 0x14237c680
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::EdgeType,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237c690 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Render_ArrayPaged_allocPage_8(PagedStorage* storage, size_t pageIndex);

uint64_t* Render_ArrayPaged_dataPtr_7(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Render_ArrayPaged_allocPage_8(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c690

// @f4 0x14237c6c0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::InnerQuadType,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237c6d0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_9(Object* object, uint64_t blockIndex);

Element* Render_ArrayPaged_dataPtr_8(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        Render_ArrayPaged_allocPage_9(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c6d0

// @f4 0x14237c700
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::IntersectionType,4,4>::dataPtr   render_containers.h:271
namespace f4m_14237c710 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_10(Object* object, uint64_t blockIndex);

Element* Render_ArrayPaged_dataPtr_9(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Render_ArrayPaged_allocPage_10(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c710

// @f4 0x14237c750
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoChainType,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237c760 {
extern "C" void Render_ArrayPaged_allocPage_11(void* self, uint64_t count);

struct Cls_14237c760 {
    uint8_t unk00[8];
    uint64_t field08;
    uint64_t field10;
    uint8_t unk18[8];
    void** field20;
};

extern "C" void* Render_ArrayPaged_dataPtr_10(Cls_14237c760* self)
{
    uint64_t rbx = self->field08;
    rbx >>= 4;
    if (rbx >= self->field10) {
        Render_ArrayPaged_allocPage_11(self, rbx);
    }
    uint32_t eax = static_cast<uint32_t>(self->field08) & 0xf;
    uint64_t offset = static_cast<uint64_t>(eax) * 0x2c;
    return reinterpret_cast<uint8_t*>(self->field20[rbx]) + offset;
}
}   // namespace f4m_14237c760

// @f4 0x14237c790
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonoVertexType,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237c7a0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_12(Object* object, uint64_t blockIndex);

Element* Render_ArrayPaged_dataPtr_11(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        Render_ArrayPaged_allocPage_12(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c7a0

// @f4 0x14237c7d0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::MonotoneType,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237c7e0 {
extern "C" void Render_ArrayPaged_allocPage_13(void* self, uint64_t index);

struct Cls_14237c7e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Render_ArrayPaged_dataPtr_12(Cls_14237c7e0* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        Render_ArrayPaged_allocPage_13(self, index);
    }
    uint64_t offset = (self->unk08 & 0xF) << 5;
    return reinterpret_cast<void*>(offset + self->unk20[index]);
}
}   // namespace f4m_14237c7e0

// @f4 0x14237c810
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::OuterEdgeType,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237c820 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_14(Object* object, uint64_t blockIndex);

Element* Render_ArrayPaged_dataPtr_13(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        Render_ArrayPaged_allocPage_14(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c820

// @f4 0x14237c850
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PathType,4,4>::dataPtr   render_containers.h:271
namespace f4m_14237c860 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_15(Object* object, uint64_t blockIndex);

Element* Render_ArrayPaged_dataPtr_14(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        Render_ArrayPaged_allocPage_15(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c860

// @f4 0x14237c890
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::PendingEndType,4,4>::dataPtr   render_containers.h:271
namespace f4m_14237c8a0 {
// Render_ArrayPaged_dataPtr_15: returns the slot for the next element of a paged array (16 entries of 16
// bytes per page), adding a page when needed.

struct PagedEntry
{
    unsigned char data[0x10];
};

struct PagedArray
{
    PagedEntry* Render_ArrayPaged_dataPtr_15();
    void Render_ArrayPaged_allocPage_16(unsigned long long a_page);

    void* unk00;
    unsigned long long size;
    unsigned long long pageCount;
    void* unk18;
    PagedEntry** pages;
};

PagedEntry* PagedArray::Render_ArrayPaged_dataPtr_15()
{
    unsigned long long page = size >> 4;
    if (page >= pageCount) {
        Render_ArrayPaged_allocPage_16(page);
    }
    return &pages[page][static_cast<unsigned int>(size) & 0xf];
}
}   // namespace f4m_14237c8a0

// @f4 0x14237c8d0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::ScanChainType,4,8>::dataPtr   render_containers.h:271
namespace f4m_14237c8e0 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_17(Object* object, uint64_t blockIndex);

Element* Render_ArrayPaged_dataPtr_16(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Render_ArrayPaged_allocPage_17(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c8e0

// @f4 0x14237c920
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::SrcVertexType,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237c930 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Render_ArrayPaged_allocPage(PagedStorage* storage, size_t pageIndex);

uint64_t* Render_ArrayPaged_dataPtr_17(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Render_ArrayPaged_allocPage(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c930

// @f4 0x14237c960
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StarVertexType,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237c970 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Render_ArrayPaged_allocPage_18(PagedStorage* storage, size_t pageIndex);

uint64_t* Render_ArrayPaged_dataPtr_18(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Render_ArrayPaged_allocPage_18(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c970

// @f4 0x14237c9a0
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::StrokerEdgeType,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237c9b0 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Render_ArrayPaged_allocPage_19(PagedStorage* storage, size_t pageIndex);

uint64_t* Render_ArrayPaged_dataPtr_19(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Render_ArrayPaged_allocPage_19(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c9b0

// @f4 0x14237c9e0
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessMesh,4,4>::dataPtr   render_containers.h:271
namespace f4m_14237c9f0 {
extern "C" void Render_ArrayPaged_allocPage_20(void* self, uint64_t index);

struct FUN_14237c650_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Render_ArrayPaged_dataPtr_20(FUN_14237c650_Struct* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        Render_ArrayPaged_allocPage_20(self, index);
    }
    uint32_t low = static_cast<uint32_t>(self->unk08) & 0xF;
    uint64_t* base = self->unk20;
    return reinterpret_cast<void*>(base[index] + static_cast<uint64_t>(low) * 0x1C);
}
}   // namespace f4m_14237c9f0

// @f4 0x14237ca20
// Scaleform::Render::ArrayPaged<Scaleform::Render::TessVertex,4,16>::dataPtr   render_containers.h:271
namespace f4m_14237ca30 {
extern "C" void Render_ArrayPaged_allocPage_22(void* self, uint64_t index);

struct FUN_14237ca30_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Render_ArrayPaged_dataPtr_21(FUN_14237ca30_Struct* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        Render_ArrayPaged_allocPage_22(self, index);
    }
    uint32_t low = static_cast<uint32_t>(self->unk08) & 0xF;
    uint64_t* table = self->unk20;
    uint64_t base = table[index];
    return reinterpret_cast<void*>(base + static_cast<uint64_t>(low) * 20);
}
}   // namespace f4m_14237ca30

// @f4 0x14237ca70
// Scaleform::Render::ArrayPaged<Scaleform::Render::Tessellator::TmpEdgeAAType,3,4>::dataPtr   render_containers.h:271
namespace f4m_14237ca80 {
extern "C" void Render_ArrayPaged_allocPage_21(void* self, uint64_t index);

struct Cls_14237ca80 {
    uint8_t unk00[8];
    uint32_t flags;
    uint32_t unk0c;
    uint64_t count;
    uint8_t unk18[8];
    void** table;
};

extern "C" void* Render_ArrayPaged_dataPtr_22(Cls_14237ca80* self)
{
    uint64_t index = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) >> 3;
    if (index >= self->count) {
        Render_ArrayPaged_allocPage_21(self, index);
    }
    uint32_t slot = self->flags & 7;
    uint64_t offset = static_cast<uint64_t>(slot) * 3;
    uint8_t* base = static_cast<uint8_t*>(self->table[index]);
    return base + offset * 8;
}
}   // namespace f4m_14237ca80
