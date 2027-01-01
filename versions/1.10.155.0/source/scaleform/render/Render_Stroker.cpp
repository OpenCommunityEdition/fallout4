#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include <string.h>

// @f4 0x1423855e0
// Scaleform::Alg::LowerBound<Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>,Scaleform::Render::StrokeSorter::SortedPathType,bool (__cdecl*)(Scaleform::Render::StrokeSort   sf_alg.h:564
namespace f4m_1423855f0 {
// A sorted-range container whose data lives at +0x10 and whose element count
// is stored at +0x8; the comparator walks elements of 0x10 bytes each.
struct SortedRange {
    void* unk00;
    uint64_t count;
    void* unk10;
};

typedef bool (*RangeComparator)(const void* item, void* context);

size_t Scaleform_Alg_LowerBoundSliced(SortedRange* range, size_t first, size_t last,
                     void* context, RangeComparator compare);

// Searches the whole filled range of the container with the supplied comparator.
size_t Scaleform_Alg_LowerBound(SortedRange* range, void* context, RangeComparator compare) {
    return Scaleform_Alg_LowerBoundSliced(range, 0, range->count, context, compare);
}
}   // namespace f4m_1423855f0

// @f4 0x142385600
// Scaleform::Alg::LowerBoundSliced<Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>,Scaleform::Render::StrokeSorter::SortedPathType,bool (__cdecl*)(Scaleform::Render::Stro   sf_alg.h:515
namespace f4m_142385610 {
// A sorted array of 16-byte entries.
struct SortedEntry
{
    void* key;
    void* value;
};

struct SortedEntryArray
{
    void* unk00;
    void* unk08;
    SortedEntry* entries;

    __int64 Scaleform_Alg_LowerBoundSliced(__int64 first, __int64 last, const void* target, bool (*less)(const SortedEntry*, const void*));
};

// Binary search for the first index in [first, last) whose entry is not less than target.
__int64 SortedEntryArray::Scaleform_Alg_LowerBoundSliced(__int64 first, __int64 last, const void* target, bool (*less)(const SortedEntry*, const void*))
{
    __int64 count = last - first;
    while (0 < count)
    {
        __int64 half = count >> 1;
        __int64 mid = first + half;
        if (less(&entries[mid], target))
        {
            first = mid + 1;
            count -= half + 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_142385610

// @f4 0x142385a80
// Scaleform::Render::DashGenerator::DashGenerator   render_stroker.cpp:901
namespace f4m_142385a90 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142385a90
extern "C" float sqrtf(float x);

namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
template<class V1, class V2>
inline CoordType Distance(const V1& v1, const V2& v2)
{
    CoordType dx = v2.x - v1.x;
    CoordType dy = v2.y - v1.y;
    return sqrtf(dx*dx + dy*dy);
}
}}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class StrokeSorter : public TessBase
{
public:
    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        bool      snapY;
    };
};
class DashGenerator
{
    enum DashStatus
    {
        Status_Ready,
        Status_Polyline,
        Status_Stop
    };
public:
    DashGenerator(const float* dashArray, unsigned dashCount, float dashStart,
                  StrokeSorter::VertexType* ver, unsigned verCount, bool closed);
private:
    const float* pDashArray;
    unsigned     DashCount;
    float        DashStart;
    unsigned     CurrDash;
    float        CurrRest;
    float        CurrDashStart;
    StrokeSorter::VertexType* Vertices;
    unsigned     VerCount;
    const StrokeSorter::VertexType* Ver1;
    const StrokeSorter::VertexType* Ver2;
    bool         Closed;
    DashStatus   Status;
    unsigned     SrcVertex;
};
}}
namespace Scaleform { namespace Render {
DashGenerator::DashGenerator(const float* dashArray, unsigned dashCount, float dashStart,
                             StrokeSorter::VertexType* ver, unsigned verCount, bool closed) :
    pDashArray(dashArray),
    DashCount(dashCount),
    DashStart(dashStart),
    CurrDash(0),
    CurrRest(0),
    CurrDashStart(0),
    Vertices(ver),
    VerCount(verCount),
    Ver1(0),
    Ver2(0),
    Closed(closed),
    Status(Status_Ready),
    SrcVertex(0)
{
    if (DashStart > 0)
    {
        float ds = DashStart;
        CurrDash = 0;
        CurrDashStart = 0.0;
        while(ds > 0)
        {
            if(ds > pDashArray[CurrDash])
            {
                ds -= pDashArray[CurrDash];
                ++CurrDash;
                CurrDashStart = 0;
                if(CurrDash >= DashCount)
                    CurrDash = 0;
            }
            else
            {
                CurrDashStart = ds;
                ds = 0.0;
            }
        }
    }
    unsigned i1 = 0;
    unsigned i2 = 0;
    float dist;
    for (i1 = 1; i1 < VerCount; ++i1)
    {
        dist = Math2D::Distance(Vertices[i1-1], Vertices[i1]);
        if (dist > 1e-10f)
        {
            if (i2 < i1-1)
                Vertices[i2] = Vertices[i1-1];
            Vertices[i2++].Dist = dist;
        }
    }
    Vertices[i2].Dist = 1e10f;
    VerCount = i2 + 1;
    if (Closed && VerCount > 2)
    {
        dist = Math2D::Distance(Vertices[0], Vertices[VerCount-1]);
        if (dist > 1e-10f)
        {
            Vertices[VerCount-1].Dist = dist;
        }
        else
        {
            VerCount--;
            Vertices[VerCount-1].Dist = Math2D::Distance(Vertices[0], Vertices[VerCount-1]);
        }
    }
}
}}
}   // namespace f4m_142385a90

// @f4 0x142385c90
// Scaleform::Render::StrokeSorter::StrokeSorter   render_stroker.cpp:531
namespace f4m_142385ca0 {
// src: PC_PDB_2019 0x142385ca0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { namespace Render { class LinearHeap; } }

extern char DAT_142f005f0[];

class Scaleform_Render_TessBase
{
public:
    Scaleform_Render_TessBase(void* aunk00) : unk00(aunk00) {}

    void* unk00;   // 00
};

struct Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793
{
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793(void* aunk00) : unk00(aunk00), unk08(0), unk10(0), unk18(0), unk20(0) {}

    void* unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
};

struct Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602
{
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602(void* aunk00) : unk00(aunk00), unk08(0), unk10(0), unk18(0), unk20(0) {}

    void* unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
};

struct Scaleform_Render_ArrayUnsafe_Scaleform_Render_St_3944
{
    Scaleform_Render_ArrayUnsafe_Scaleform_Render_St_3944(void* aunk00) : unk00(aunk00), unk08(0), unk10(0) {}

    void* unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
};

struct Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793_78
{
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793_78(void* aunk00) : unk00(aunk00), unk08(0), unk10(0), unk18(0), unk20(0) {}

    void* unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
};

struct Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602_A0
{
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602_A0(void* aunk00) : unk00(aunk00), unk08(0), unk10(0), unk18(0), unk20(0) {}

    void* unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
};

namespace Scaleform {
namespace Render {
class StrokeSorter : public Scaleform_Render_TessBase
{
public:
    StrokeSorter(Scaleform::Render::LinearHeap*);

    void* pHeap;   // 08 Scaleform::Render::LinearHeap*
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793 SrcVertices;   // 10 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType,4,16>
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602 SrcPaths;   // 38 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>
    Scaleform_Render_ArrayUnsafe_Scaleform_Render_St_3944 SortedPaths;   // 60 Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793_78 OutVertices;   // 78 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType,4,16>
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602_A0 OutPaths;   // A0 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>
    unsigned int LastVertex;   // C8
};
}
}


Scaleform::Render::StrokeSorter::StrokeSorter(Scaleform::Render::LinearHeap* heap)
    : Scaleform_Render_TessBase((void*)DAT_142f005f0), pHeap((void*)heap), SrcVertices((void*)heap), SrcPaths((void*)heap), SortedPaths((void*)heap), OutVertices((void*)heap), OutPaths((void*)heap), LastVertex(0)
{
}
}   // namespace f4m_142385ca0

// @f4 0x142385d30
// Scaleform::Render::StrokeVertex::StrokeVertex   render_stroker.h:56
namespace f4m_142385d40 {
// A small aggregate: two floats followed by a zeroed int.
struct FloatPair
{
    float x;
    float y;
    int   zero;
};

// Render_StrokeVertex_ctor: store two supplied floats and clear the trailing int,
// returning the same object pointer.
FloatPair* Render_StrokeVertex_ctor(FloatPair* self, float a, float b)
{
    self->x = a;
    self->y = b;
    self->zero = 0;
    return self;
}
}   // namespace f4m_142385d40

// @f4 0x142385d50
// Scaleform::Render::Stroker::Stroker   render_stroker.cpp:79
namespace f4m_142385d60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    unsigned char m54; // +0x54
};

extern unsigned char DAT_142f00570[];

Object* Render_Stroker_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m0 = DAT_142f00570;
    (&apArg1->m10)[0] = apArg2;
    (&apArg1->m18)[0] = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m30)[0] = 0;
    apArg1->m54 = 0;
    apArg1->m38 = 0x3f800000;
    apArg1->m3c = 2;
    apArg1->m40 = 2;
    apArg1->m44 = 2;
    apArg1->m48 = 0x40400000;
    apArg1->m4c = 0x3f800000;
    apArg1->m50 = 0x3c23d70a;
    return apArg1;
}
}   // namespace f4m_142385d60

// @f4 0x142385db0
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>::operator[]   render_containers.h:230
namespace f4m_142385dc0 {
struct PathEntry;

struct PathSlot {
    PathEntry* entry;
};

struct PagedPathArray {
    size_t count;
    size_t capacity;
    size_t pageCount;
    size_t pageCapacity;
    PathSlot** pages;
};

PathSlot* Render_ArrayPaged_op_at(const PagedPathArray* array, size_t index)
{
    const size_t page = index / 16;
    const size_t offset = index % 16;
    return &array->pages[page][offset];
}
}   // namespace f4m_142385dc0

// @f4 0x142385dd0
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex,4,16>::operator[]   render_containers.h:230
namespace f4m_142385de0 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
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
}   // namespace f4m_142385de0

// @f4 0x142385df0
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex,4,16>::operator[]   render_containers.h:225
namespace f4m_142385e00 {
struct Entry12
{
	int iA;
	int iB;
	int iC;
};

Entry12* Render_ArrayPaged_op_at_3(char* apThis, unsigned __int64 auiIndex)
{
	return &(*reinterpret_cast<Entry12***>(apThis + 0x20))[auiIndex >> 4][auiIndex & 0xf];
}
}   // namespace f4m_142385e00

// @f4 0x142385e10
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType,4,16>::operator[]   render_containers.h:230
namespace f4m_142385e20 {
extern "C" uint64_t Render_ArrayPaged_op_at_4(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_142385e20

// @f4 0x142385e30
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::operator[]   render_containers.h:536
namespace f4m_142385e40 {
struct Item_142385e40
{
    uint8_t unk00[0x10];
};

struct Object_142385e40
{
    Item_142385e40* Render_ArrayUnsafe_op_at(uint64_t index) const;

    uint8_t unk00[0x10];
    Item_142385e40* items; // 0x10
};

// The address of the item at the index.
Item_142385e40* Object_142385e40::Render_ArrayUnsafe_op_at(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_142385e40

// @f4 0x142385e40
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::operator[]   render_containers.h:535
namespace f4m_142385e50 {
struct Item_142385e50
{
    uint8_t unk00[0x10];
};

struct Object_142385e50
{
    Item_142385e50* Render_ArrayUnsafe_op_at_2(uint64_t index) const;

    uint8_t unk00[0x10];
    Item_142385e50* items; // 0x10
};

// The address of the item at the index.
Item_142385e50* Object_142385e50::Render_ArrayUnsafe_op_at_2(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_142385e50

// @f4 0x142385e50
// Scaleform::Render::StrokeSorter::`scalar deleting destructor'
namespace f4m_142385e60 {
void op_delete(void *object);

extern void *DAT_142eeade0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Render_StrokeSorter_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eeade0;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_142385e60

// @f4 0x142385e80
// Scaleform::Render::Stroker::`scalar deleting destructor'
namespace f4m_142385e90 {
extern void* DAT_142eeade0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Render_Stroker_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeade0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142385e90

// @f4 0x142385eb0
// Scaleform::Render::StrokeSorter::AddCubic   render_stroker.cpp:580
namespace f4m_142385ec0 {
struct Grad {
    void Render_StrokeSorter_AddVertexNV(float x, float y, int mode);
    void Render_StrokeSorter_AddCubic(float x0, float y0, float x1, float y1, float x2, float y2);
};
void Grad::Render_StrokeSorter_AddCubic(float x0, float y0, float x1, float y1, float x2, float y2) {
    Render_StrokeSorter_AddVertexNV(x0, y0, 3);
    Render_StrokeSorter_AddVertexNV(x1, y1, 3);
    Render_StrokeSorter_AddVertexNV(x2, y2, 3);
}
}   // namespace f4m_142385ec0

// @f4 0x142385f10
// Scaleform::Render::StrokeSorter::AddOffset   render_stroker.cpp:710
namespace f4m_142385f20 {
// src: PC_PDB_2019 0x142385f20
// Scaleform::Render::StrokeSorter::AddOffset,
// from Scaleform/Render/Render_Stroker.cpp.

namespace Scaleform {
namespace Render {

typedef float   CoordType;
typedef size_t  UPInt;
typedef unsigned char UByte;

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

// Page-based array: fixed-size pages of 1 << PageSh elements, allocated
// on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    UPInt GetSize() const
    {
        return Size;
    }

    void Clear()
    {
        Size = 0;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T>
class ArrayUnsafe
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};

class TessBase
{
public:
    virtual ~TessBase();

    virtual void      Clear() = 0;
    virtual CoordType GetLastX() const = 0;
    virtual CoordType GetLastY() const = 0;
    virtual void      AddVertex(CoordType x, CoordType y) = 0;
    virtual void      ClosePath() = 0;
    virtual void      FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                   bool leftComplex, bool rightComplex) = 0;
};

class StrokeSorter : public TessBase
{
public:
    struct PathType
    {
        unsigned start;
        unsigned numVer;
    };

    struct SortedPathType
    {
        CoordType   x, y;
        PathType*   thisPath;
    };

    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        UByte     segType;
        bool      snapX;
        bool      snapY;
    };

    void AddOffset(CoordType offsetX, CoordType offsetY);

private:
    enum
    {
        NumVerMask  = 0x0FFFFFFF
    };

    LinearHeap*                     pHeap;
    ArrayPaged<VertexType, 4, 16>   SrcVertices;
    ArrayPaged<PathType,   4, 16>   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    ArrayPaged<VertexType, 4, 16>   OutVertices;
    ArrayPaged<PathType,   4, 16>   OutPaths;
    unsigned                        LastVertex;
};

void StrokeSorter::AddOffset(CoordType offsetX, CoordType offsetY)
{
    unsigned i, j;
    for(i = 0; i < OutPaths.GetSize(); ++i)
    {
        unsigned start  = OutPaths[i].start;
        unsigned numVer = OutPaths[i].numVer & NumVerMask;

        for (j = 0; j < numVer; ++j)
        {
            OutVertices[start+j].x += offsetX;
            OutVertices[start+j].y += offsetY;
        }
    }
}

}} // Scaleform::Render
}   // namespace f4m_142385f20

// @f4 0x142386140
// Scaleform::Render::StrokeSorter::AddQuad   render_stroker.cpp:573
namespace f4m_142386150 {
struct PathBuilder;
void Render_StrokeSorter_AddVertexNV(PathBuilder* path, float x, float y, uint32_t command);

void Render_StrokeSorter_AddQuad(PathBuilder* path, float startX, float startY, float endX, float endY)
{
    const uint32_t lineCommand = 2;
    Render_StrokeSorter_AddVertexNV(path, startX, startY, lineCommand);
    return Render_StrokeSorter_AddVertexNV(path, endX, endY, lineCommand);
}
}   // namespace f4m_142386150

// @f4 0x142386180
// Scaleform::Render::StrokePath::AddVertex   render_stroker.cpp:46
namespace f4m_142386190 {
struct StrokeVertex
{
    float x;
    float y;
    float dist;

    StrokeVertex& operator=(const StrokeVertex& other)
    {
        x = other.x;
        y = other.y;
        dist = other.dist;
        return *this;
    }
};

struct StrokeVertexPaged
{
    void* heap;
    size_t size;
    size_t numPages;
    size_t maxPages;
    StrokeVertex** pages;

    void Render_ArrayPaged_allocPage(size_t page);
    void Render_StrokePath_AddVertex(const StrokeVertex& vertex);
};

// Appends a vertex; first stores the distance from the previous vertex and drops a zero-length step.
void StrokeVertexPaged::Render_StrokePath_AddVertex(const StrokeVertex& vertex)
{
    if (size)
    {
        size_t last = size - 1;
        StrokeVertex& previous = pages[last >> 4][last & 15];
        float dx = vertex.x - previous.x;
        float dy = vertex.y - previous.y;
        previous.dist = sqrtf(dy * dy + dx * dx);
        if (!(previous.dist > 0.0f))
            return;
    }
    size_t page = size >> 4;
    if (page >= numPages)
        Render_ArrayPaged_allocPage(page);
    pages[page][size & 15] = vertex;
    ++size;
}
}   // namespace f4m_142386190

// @f4 0x142386250
// Scaleform::Render::StrokeSorter::AddVertex   render_stroker.cpp:566
namespace f4m_142386260 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142386260
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
enum SegmentType
{
    Seg_MoveTo  = 0,
    Seg_LineTo  = 1,
    Seg_QuadTo  = 2,
    Seg_CubicTo = 3,
    Seg_EndPath = 4
};
}}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        UInt8     segType;
        bool      snapX;
        bool      snapY;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    virtual void        AddVertex(CoordType x, CoordType y);
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
};
}}
namespace Scaleform { namespace Render {
void StrokeSorter::AddVertex(CoordType x, CoordType y)
{
    VertexType v = { x, y, 0, Math2D::Seg_LineTo, false, false };
    SrcVertices.PushBack(v);
}
}}
}   // namespace f4m_142386260

// @f4 0x1423862f0
// Scaleform::Render::Stroker::AddVertex   render_stroker.h:257
namespace f4m_142386300 {
extern "C" void Render_StrokePath_AddVertex(void* dst, void* src);

// src: reasoned name
struct Vector3
{
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: reasoned name
void Render_Stroker_AddVertex(void* self, float a, float b)
{
    Vector3 value;
    value.m_fX = a;
    value.m_fY = b;
    value.m_fZ = 0.0f;
    Render_StrokePath_AddVertex((char*)self + 0x10, &value);
}
}   // namespace f4m_142386300

// @f4 0x142386320
// Scaleform::Render::StrokeSorter::AddVertexNV   render_stroker.cpp:547
namespace f4m_142386330 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142386330
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void PopBack()
    {
        if(Size) --Size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    const T& Back() const
    {
        return (*this)[Size - 1];
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T> class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
enum SegmentType
{
    Seg_MoveTo  = 0,
    Seg_LineTo  = 1,
    Seg_QuadTo  = 2,
    Seg_CubicTo = 3,
    Seg_EndPath = 4
};
}}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class StrokeSorter : public TessBase
{
    struct PathType
    {
        unsigned start;
        unsigned numVer;
    };
    struct SortedPathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        UInt8     segType;
        bool      snapX;
        bool      snapY;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        AddVertex(CoordType x, CoordType y);
    void AddVertexNV(CoordType x, CoordType y, unsigned segType=Math2D::Seg_LineTo);
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
    PathArrayType                   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    VertexArrayType                 OutVertices;
    PathArrayType                   OutPaths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
void StrokeSorter::AddVertexNV(CoordType x, CoordType y, unsigned segType)
{
    if (SrcVertices.GetSize() == LastVertex && SrcVertices.GetSize() &&
        SrcVertices.Back().x == x && SrcVertices.Back().y == y)
    {
        LastVertex = SrcPaths.Back().start;
        SrcPaths.PopBack();
    }
    else
    {
        VertexType v = { x, y, 0, (UInt8)segType, false, false };
        SrcVertices.PushBack(v);
    }
}
}}
}   // namespace f4m_142386330

// @f4 0x142386540
// Scaleform::Render::Stroker::CalcEquidistant   render_stroker.cpp:184
namespace f4m_142386550 {
// src: PC_PDB_2019 0x142386550
// Scaleform::Render::Stroker::CalcEquidistant,
// from Scaleform/Render/Render_Stroker.cpp.

namespace Scaleform {
namespace Render {

typedef float  CoordType;
typedef size_t UPInt;

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

// Page-based array: fixed-size pages of 1 << PageSh elements, allocated
// on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    UPInt GetSize() const
    {
        return Size;
    }

    void Clear()
    {
        Size = 0;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

// A stroked-path vertex with the distance to its neighbour.
struct StrokeVertex
{
    CoordType x;
    CoordType y;
    CoordType dist;
};

// Path storage that filters coinciding vertices and knows the distances.
class StrokePath
{
public:
    void Clear()
    {
        Path.Clear();
    }

    UPInt GetVertexCount() const
    {
        return Path.GetSize();
    }

    const StrokeVertex& GetVertexPrev(UPInt i) const
    {
        if (i == 0)
            i += Path.GetSize();
        return Path[i - 1];
    }

    const StrokeVertex& GetVertex(UPInt i) const
    {
        return Path[i];
    }

    const StrokeVertex& GetVertexNext(UPInt i) const
    {
        if (++i >= Path.GetSize())
            i -= Path.GetSize();
        return Path[i];
    }

private:
    ArrayPaged<StrokeVertex, 4, 16> Path;
};

class TessBase
{
public:
    virtual ~TessBase();

    virtual void      Clear() = 0;
    virtual CoordType GetLastX() const = 0;
    virtual CoordType GetLastY() const = 0;
    virtual void      AddVertex(CoordType x, CoordType y) = 0;
    virtual void      ClosePath() = 0;
    virtual void      FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                   bool leftComplex, bool rightComplex) = 0;
};

class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };

    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };

    enum EquidistantDir
    {
        DirForward,
        DirBackward
    };
};

class Stroker : public TessBase, public StrokerTypes
{
public:
    void CalcEquidistant(TessBase* tess, EquidistantDir dir);

private:
    void calcJoin(TessBase* tess,
                  const StrokeVertex& v0,
                  const StrokeVertex& v1,
                  const StrokeVertex& v2,
                  CoordType len1,
                  CoordType len2);

    LinearHeap*  pHeap;
    StrokePath   Path;
    CoordType    Width;
    LineJoinType LineJoin;
    LineCapType  StartLineCap;
    LineCapType  EndLineCap;
    CoordType    MiterLimit;
    CoordType    CurveTolerance;
    CoordType    IntersectionEpsilon;
    bool         Closed;
};

//------------------------------------------------------------------------
void Stroker::CalcEquidistant(TessBase* tess, EquidistantDir dir)
{
    if (Path.GetVertexCount() > 2)
    {
        UPInt i;
        if (dir == DirForward)
        {
            for (i = 0; i < Path.GetVertexCount(); ++i)
            {
                calcJoin(tess,
                         Path.GetVertexPrev(i),
                         Path.GetVertex    (i),
                         Path.GetVertexNext(i),
                         Path.GetVertexPrev(i).dist,
                         Path.GetVertex    (i).dist);
            }
        }
        else
        {
            for (i = Path.GetVertexCount(); i > 0; --i)
            {
                calcJoin(tess,
                         Path.GetVertexNext(i - 1),
                         Path.GetVertex    (i - 1),
                         Path.GetVertexPrev(i - 1),
                         Path.GetVertex    (i - 1).dist,
                         Path.GetVertexPrev(i - 1).dist);
            }
        }
        tess->ClosePath();
        tess->FinalizePath(0, 1, false, false);
    }
    Path.Clear();
}

}} // Scaleform::Render
}   // namespace f4m_142386550

// @f4 0x1423867a0
// Scaleform::Render::StrokePath::Clear   render_stroker.cpp:34
namespace f4m_1423867b0 {
void Render_StrokePath_Clear(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_1423867b0

// @f4 0x1423867b0
// Scaleform::Render::StrokeSorter::Clear   render_stroker.cpp:535
namespace f4m_1423867c0 {
struct AllocationContext;
struct ResourceEntry;

struct ResourceArray
{
    ResourceEntry* entries;
    size_t capacity;
    size_t count;
    void* allocation;


    void Reset()
    {
        count = 0;
        capacity = 0;
        entries = 0;
        allocation = 0;
    }
};

struct OwnedResourceArray : ResourceArray
{
    void* allocator;
};

struct ResourceTables
{
    void* dispatch;
    AllocationContext* context;
    void* owner;
    OwnedResourceArray active;
    OwnedResourceArray pending;
    void* firstReference;
    void* lastReference;
    size_t referenceCapacity;
    OwnedResourceArray retained;
    ResourceArray retired;
    uint32_t revision;

    void Render_StrokeSorter_Clear();
};

void Render_LinearHeap_ClearAndRelease(AllocationContext* context);

void ResourceTables::Render_StrokeSorter_Clear()
{
    active.Reset();
    pending.Reset();
    firstReference = 0;
    lastReference = 0;
    retained.Reset();
    retired.Reset();
    revision = 0;
    return Render_LinearHeap_ClearAndRelease(context);
}
}   // namespace f4m_1423867c0

// @f4 0x142386830
// Scaleform::Render::Stroker::Clear   render_stroker.cpp:84
namespace f4m_142386840 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	char pad38[0x1c];
	unsigned char u54;
};

void Render_LinearHeap_ClearAndRelease(unsigned __int64);

void Render_Stroker_Clear(Object* apThis)
{
	apThis->u28 = 0;
	apThis->u20 = 0;
	apThis->u18 = 0;
	apThis->u30 = 0;
	apThis->u54 = 0;
	Render_LinearHeap_ClearAndRelease(apThis->u8);
}
}   // namespace f4m_142386840

// @f4 0x142386850
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>::ClearAndRelease   render_containers.h:199
namespace f4m_142386860 {
class StandInClass {
public:
    void Render_ArrayPaged_ClearAndRelease();
};

void StandInClass::Render_ArrayPaged_ClearAndRelease()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142386860

// @f4 0x142386870
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex,4,16>::ClearAndRelease   render_containers.h:199
namespace f4m_142386880 {
class StandInClass {
public:
    void Render_ArrayPaged_ClearAndRelease_2();
};

void StandInClass::Render_ArrayPaged_ClearAndRelease_2()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142386880

// @f4 0x142386890
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType,4,16>::ClearAndRelease   render_containers.h:199
namespace f4m_1423868a0 {
class StandInClass {
public:
    void Render_ArrayPaged_ClearAndRelease_3();
};

void StandInClass::Render_ArrayPaged_ClearAndRelease_3()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_1423868a0

// @f4 0x1423868b0
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::ClearAndRelease   render_containers.h:503
namespace f4m_1423868c0 {
struct Object_1423868c0
{
    void Render_ArrayUnsafe_ClearAndRelease();

    uint8_t unk00[0x8];
    void* first; // 0x08
    void* second; // 0x10
};

// Clears both pointers.
void Object_1423868c0::Render_ArrayUnsafe_ClearAndRelease()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_1423868c0

// @f4 0x1423868c0
// Scaleform::Render::StrokePath::ClearAndRelease   render_stroker.cpp:40
namespace f4m_1423868d0 {
class StandInClass {
public:
    void Render_StrokePath_ClearAndRelease();
};

void StandInClass::Render_StrokePath_ClearAndRelease()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_1423868d0

// @f4 0x1423868e0
// Scaleform::Render::StrokePath::ClosePath   render_stroker.cpp:55
namespace f4m_1423868f0 {
// src: PDB 1.10.155

float sqrtf_f(float val);

namespace Scaleform {
namespace Render {

struct StrokeVertex // src: PDB 1.10.155
{
    float x;
    float y;
    float dist;
};

template <class T, int PageShift = 4, int PageSize = 16>
struct ArrayPaged // src: PDB 1.10.155
{
    enum {
        PageMask = PageSize - 1
    };

    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;

    size_t GetSize() const { return Size; }
    T& operator[](size_t index) {
        return Pages[index >> PageShift][index & PageMask];
    }
    const T& operator[](size_t index) const {
        return Pages[index >> PageShift][index & PageMask];
    }
    void PopBack() {
        if (Size != 0) {
            --Size;
        }
    }
};

struct StrokePath // src: PDB 1.10.155
{
    ArrayPaged<StrokeVertex, 4, 16> Path;

    bool ClosePath();
};

bool StrokePath::ClosePath()
{
    if (Path.GetSize() > 1) {
        const StrokeVertex& v0 = Path[0];
        StrokeVertex& last = Path[Path.GetSize() - 1];

        float dx = v0.x - last.x;
        float dy = v0.y - last.y;
        float d = sqrtf_f(dy * dy + dx * dx);
        last.dist = d;
        if (d > 0.0f) {
            return false;
        }

        Path.PopBack();
        return Path.GetSize() > 2;
    }

    return false;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423868f0

// @f4 0x142386990
// Scaleform::Render::StrokeSorter::ClosePath   render_stroker.h:363
namespace f4m_1423869a0 {
// Does nothing (an empty override or callback).
void Render_StrokeSorter_ClosePath()
{
}
}   // namespace f4m_1423869a0

// @f4 0x1423869a0
// Scaleform::Render::Stroker::ClosePath   render_stroker.cpp:100
namespace f4m_1423869b0 {
struct Member10
{
	char data[0x44];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned char u54;
};
void Render_StrokePath_ClosePath(void* apThis);

void Render_Stroker_ClosePath(Object* apThis)
{
	Render_StrokePath_ClosePath(&apThis->k10);
	apThis->u54 = 1;
}
}   // namespace f4m_1423869b0

// @f4 0x1423869d0
// Scaleform::Render::StrokeVertex::Distance   render_stroker.h:59
namespace f4m_1423869e0 {
extern "C" float sqrtf_f(float x);

struct Vec2_1423869e0 {
    float x;
    float y;
};

struct Vec3_1423869e0 {
    float x;
    float y;
    float z;
};

extern "C" bool Render_StrokeVertex_Distance(Vec3_1423869e0* self, Vec2_1423869e0* other)
{
    float dx = other->x - self->x;
    float dy = other->y - self->y;
    float dist = sqrtf_f(dx * dx + dy * dy);
    self->z = dist;
    return dist > 0.0f;
}
}   // namespace f4m_1423869e0

// @f4 0x142386a10
// Scaleform::Render::StrokeSorter::FinalizePath   render_stroker.cpp:588
namespace f4m_142386a20 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp line 587 (StrokeSorter::FinalizePath)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_ArrayPaged.h (ArrayPagedBase::PushBack, CutAt, GetSize)
// src: PC_PDB_2019 0x142386a20
typedef unsigned long long UPInt;
typedef float CoordType;

namespace Scaleform {
namespace Render {

class LinearHeap;

template<class T, int PageSh, int PtrPoolInc> class ArrayPaged
{
public:
    void PushBack(const T& val)
    {
        *acquireDataPtr() = val;
        ++Size;
    }
    void CutAt(UPInt newSize)
    {
        if (newSize < Size)
            Size = newSize;
    }
    UPInt GetSize() const { return Size; }

private:
    T* acquireDataPtr()
    {
        UPInt np = Size >> PageSh;
        if (np >= NumPages)
            allocPage(np);
        return Pages[np] + (Size & ((1 << PageSh) - 1));
    }
    void allocPage(UPInt nb);

    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

class StrokeSorter
{
public:
    struct PathType
    {
        unsigned start;
        unsigned numVer;
    };

    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        unsigned char segType;
        bool      snapX;
        bool      snapY;
    };

    enum
    {
        NumVerMask  = 0x0FFFFFFF,
        VisitedFlag = 0x40000000,
        ClosedFlag  = 0x20000000
    };

    virtual void FinalizePath(unsigned closeFlag, unsigned, bool, bool);

private:
    virtual ~StrokeSorter();
    LinearHeap*                       pHeap;
    ArrayPaged<VertexType, 4, 16>     SrcVertices;
    ArrayPaged<PathType, 4, 16>       SrcPaths;
    UPInt                             unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    UPInt                             unkA0, unkA8, unkB0, unkB8, unkC0;
    unsigned                          LastVertex;
};

void StrokeSorter::FinalizePath(unsigned closeFlag, unsigned, bool, bool)
{
    if (SrcVertices.GetSize() > LastVertex+1)
    {
        PathType p = { LastVertex, (unsigned)SrcVertices.GetSize() - LastVertex };
        if (closeFlag)
            p.numVer |= ClosedFlag;
        SrcPaths.PushBack(p);
        LastVertex = (unsigned)SrcVertices.GetSize();
    }
    else
    {
        SrcVertices.CutAt(LastVertex);
    }
}

} // Render
} // Scaleform
}   // namespace f4m_142386a20

// @f4 0x142386ab0
// Scaleform::Render::Stroker::FinalizePath   render_stroker.h:193
namespace f4m_142386ac0 {
// Does nothing (an empty override or callback).
void Render_Stroker_FinalizePath()
{
}
}   // namespace f4m_142386ac0

// @f4 0x142387230
// Scaleform::Render::Stroker::GenerateStroke   render_stroker.cpp:107
namespace f4m_142387240 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp, Stroker::GenerateStroke
// src: PC_PDB_2019 0x142387240

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef float  CoordType;

struct StrokeVertex
{
    CoordType x, y, dist;
};

class TessBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void ClosePath();
    virtual void FinalizePath(unsigned a, unsigned b, bool c, bool d);
};

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e { PageShift = PageSh, PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    void Clear() { Size = 0; }
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
private:
    void*       pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
    void        Clear() { Path.Clear(); }
    bool        Render_StrokePath_ClosePath();
    UPInt GetVertexCount() const { return Path.GetSize(); }
    const StrokeVertex& GetVertexPrev(UPInt i) const
    {
        if(i == 0) i += Path.GetSize();
        return Path[i - 1];
    }
    const StrokeVertex& GetVertex(UPInt i) const { return Path[i]; }
    const StrokeVertex& GetVertexNext(UPInt i) const
    {
        if(++i >= Path.GetSize()) i -= Path.GetSize();
        return Path[i];
    }
private:
    ContainerType Path;
};

class Stroker
{
public:
    void Render_Stroker_calcJoin(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                       const StrokeVertex& v2, CoordType dx1, CoordType dy1);
    void Render_Stroker_calcCap(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                       CoordType d, int cap);
    void Render_Stroker_GenerateStroke(TessBase* tess);

    void*       vtbl_pad;
    void*       pHeap;
    StrokePath  Path;
    float       Width;
    int         LineJoin;
    int         StartLineCap;
    int         EndLineCap;
    float       MiterLimit;
    float       CurveTolerance;
    float       IntersectionEpsilon;
    bool        Closed;
};

void Stroker::Render_Stroker_GenerateStroke(TessBase* tess)
{
    if (!Closed)
    {
        Closed = Path.Render_StrokePath_ClosePath();
    }
    if(Path.GetVertexCount() > 1)
    {
        UPInt i;
        if(Closed)
        {
            for(i = 0; i < Path.GetVertexCount(); ++i)
            {
                Render_Stroker_calcJoin(tess,
                         Path.GetVertexPrev(i),
                         Path.GetVertex    (i),
                         Path.GetVertexNext(i),
                         Path.GetVertexPrev(i).dist,
                         Path.GetVertex    (i).dist);
            }
            tess->ClosePath();
            tess->FinalizePath(0, 1, false, false);
            for(i = Path.GetVertexCount(); i > 0; --i)
            {
                Render_Stroker_calcJoin(tess,
                         Path.GetVertexNext(i-1),
                         Path.GetVertex    (i-1),
                         Path.GetVertexPrev(i-1),
                         Path.GetVertex    (i-1).dist,
                         Path.GetVertexPrev(i-1).dist);
            }
            tess->ClosePath();
            tess->FinalizePath(0, 1, false, false);
        }
        else
        {
            Render_Stroker_calcCap(tess,
                    Path.GetVertex(0),
                    Path.GetVertex(1),
                    Path.GetVertex(0).dist,
                    StartLineCap);

            for(i = 1; i+1 < Path.GetVertexCount(); i++)
            {
                Render_Stroker_calcJoin(tess,
                         Path.GetVertexPrev(i),
                         Path.GetVertex    (i),
                         Path.GetVertexNext(i),
                         Path.GetVertexPrev(i).dist,
                         Path.GetVertex    (i).dist);
            }

            Render_Stroker_calcCap(tess,
                    Path.GetVertex(Path.GetVertexCount()-1),
                    Path.GetVertex(Path.GetVertexCount()-2),
                    Path.GetVertex(Path.GetVertexCount()-2).dist,
                    EndLineCap);

            for(i = Path.GetVertexCount()-2; i > 0; --i)
            {
                Render_Stroker_calcJoin(tess,
                         Path.GetVertexNext(i),
                         Path.GetVertex    (i),
                         Path.GetVertexPrev(i),
                         Path.GetVertex    (i).dist,
                         Path.GetVertexPrev(i).dist);
            }
            tess->ClosePath();
            tess->FinalizePath(0, 1, false, false);
        }
    }
    Path.Clear();
    Closed = false;
}

}}
}   // namespace f4m_142387240

// @f4 0x142387720
// Scaleform::Render::StrokeSorter::GetLastX   render_stroker.h:356
namespace f4m_142387730 {
struct FUN_142387730_Entry
{
    float    value;
    uint32_t unk04[3];
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_142387730_Deque
{
    float Render_StrokeSorter_GetLastX() const;

    uint8_t          unk00[0x18];
    uint64_t         count; // 0x18
    uint8_t          unkPad[0x10];
    FUN_142387730_Entry**   map;   // 0x30
};

float FUN_142387730_Deque::Render_StrokeSorter_GetLastX() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142387730

// @f4 0x142387750
// Scaleform::Render::Stroker::GetLastX   render_stroker.h:184
namespace f4m_142387760 {
// One 12-byte item of a block; the value read here is its first float.  src: reasoned name
struct Item12
{
    float m_fValue;           // 0x00
    uint8_t m_uiUnk04[0x08];  // 0x04
};

// A block of 16 items.  src: reasoned name
struct ItemBlock
{
    Item12 m_kItems[16];
};

// A counted array of item blocks.  src: reasoned name
struct ItemGrid
{
    uint8_t m_uiUnk000[0x18];
    uint64_t m_uiCount;      // 0x18
    uint8_t m_uiUnk020[0x30 - 0x20];
    ItemBlock** m_ppBlocks;  // 0x30
};

// Returns the value of the last item in the grid.  src: reasoned name
float GetLastValue(ItemGrid* pGrid)
{
    uint64_t i = pGrid->m_uiCount - 1;
    return pGrid->m_ppBlocks[i >> 4]->m_kItems[i & 0xF].m_fValue;
}
}   // namespace f4m_142387760

// @f4 0x142387780
// Scaleform::Render::StrokePath::GetLastY   render_stroker.h:85
namespace f4m_142387790 {
struct FUN_142387790_Entry
{
    float    first;
    float    value; // 0x04
    uint32_t unk08[1];
};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct FUN_142387790_Deque
{
    float Render_StrokePath_GetLastY() const;

    uint8_t          unk00[0x8];
    uint64_t         count; // 0x8
    uint8_t          unkPad[0x10];
    FUN_142387790_Entry**  map;   // 0x20
};

float FUN_142387790_Deque::Render_StrokePath_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142387790

// @f4 0x1423877b0
// Scaleform::Render::StrokeSorter::GetLastY   render_stroker.h:357
namespace f4m_1423877c0 {
struct FUN_1423877c0_Entry
{
    float    first;
    float    value; // 0x04
    uint32_t unk08[2];
};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct FUN_1423877c0_Deque
{
    float Render_StrokeSorter_GetLastY() const;

    uint8_t          unk00[0x18];
    uint64_t         count; // 0x18
    uint8_t          unkPad[0x10];
    FUN_1423877c0_Entry**  map;   // 0x30
};

float FUN_1423877c0_Deque::Render_StrokeSorter_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_1423877c0

// @f4 0x1423877e0
// Scaleform::Render::Stroker::GetLastY   render_stroker.h:185
namespace f4m_1423877f0 {
struct FUN_1423877f0_Entry
{
    float    first;
    float    value; // 0x04
    uint32_t unk08[1];
};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct FUN_1423877f0_Deque
{
    float Render_Stroker_GetLastY() const;

    uint8_t          unk00[0x18];
    uint64_t         count; // 0x18
    uint8_t          unkPad[0x10];
    FUN_1423877f0_Entry**  map;   // 0x30
};

float FUN_1423877f0_Deque::Render_Stroker_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_1423877f0

// @f4 0x142387810
// Scaleform::Render::StrokeSorter::GetMesh   render_stroker.h:370
namespace f4m_142387820 {
// Does nothing (an empty override or callback).
void Render_StrokeSorter_GetMesh()
{
}
}   // namespace f4m_142387820

// @f4 0x142387820
// Scaleform::Render::Stroker::GetMesh   render_stroker.h:200
namespace f4m_142387830 {
// Does nothing (an empty override or callback).
void Render_Stroker_GetMesh()
{
}
}   // namespace f4m_142387830

// @f4 0x142387830
// Scaleform::Render::StrokeSorter::GetMeshCount   render_stroker.h:367
namespace f4m_142387840 {
// Returns zero.
int Render_StrokeSorter_GetMeshCount() { return 0; }
}   // namespace f4m_142387840

// @f4 0x142387840
// Scaleform::Render::Stroker::GetMeshCount   render_stroker.h:197
namespace f4m_142387850 {
// Returns zero.
int Render_Stroker_GetMeshCount() { return 0; }
}   // namespace f4m_142387850

// @f4 0x142387850
// Scaleform::Render::StrokeSorter::GetMeshTriangleCount   render_stroker.h:369
namespace f4m_142387860 {
// Returns zero.
int Render_StrokeSorter_GetMeshTriangleCount() { return 0; }
}   // namespace f4m_142387860

// @f4 0x142387860
// Scaleform::Render::Stroker::GetMeshTriangleCount   render_stroker.h:199
namespace f4m_142387870 {
// Returns zero.
int Render_Stroker_GetMeshTriangleCount() { return 0; }
}   // namespace f4m_142387870

// @f4 0x142387870
// Scaleform::Render::StrokeSorter::GetMeshVertexCount   render_stroker.h:368
namespace f4m_142387880 {
// Returns zero.
int Render_StrokeSorter_GetMeshVertexCount() { return 0; }
}   // namespace f4m_142387880

// @f4 0x142387880
// Scaleform::Render::Stroker::GetMeshVertexCount   render_stroker.h:198
namespace f4m_142387890 {
// Returns zero.
int Render_Stroker_GetMeshVertexCount() { return 0; }
}   // namespace f4m_142387890

// @f4 0x142387890
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex,4,16>::GetSize   render_containers.h:220
namespace f4m_1423878a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayPaged_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423878a0

// @f4 0x1423878a0
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType,4,16>::GetSize   render_containers.h:220
namespace f4m_1423878b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayPaged_GetSize_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423878b0

// @f4 0x1423878b0
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::GetSize   render_containers.h:531
namespace f4m_1423878c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Render_ArrayUnsafe_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423878c0

// @f4 0x1423878c0
// Scaleform::Render::StrokeSorter::GetTrianglesI16   render_stroker.h:372
namespace f4m_1423878d0 {
// Does nothing (an empty override or callback).
void Render_StrokeSorter_GetTrianglesI16()
{
}
}   // namespace f4m_1423878d0

// @f4 0x1423878d0
// Scaleform::Render::Stroker::GetTrianglesI16   render_stroker.h:202
namespace f4m_1423878e0 {
// Does nothing (an empty override or callback).
void Render_Stroker_GetTrianglesI16()
{
}
}   // namespace f4m_1423878e0

// @f4 0x1423878e0
// Scaleform::Render::DashGenerator::GetVertex   render_stroker.cpp:965
namespace f4m_1423878f0 {
// src: PC_PDB_2019 0x1423878f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, enum values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (SegmentType)
        struct Math2D
        {
            enum SegmentType
            {
                Seg_MoveTo = 0,
                Seg_LineTo = 1,
                Seg_QuadTo = 2,
                Seg_CubicTo = 3,
                Seg_EndPath = 4
            };
        };

        // src: PDB 1.10.155 (VertexType and its members)
        class StrokeSorter
        {
        public:
            struct VertexType
            {
                float x;
                float y;
                float Dist;
                unsigned char segType;
                bool snapX;
                bool snapY;
            };
        };

        // src: PDB 1.10.155 (members, DashStatus, GetVertex)
        class DashGenerator
        {
        public:
            enum DashStatus
            {
                Status_Ready = 0,
                Status_Polyline = 1,
                Status_Stop = 2
            };

            unsigned int GetVertex(float* x, float* y);

            const float* pDashArray;
            unsigned int DashCount;
            float DashStart;
            unsigned int CurrDash;
            float CurrRest;
            float CurrDashStart;
            StrokeSorter::VertexType* Vertices;
            unsigned int VerCount;
            const StrokeSorter::VertexType* Ver1;
            const StrokeSorter::VertexType* Ver2;
            bool Closed;
            DashStatus Status;
            unsigned int SrcVertex;
        };

        unsigned int DashGenerator::GetVertex(float* x, float* y)
        {
            unsigned int command = Math2D::Seg_MoveTo;
            while (command != Math2D::Seg_EndPath)
            {
                switch (Status)
                {
                case Status_Ready:
                    // a dash pattern needs two entries and a path two points
                    if (DashCount < 2 || VerCount < 2)
                    {
                        command = Math2D::Seg_EndPath;
                        break;
                    }
                    Status = Status_Polyline;
                    SrcVertex = 1;
                    Ver1 = &Vertices[0];
                    Ver2 = &Vertices[1];
                    CurrRest = Ver1->Dist;
                    *x = Ver1->x;
                    *y = Ver1->y;
                    return Math2D::Seg_MoveTo;

                case Status_Polyline:
                    {
                        float left = pDashArray[CurrDash] - CurrDashStart;

                        // even dashes draw, odd ones are gaps
                        command = ((CurrDash & 1) != 0) ? Math2D::Seg_MoveTo : Math2D::Seg_LineTo;

                        if (CurrRest > left)
                        {
                            // the dash ends inside this edge: step to the next dash
                            CurrRest -= left;
                            ++CurrDash;
                            if (CurrDash >= DashCount)
                            {
                                CurrDash = 0;
                            }
                            CurrDashStart = 0;
                            *x = Ver2->x - (Ver2->x - Ver1->x) * CurrRest / Ver1->Dist;
                            *y = Ver2->y - (Ver2->y - Ver1->y) * CurrRest / Ver1->Dist;
                        }
                        else
                        {
                            // the edge ends inside this dash: step to the next edge
                            CurrDashStart += CurrRest;
                            *x = Ver2->x;
                            *y = Ver2->y;
                            ++SrcVertex;
                            Ver1 = Ver2;
                            CurrRest = Ver1->Dist;
                            if (Closed)
                            {
                                if (SrcVertex > VerCount)
                                {
                                    Status = Status_Stop;
                                }
                                else
                                {
                                    Ver2 = &Vertices[(SrcVertex >= VerCount) ? 0 : SrcVertex];
                                }
                            }
                            else
                            {
                                if (SrcVertex >= VerCount)
                                {
                                    Status = Status_Stop;
                                }
                                else
                                {
                                    Ver2 = &Vertices[SrcVertex];
                                }
                            }
                        }
                        return command;
                    }

                case Status_Stop:
                    command = Math2D::Seg_EndPath;
                    break;
                }
            }
            return Math2D::Seg_EndPath;
        }
    }
}
}   // namespace f4m_1423878f0

// @f4 0x142387ac0
// Scaleform::Render::StrokeSorter::GetVertexCount   render_stroker.h:366
namespace f4m_142387ad0 {
// Returns zero.
int Render_StrokeSorter_GetVertexCount() { return 0; }
}   // namespace f4m_142387ad0

// @f4 0x142387ad0
// Scaleform::Render::Stroker::GetVertexCount   render_stroker.h:196
namespace f4m_142387ae0 {
// Returns zero.
int Render_Stroker_GetVertexCount() { return 0; }
}   // namespace f4m_142387ae0

// @f4 0x142387ae0
// Scaleform::Render::StrokePath::GetVertexNext   render_stroker.h:113
namespace f4m_142387af0 {
struct Block
{
    uint8_t unknown000[0xc];
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint8_t unknown010[0x10];
    Block** blocks;
};

Block* Render_StrokePath_GetVertexNext(Container* container, uint64_t index)
{
    uint64_t size = container->count;
    ++index;
    if (index >= size)
    {
        index -= size;
    }
    uint64_t blockIndex = index >> 4;
    uint64_t slot = index & 0xf;
    Block* block = container->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142387af0

// @f4 0x142387b10
// Scaleform::Render::StrokePath::GetVertexPrev   render_stroker.h:97
namespace f4m_142387b20 {
struct Entry
{
    uint8_t unknown000[0xC];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t defaultIndex;
    uint8_t unknown010[0x10];
    Entry** blocks;

    Entry* Render_StrokePath_GetVertexPrev(uint64_t index);
};

Entry* Object::Render_StrokePath_GetVertexPrev(uint64_t index)
{
    if (index == 0)
    {
        index = defaultIndex;
    }
    return blocks[(index - 1) >> 4] + ((index - 1) & 0xf);
}
}   // namespace f4m_142387b20

// @f4 0x142387b40
// Scaleform::Render::StrokeSorter::GetVertices   render_stroker.h:371
namespace f4m_142387b50 {
// Returns zero.
int Render_StrokeSorter_GetVertices() { return 0; }
}   // namespace f4m_142387b50

// @f4 0x142387b50
// Scaleform::Render::Stroker::GetVertices   render_stroker.h:201
namespace f4m_142387b60 {
// Returns zero.
int Render_Stroker_GetVertices() { return 0; }
}   // namespace f4m_142387b60

// @f4 0x142387b60
// Scaleform::Render::StrokeSorter::IsClosed   render_stroker.h:390
namespace f4m_142387b70 {
uint32_t Render_StrokeSorter_IsClosed(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) >> 4) * 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) & 15)) * 8) + 0x4);
    return ((value3 >> 0x1d) & 1);
}
}   // namespace f4m_142387b70

// @f4 0x142387b90
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>::PopBack   render_containers.h:210
namespace f4m_142387ba0 {
// Stack-like container: storage and element count.
struct ValueStack
{
    void* data;
    size_t count;  // 0x08

    void Render_ArrayPaged_PopBack();
};

// Drops the top element, if any.
void ValueStack::Render_ArrayPaged_PopBack()
{
    if (count)
        --count;
}
}   // namespace f4m_142387ba0

// @f4 0x142387bb0
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex,4,16>::PopBack   render_containers.h:210
namespace f4m_142387bc0 {
struct Counter
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

void Render_ArrayPaged_PopBack_2(Counter* object)
{
    if (object->unknown008 != 0)
        --object->unknown008;
}
}   // namespace f4m_142387bc0

// @f4 0x142387bd0
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>::PushBack   render_containers.h:204
namespace f4m_142387be0 {
// A segmented array of pointers: 16 items per block.
struct BlockList142387be0 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Render_ArrayPaged_PushBack(void* const& item);
};
// Make room for block `block`.
void Render_ArrayPaged_allocPage_2(BlockList142387be0* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142387be0::Render_ArrayPaged_PushBack(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Render_ArrayPaged_allocPage_2(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142387be0

// @f4 0x142387c30
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex,4,16>::PushBack   render_containers.h:204
namespace f4m_142387c40 {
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

void Render_ArrayPaged_allocPage(Container* container, uint64_t index);

void Render_ArrayPaged_PushBack_2(Container* container, Element* source)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        Render_ArrayPaged_allocPage(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[index];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown004 = source->unknown004;
    dest->unknown008 = source->unknown008;
    ++container->count;
}
}   // namespace f4m_142387c40

// @f4 0x142387ca0
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType,4,16>::PushBack   render_containers.h:204
namespace f4m_142387cb0 {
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

void Render_ArrayPaged_allocPage_3(Object* object, uint64_t blockIndex);

void Render_ArrayPaged_PushBack_3(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Render_ArrayPaged_allocPage_3(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    block[slot] = *value;
    ++object->count;
}
}   // namespace f4m_142387cb0

// @f4 0x142387d10
// Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>::Resize   render_containers.h:511
namespace f4m_142387d20 {
extern "C" void* Render_LinearHeap_Alloc(void* self, uint64_t size);
extern "C" void* memset_f(void* dst, int val, uint64_t size);
extern "C" void* memcpy_f(void* dst, const void* src, uint64_t size);

struct Cls_142387d20 {
    void* data;
    uint64_t capacity;
    void* unk10;
};

extern "C" void Render_ArrayUnsafe_Resize(Cls_142387d20* self, uint64_t count)
{
    if (count > self->capacity) {
        void* old = self->data;
        uint64_t bytes = count << 4;
        void* mem = Render_LinearHeap_Alloc(old, bytes);
        memset_f(mem, 0, bytes);
        void* src = self->unk10;
        if (src != nullptr) {
            uint64_t copyBytes = self->capacity;
            if (copyBytes != 0) {
                copyBytes <<= 4;
                memcpy_f(mem, src, copyBytes);
            }
        }
        self->unk10 = mem;
        self->capacity = count;
        return;
    }
    self->capacity = count;
}
}   // namespace f4m_142387d20

// @f4 0x142387da0
// Scaleform::Render::Stroker::SetToleranceParam   render_stroker.cpp:92
namespace f4m_142387db0 {
// src: REASONED copies the observed fields in order.
void CopyDword4To4CAndCTo50(uint32_t* dest, const uint32_t* src) {
    dest[19] = src[1];
    dest[20] = src[3];
}
}   // namespace f4m_142387db0

// @f4 0x142387db0
// Scaleform::Render::StrokeSorter::Snap   render_stroker.cpp:728
namespace f4m_142387dc0 {
namespace Scaleform {
namespace Render {

template<class T, unsigned PageShift, unsigned PagePool>
class ArrayPaged {
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t index) { return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)]; }

private:
    void* pAllocator;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

class StrokeSorter {
public:
    void Snap(float offsetX, float offsetY);

private:
    struct VertexType {
        float x;
        float y;
        uint32_t attributes[2];
    };

    struct PathType {
        unsigned start;
        unsigned countAndFlags;
    };

    enum { PathVertexCountMask = 0x0FFFFFFF, PathClosed = 0x20000000 };

    unsigned char precedingMembers[0x78];
    ArrayPaged<VertexType, 4, 16> OutVertices;
    ArrayPaged<PathType, 4, 16> OutPaths;
};

// src: Shared symbol map, 0x142387dc0
void StrokeSorter::Snap(float offsetX, float offsetY)
{
    for (unsigned pathIndex = 0; pathIndex < OutPaths.GetSize(); ++pathIndex) {
        const PathType& path = OutPaths[pathIndex];
        const unsigned start = path.start;
        const unsigned count = path.countAndFlags & PathVertexCountMask;
        bool snapX = false;
        bool snapY = false;
        const VertexType* previous = &OutVertices[start];
        unsigned vertexIndex = 1;
        if (path.countAndFlags & PathClosed) {
            vertexIndex = 0;
            previous = &OutVertices[start + count - 1];
        }

        for (; vertexIndex < count; ++vertexIndex) {
            const VertexType* current = &OutVertices[start + vertexIndex];
            if (previous->x == current->x && previous->y != current->y)
                snapX = true;
            if (previous->y == current->y && previous->x != current->x)
                snapY = true;
            previous = current;
        }

        if (snapX && count) {
            unsigned index = start;
            for (size_t remaining = count; remaining; ++index, --remaining) {
                const float x = OutVertices[index].x;
                OutVertices[index].x = floorf(x < 0.0f ? x - 0.5f : x + 0.5f) + offsetX;
            }
        }
        if (snapY && count) {
            size_t remaining = count;
            for (unsigned index = start; remaining; ++index, --remaining) {
                const float y = OutVertices[index].y;
                OutVertices[index].y = floorf(y < 0.0f ? y - 0.5f : y + 0.5f) + offsetY;
            }
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142387dc0

// @f4 0x142388180
// Scaleform::Render::StrokeSorter::Sort   render_stroker.cpp:650
namespace f4m_142388190 {
namespace Scaleform {
namespace Render {

class LinearHeap {
public:
    void* Alloc(size_t bytes);
};

template <class T, unsigned PageShift, unsigned InitialPageCount>
class ArrayPaged {
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }

    void PushBack(const T& value)
    {
        const size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };

    void allocPage(size_t page);

    friend class StrokeSorter;

    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class T>
class ArrayUnsafe {
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Data[i]; }
    T* GetData() { return Data; }

    void Resize(size_t size)
    {
        if (size > Size) {
            T* data = static_cast<T*>(Heap->Alloc(size * sizeof(T)));
            memset(data, 0, size * sizeof(T));
            if (Data && Size)
                memcpy(data, Data, Size * sizeof(T));
            Data = data;
        }
        Size = size;
    }

private:
    LinearHeap* Heap;
    size_t Size;
    T* Data;
};

class StrokeSorter {
public:
    struct VertexType {
        float x;
        float y;
        unsigned segmentType;
        unsigned flags;
    };

    struct PathType {
        unsigned start;
        unsigned num;
    };

    struct SortedPathType {
        float x;
        float y;
        PathType* path;
    };

    virtual void AddVertex(float x, float y);
    virtual void FinalizePath(unsigned leftStyle, unsigned rightStyle, bool leftComplex, bool rightComplex);
    void Sort();

private:
    enum PathFlags {
        PathCountMask = 0x0fffffff,
        PathClosed = 0x20000000,
        PathVisited = 0x40000000
    };

    void appendPath(PathType* output, PathType* input);
    unsigned findNext(const PathType& path) const;

    LinearHeap* Heap;
    ArrayPaged<VertexType, 4, 16> SrcVertices;
    ArrayPaged<PathType, 4, 16> SrcPaths;
    ArrayUnsafe<SortedPathType> SortedPaths;
    ArrayPaged<VertexType, 4, 16> OutVertices;
    ArrayPaged<PathType, 4, 16> OutPaths;
    unsigned LastVertex;
};

bool Render_StrokeSorter_cmpPaths(const StrokeSorter::SortedPathType& left, const StrokeSorter::SortedPathType& right);

} // namespace Render

namespace Alg {

template <class Array, class Less>
void QuickSortSliced(Array& array, size_t start, size_t end, Less less);

} // namespace Alg

namespace Render {

// src: shared symbol map
void StrokeSorter::Sort()
{
    const size_t numPaths = SrcPaths.GetSize();
    for (size_t i = 0; i < numPaths; ++i) {
        const PathType path = SrcPaths[i];
        SrcPaths.PushBack(path);
    }

    SortedPaths.Resize(numPaths);
    for (size_t pathIndex = 0; pathIndex != numPaths;) {
        const VertexType& first = SrcVertices[SrcPaths[pathIndex].start];
        SortedPathType& sorted = SortedPaths[pathIndex];
        sorted.x = first.x;
        sorted.y = first.y;
        sorted.path = &SrcPaths[pathIndex];
        if (++pathIndex >= numPaths)
            break;
    }
    Alg::QuickSortSliced(SortedPaths, 0, SortedPaths.GetSize(), Render_StrokeSorter_cmpPaths);

    for (size_t i = 0; i < SortedPaths.GetSize(); ++i) {
        if ((i + SortedPaths.GetData())->path->num & PathVisited)
            continue;

        unsigned next = static_cast<unsigned>(i);
        PathType path = {0, 0};
        unsigned start;
        unsigned countAndFlags;
        do {
            SortedPaths[next & PathCountMask].path->num |= PathVisited;
            appendPath(&path, SortedPaths[next & PathCountMask].path);

            start = path.start;
            countAndFlags = path.num;
            const VertexType& first = OutVertices[start];
            const VertexType& last = OutVertices[start + ((countAndFlags & PathCountMask) - 1)];
            if (first.x == last.x && first.y == last.y)
                break;
            next = findNext(path);
        } while (next != static_cast<unsigned>(-1));

        const VertexType& first = OutVertices[start];
        const VertexType& last = OutVertices[start + ((countAndFlags & PathCountMask) - 1)];
        if (first.x == last.x && first.y == last.y)
            path.num = countAndFlags | PathClosed;
        const size_t page = OutPaths.Size >> 4;
        if (page >= OutPaths.NumPages) {
            if (page >= OutPaths.MaxPages) {
                if (OutPaths.Pages) {
                    PathType** pages = static_cast<PathType**>(
                        OutPaths.Heap->Alloc(2 * OutPaths.MaxPages * sizeof(PathType*)));
                    memcpy(pages, OutPaths.Pages, OutPaths.NumPages * sizeof(PathType*));
                    OutPaths.Pages = pages;
                    OutPaths.MaxPages *= 2;
                } else {
                    OutPaths.MaxPages = 16;
                    OutPaths.Pages = static_cast<PathType**>(OutPaths.Heap->Alloc(16 * sizeof(PathType*)));
                }
            }
            OutPaths.Pages[page] = static_cast<PathType*>(OutPaths.Heap->Alloc(16 * sizeof(PathType)));
            ++OutPaths.NumPages;
        }
        OutPaths.Pages[page][OutPaths.Size & 15] = path;
        ++OutPaths.Size;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142388190

// @f4 0x142388510
// Scaleform::Render::StrokeSorter::StretchTo   render_stroker.h:365
namespace f4m_142388520 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* Render_StrokeSorter_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_142388520

// @f4 0x142388530
// Scaleform::Render::Stroker::StretchTo   render_stroker.h:195
namespace f4m_142388540 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* Render_Stroker_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_142388540

// @f4 0x142388550
// Scaleform::Render::StrokeSorter::Transform   render_stroker.cpp:776
namespace f4m_142388560 {
struct Element
{
    uint8_t unknown000[0x4];
    uint8_t unknown004[0xc];
};

class Callback
{
public:
    virtual void unknown000();
    virtual void unknown008(Element* element, uint8_t* field);
};

class Container
{
public:
    void Render_StrokeSorter_Transform(Callback* callback);

    uint8_t unknown000[0x80];
    uint64_t count;
    uint8_t unknown088[0x10];
    Element** pages;
};

void Container::Render_StrokeSorter_Transform(Callback* callback)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        Element* element = &pages[index >> 4][index & 0xf];
        callback->unknown008(element, element->unknown004);
    }
}
}   // namespace f4m_142388560

// @f4 0x1423885c0
// Scaleform::Render::StrokeSorter::Transform   render_stroker.h:364
namespace f4m_1423885d0 {
// Does nothing (an empty override or callback).
void Render_StrokeSorter_Transform_2()
{
}
}   // namespace f4m_1423885d0

// @f4 0x1423885d0
// Scaleform::Render::Stroker::Transform   render_stroker.h:194
namespace f4m_1423885e0 {
// Does nothing (an empty override or callback).
void Render_Stroker_Transform()
{
}
}   // namespace f4m_1423885e0

// @f4 0x1423885e0
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>::allocPage   render_containers.h:250
namespace f4m_1423885f0 {
// Grows a pointer vector when the requested slot is out of range, then creates
// a fresh 128-byte element, stores it in that slot and returns it.
// The three sibling routines (0x142388690, 0x142388730) instantiate the same
// operation with larger element sizes (0xc0 and 0x100).

extern "C" void* Render_LinearHeap_Alloc(void* heap, uint64_t size);

struct AllocHeap {
    char unk00[8];
};

struct ElemVector {
    AllocHeap* heap;   // +0x00
    uint32_t   unk08;  // +0x08
    uint32_t   unk0C;  // +0x0C
    uint64_t   count;  // +0x10
    uint64_t   capacity; // +0x18
    void**     data;   // +0x20
};

void* Render_ArrayPaged_allocPage_2(ElemVector* self, uint64_t index)
{
    if (index >= self->capacity) {
        if (self->data) {
            void* grown = Render_LinearHeap_Alloc(self->heap, self->capacity * 16);
            memcpy(grown, self->data, self->count * 8);
            self->data = (void**)grown;
            self->capacity *= 2;
        } else {
            self->capacity = 16;
            self->data = (void**)Render_LinearHeap_Alloc(self->heap, 128);
        }
    }
    void* elem = Render_LinearHeap_Alloc(self->heap, 128);
    self->data[index] = elem;
    self->count++;
    return elem;
}
}   // namespace f4m_1423885f0

// @f4 0x142388680
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex,4,16>::allocPage   render_containers.h:250
namespace f4m_142388690 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0_142388690(uintptr_t* fields, size_t index) {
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
    void* entry = Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142388690

// @f4 0x142388720
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType,4,16>::allocPage   render_containers.h:250
namespace f4m_142388730 {
extern "C" {
void* Render_LinearHeap_Alloc(void* allocator, uint64_t size);
}

struct Array {
    void* allocator;
    uint64_t unk08;
    uint64_t count;
    uint64_t capacity;
    void** data;
};

void Render_ArrayPaged_allocPage_3(Array* self, uint64_t index)
{
    if (index >= self->capacity) {
        if (self->data != nullptr) {
            void* newData = Render_LinearHeap_Alloc(self->allocator, self->capacity * 16);
            memcpy(newData, self->data, self->count * 8);
            self->data = (void**)newData;
            self->capacity += self->capacity;
        } else {
            self->capacity = 16;
            self->data = (void**)Render_LinearHeap_Alloc(self->allocator, 128);
        }
    }
    void* value = Render_LinearHeap_Alloc(self->allocator, 256);
    self->data[index] = value;
    ++self->count;
}
}   // namespace f4m_142388730

// @f4 0x1423887c0
// Scaleform::Render::StrokeSorter::appendPath   render_stroker.cpp:606
namespace f4m_1423887d0 {
// src: PC_PDB_2019 0x1423887d0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, template arguments, helpers)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, PushBack, GetSize, operator[], allocPage, dataPtr)
        template <class T, unsigned Shift, unsigned Growth>
        class ArrayPaged
        {
        public:
            void PushBack(const T& value)
            {
                *dataPtr() = value;
                ++Size;
            }

            unsigned __int64 GetSize() const { return Size; }

            // the element's page is the index's high bits, its slot the low bits
            const T& operator[](unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }
            T& operator[](unsigned __int64 index) { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

        private:
            void allocPage(unsigned __int64 page);

            // the slot after the last element, with a new page when the last one is full
            T* dataPtr()
            {
                unsigned __int64 page = Size >> Shift;
                if (page >= NumPages)
                {
                    allocPage(page);
                }
                return Pages[page] + (Size & ((1 << Shift) - 1));
            }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0, size)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, VertexType, PathType, appendPath)
        class StrokeSorter : public TessBase
        {
        public:
            struct VertexType
            {
                float x;
                float y;
                float Dist;
                unsigned char segType;
                bool snapX;
                bool snapY;
            };

            struct PathType
            {
                unsigned int start;
                unsigned int numVer;
            };

        private:
            void appendPath(PathType* dst, PathType* src);

            LinearHeap* pHeap;
            ArrayPaged<VertexType, 4, 16> SrcVertices;
            uint8_t unknown038[0x40];
            ArrayPaged<VertexType, 4, 16> OutVertices;
        };

        // copies the source path's vertices to the end of the output, starting the destination path there when it
        // has none yet (its first vertex then comes from the source too)
        void StrokeSorter::appendPath(PathType* dst, PathType* src)
        {
            if (dst->numVer == 0)
            {
                dst->start = (unsigned int)OutVertices.GetSize();
                OutVertices.PushBack(SrcVertices[src->start]);
                ++dst->numVer;
            }
            unsigned int count = src->numVer & 0x0fffffff;   // the low 28 bits are the count
            for (unsigned int k = 1; k < count; ++k)
            {
                OutVertices.PushBack(SrcVertices[src->start + k]);
                ++dst->numVer;
            }
        }
    }
}
}   // namespace f4m_1423887d0

// @f4 0x1423888f0
// Scaleform::Render::Stroker::calcArc   render_stroker.cpp:224
namespace f4m_142388900 {
namespace Scaleform {
namespace Render {

class TessBase_142388900
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(float x, float y);
};

class Stroker_142388900 : public TessBase_142388900
{
public:
    char unk08[0x30];
    float Width;
    int LineJoin;
    int StartLineCap;
    int EndLineCap;
    float MiterLimit;
    float CurveTolerance;

private:
    void calcArc(TessBase_142388900* tess, float x, float y, float dx1, float dy1, float dx2, float dy2);
};

// src: PC_PDB_2019 0x142388900
void Stroker_142388900::calcArc(TessBase_142388900* tess, float x, float y, float dx1, float dy1, float dx2, float dy2)
{
    float a1 = atan2f(dy1, dx1);
    float a2 = atan2f(dy2, dx2);
    float da = acosf(Width / (Width + CurveTolerance * 0.25f)) * 2.0f;

    tess->unk20(x + dx1, y + dy1);
    if (a1 > a2)
        a2 += 6.2831855f;

    int n = int((a2 - a1) / da);
    da = (a2 - a1) / (n + 1);
    a1 += da;
    for (int i = 0; i < n; i++)
    {
        tess->unk20(x + cosf(a1) * Width, y + sinf(a1) * Width);
        a1 += da;
    }
    tess->unk20(x + dx2, y + dy2);
}

}
}
}   // namespace f4m_142388900

// @f4 0x142388ab0
// Scaleform::Render::Stroker::calcCap   render_stroker.cpp:351
namespace f4m_142388ac0 {
// src: PC_PDB_2019 0x142388ac0
// Scaleform::Render::Stroker::calcCap, from Scaleform/Render/Render_Stroker.cpp.

typedef size_t UPInt;

namespace Scaleform {
namespace Render {

typedef float CoordType;

class TessBase
{
public:
    virtual ~TessBase();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void AddVertex(CoordType x, CoordType y);
};

class StrokeVertex
{
public:
    CoordType x;
    CoordType y;
    CoordType dist;
};

class StrokePath
{
public:
    void*           pHeap;
    UPInt           Size;
    UPInt           NumPages;
    UPInt           MaxPages;
    StrokeVertex**  Pages;
};

class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };

    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};

namespace Math2D {
const CoordType Pi = (CoordType)3.14159265358979323846;
}

class Stroker : public TessBase
{
public:
    void calcCap(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                 CoordType len, StrokerTypes::LineCapType cap);

private:
    void*                           pHeap;
    StrokePath                      Path;
    CoordType                       Width;
    StrokerTypes::LineJoinType      LineJoin;
    StrokerTypes::LineCapType       StartLineCap;
    StrokerTypes::LineCapType       EndLineCap;
    CoordType                       MiterLimit;
    CoordType                       CurveTolerance;
    CoordType                       IntersectionEpsilon;
    bool                            Closed;
};

void Stroker::calcCap(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                      CoordType len, StrokerTypes::LineCapType cap)
{
    if (Width == 0)
    {
        tess->AddVertex(v0.x, v0.y);
        return;
    }

    CoordType dx1 = (v1.y - v0.y) / len;
    CoordType dy1 = (v0.x - v1.x) / len;
    CoordType dx2 = 0;
    CoordType dy2 = 0;

    dx1 *= Width;
    dy1 *= Width;

    if (cap != StrokerTypes::RoundCap)
    {
        if (cap == StrokerTypes::SquareCap)
        {
            dx2 = dy1;
            dy2 = dx1;
        }
        tess->AddVertex(v0.x - dx1 + dx2, v0.y - dy1 - dy2);
        tess->AddVertex(v0.x + dx1 + dx2, v0.y + dy1 - dy2);
    }
    else
    {
        CoordType a1 = atan2f(-dy1, -dx1);
        CoordType a2 = a1 + Math2D::Pi;
        CoordType da = acosf(Width / (Width + 0.25f * CurveTolerance)) * 2;
        int i;
        int n = int((a2 - a1) / da);
        da = (a2 - a1) / (n + 1);
        a1 += da;

        tess->AddVertex(v0.x - dx1, v0.y - dy1);
        for (i = 0; i < n; i++)
        {
            tess->AddVertex(v0.x + cosf(a1) * Width,
                            v0.y + sinf(a1) * Width);
            a1 += da;
        }
        tess->AddVertex(v0.x + dx1, v0.y + dy1);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142388ac0

// @f4 0x142388d40
// Scaleform::Render::Stroker::calcJoin   render_stroker.cpp:404
namespace f4m_142388d50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp, Stroker::calcJoin
// src: PC_PDB_2019 0x142388d50

namespace Scaleform { namespace Render {

typedef float CoordType;

class TessBase {
public:
    virtual ~TessBase();
    virtual void Clear();
    virtual CoordType GetLastX() const;
    virtual CoordType GetLastY() const;
    virtual void AddVertex(CoordType x, CoordType y);
};

struct StrokeVertex { float x, y, dist; };

struct StrokerTypes {
    enum LineJoinType { MiterJoin, MiterBevelJoin, RoundJoin, BevelJoin };
};

inline CoordType CrossProduct(const StrokeVertex& v1, const StrokeVertex& v2, const StrokeVertex& v)
{
    return (v.x - v2.x)*(v2.y - v1.y) - (v.y - v2.y)*(v2.x - v1.x);
}

inline bool Intersection(CoordType ax, CoordType ay, CoordType bx, CoordType by,
                         CoordType cx, CoordType cy, CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y, CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabsf(den) < epsilon)
        return false;
    CoordType u = na / den;
    *x = ax + u * (bx-ax);
    *y = ay + u * (by-ay);
    return true;
}

class Stroker : public StrokerTypes, public TessBase
{
public:
    void calcJoin(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                  const StrokeVertex& v2, CoordType len1, CoordType len2);
    void Render_Stroker_calcArc(TessBase* tess, CoordType x, CoordType y,
                       CoordType dx1, CoordType dy1, CoordType dx2, CoordType dy2);
    void Render_Stroker_calcMiter(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                       const StrokeVertex& v2, CoordType dx1, CoordType dy1,
                       CoordType dx2, CoordType dy2, LineJoinType lineJoin,
                       CoordType miterLimit, CoordType epsilon, CoordType dbevel);
private:
    void* pHeap;
    char Path[40];
    CoordType Width;
    LineJoinType LineJoin;
    int StartLineCap;
    int EndLineCap;
    CoordType MiterLimit;
    CoordType CurveTolerance;
    CoordType IntersectionEpsilon;
    bool Closed;
};

void Stroker::calcJoin(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                       const StrokeVertex& v2, CoordType len1, CoordType len2)
{
    if (Width == 0)
    {
        tess->AddVertex(v1.x, v1.y);
        return;
    }

    CoordType dx1, dy1, dx2, dy2;
    CoordType epsilon = (len1 + len2) * IntersectionEpsilon;

    dx1 = Width * (v1.y - v0.y) / len1;
    dy1 = Width * (v0.x - v1.x) / len1;
    dx2 = Width * (v2.y - v1.y) / len2;
    dy2 = Width * (v1.x - v2.x) / len2;

    if(CrossProduct(v0, v1, v2) > 0)
    {
        CoordType minLen = (len1 < len2) ? len1 : len2;
        Render_Stroker_calcMiter(tess, v0, v1, v2, dx1, dy1, dx2, dy2,
                      MiterBevelJoin, minLen / Width, epsilon, 0);
    }
    else
    {
        CoordType dx = (dx1 + dx2) / 2;
        CoordType dy = (dy1 + dy2) / 2;
        CoordType dbevel = sqrtf(dx * dx + dy * dy);
        LineJoinType lineJoin = LineJoin;
        if(lineJoin == RoundJoin || lineJoin == BevelJoin)
        {
            if((Width - dbevel) < CurveTolerance * (0.25f/2))
            {
                if(Intersection(v0.x + dx1, v0.y + dy1,
                                v1.x + dx1, v1.y + dy1,
                                v1.x + dx2, v1.y + dy2,
                                v2.x + dx2, v2.y + dy2,
                                &dx, &dy, epsilon))
                {
                    tess->AddVertex(dx, dy);
                }
                else
                {
                    tess->AddVertex(v1.x + dx1, v1.y + dy1);
                }
                return;
            }
        }

        switch(lineJoin)
        {
        case MiterJoin:
        case MiterBevelJoin:
            Render_Stroker_calcMiter(tess, v0, v1, v2, dx1, dy1, dx2, dy2,
                          lineJoin, MiterLimit, epsilon, dbevel);
            break;
        case RoundJoin:
            Render_Stroker_calcArc(tess, v1.x, v1.y, dx1, dy1, dx2, dy2);
            break;
        default:
            tess->AddVertex(v1.x + dx1, v1.y + dy1);
            tess->AddVertex(v1.x + dx2, v1.y + dy2);
            break;
        }
    }
}

}}
}   // namespace f4m_142388d50

// @f4 0x142389150
// Scaleform::Render::Stroker::calcMiter   render_stroker.cpp:258
namespace f4m_142389160 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp, Stroker::calcMiter (+ Render_Math2D.h Intersection, Distance)
// src: PC_PDB_2019 0x142389160

namespace Scaleform { namespace Render {

typedef float CoordType;

struct StrokeVertex { CoordType x; CoordType y; CoordType dist; };

class TessBase
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void AddVertex(CoordType x, CoordType y);
};

struct StrokerTypes
{
    enum LineJoinType { MiterJoin, MiterBevelJoin, RoundJoin, BevelJoin };
    enum LineCapType { ButtCap, SquareCap, RoundCap };
};

namespace Math2D {
inline bool Intersection(CoordType ax, CoordType ay, CoordType bx, CoordType by,
                         CoordType cx, CoordType cy, CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y, CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabs(den) < epsilon)
        return false;
    CoordType u = na / den;
    *x = ax + u * (bx-ax);
    *y = ay + u * (by-ay);
    return true;
}
inline CoordType Distance(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
}

class Stroker : public TessBase
{
public:
    typedef StrokerTypes::LineJoinType LineJoinType;
    enum { MiterBevelJoin = StrokerTypes::MiterBevelJoin };
    void*     pHeap;
    char      Path[40];
    CoordType Width;
    void calcMiter(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1, const StrokeVertex& v2,
                   CoordType dx1, CoordType dy1, CoordType dx2, CoordType dy2,
                   LineJoinType lineJoin, CoordType miterLimit, CoordType epsilon, CoordType dbevel);
};

void Stroker::calcMiter(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1, const StrokeVertex& v2,
                        CoordType dx1, CoordType dy1, CoordType dx2, CoordType dy2,
                        LineJoinType lineJoin, CoordType miterLimit, CoordType epsilon, CoordType dbevel)
{
    CoordType xi  = v1.x;
    CoordType yi  = v1.y;
    CoordType di  = 1;
    CoordType lim = Width * miterLimit;
    bool miterLimitExceeded = true;
    bool intersectionFailed = true;

    if(Math2D::Intersection(v0.x+dx1, v0.y+dy1, v1.x+dx1, v1.y+dy1,
                            v1.x+dx2, v1.y+dy2, v2.x+dx2, v2.y+dy2,
                            &xi, &yi, epsilon))
    {
        di = Math2D::Distance(v1.x, v1.y, xi, yi);
        if(di <= lim)
        {
            tess->AddVertex(xi, yi);
            miterLimitExceeded = false;
        }
        intersectionFailed = false;
    }
    else
    {
        CoordType x2 = v1.x + dx1;
        CoordType y2 = v1.y + dy1;
        if(((v0.x - x2)*dy1 - (v0.y - y2)*dx1 < 0.0) !=
           ((v2.x - x2)*dy1 - (v2.y - y2)*dx1 < 0.0))
        {
            tess->AddVertex(v1.x + dx1, v1.y + dy1);
            miterLimitExceeded = false;
        }
    }

    if(miterLimitExceeded)
    {
        switch(lineJoin)
        {
        case MiterBevelJoin:
            tess->AddVertex(v1.x + dx1, v1.y + dy1);
            tess->AddVertex(v1.x + dx2, v1.y + dy2);
            break;

        default:
            if(intersectionFailed)
            {
                tess->AddVertex(v1.x + dx1 - dy1 * miterLimit,
                                v1.y + dy1 + dx1 * miterLimit);
                tess->AddVertex(v1.x + dx2 + dy2 * miterLimit,
                                v1.y + dy2 - dx2 * miterLimit);
            }
            else
            {
                CoordType x1 = v1.x + dx1;
                CoordType y1 = v1.y + dy1;
                CoordType x2 = v1.x + dx2;
                CoordType y2 = v1.y + dy2;
                di = (lim - dbevel) / (di - dbevel);
                tess->AddVertex(x1 + (xi - x1) * di, y1 + (yi - y1) * di);
                tess->AddVertex(x2 + (xi - x2) * di, y2 + (yi - y2) * di);
            }
            break;
        }
    }
}

}}
}   // namespace f4m_142389160

// @f4 0x1423895a0
// Scaleform::Render::StrokeSorter::cmpPaths   render_stroker.h:408
namespace f4m_1423895b0 {
namespace Scaleform { namespace Render {

class StrokeSorter
{
public:
    struct SortedPathType
    {
        float firstKey, secondKey;
    };
};

} }

// Order of the paths in StrokeSorter::Sort: by the first key, equal ones by the second.
bool Render_StrokeSorter_cmpPaths(const Scaleform::Render::StrokeSorter::SortedPathType& left, const Scaleform::Render::StrokeSorter::SortedPathType& right)
{
    if (left.firstKey == right.firstKey)
        return left.secondKey < right.secondKey;
    return left.firstKey < right.firstKey;
}
}   // namespace f4m_1423895b0

// @f4 0x1423895d0
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>::dataPtr   render_containers.h:271
namespace f4m_1423895e0 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Render_ArrayPaged_allocPage_2(PagedStorage* storage, size_t pageIndex);

uint64_t* Render_ArrayPaged_dataPtr(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Render_ArrayPaged_allocPage_2(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_1423895e0

// @f4 0x142389610
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeVertex,4,16>::dataPtr   render_containers.h:271
namespace f4m_142389620 {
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

void Render_ArrayPaged_allocPage(Object* object, uint64_t blockIndex);

Element* Render_ArrayPaged_dataPtr_2(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Render_ArrayPaged_allocPage(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142389620

// @f4 0x142389660
// Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType,4,16>::dataPtr   render_containers.h:271
namespace f4m_142389670 {
class MemoryHeap;

// A 16-byte element of the paged array (16 elements per 256-byte page).
struct PagedArrayItem
{
    void* first;
    void* second;
};

// Scaleform-style ArrayPaged (PageShift 4) whose pages come from a heap.
struct PagedItemArray
{
    PagedArrayItem* GetNextFreeItem();
    void Render_ArrayPaged_allocPage_3(size_t pageIndex);

    MemoryHeap* heap;         // 00
    size_t size;              // 08
    size_t numPages;          // 10
    size_t maxPages;          // 18
    PagedArrayItem** pages;   // 20
};



// src: reasoned name: makes sure the page for index `size` exists (allocating it through the heap) and
// returns the slot one past the last element, as Scaleform's ArrayPaged does before a push.
PagedArrayItem* PagedItemArray::GetNextFreeItem()
{
    size_t pageIndex = size >> 4;
    if (pageIndex >= numPages) {
        Render_ArrayPaged_allocPage_3(pageIndex);
    }
    return pages[pageIndex] + (size & 15);
}
}   // namespace f4m_142389670

// @f4 0x1423896a0
// Scaleform::Render::StrokeSorter::findNext   render_stroker.cpp:627
namespace f4m_1423896b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423896b0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform { namespace Alg {
template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}
template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T> class ArrayUnsafe
{
public:
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const { return Array[i]; }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class StrokeSorter : public TessBase
{
    enum
    {
        NumVerMask  = 0x0FFFFFFF,
        VisitedFlag = 0x40000000,
        ClosedFlag  = 0x20000000
    };
    struct PathType
    {
        unsigned start;
        unsigned numVer;
    };
    struct SortedPathType
    {
        CoordType   x, y;
        PathType*   thisPath;
    };
public:
    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        UInt8     segType;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        AddVertex(CoordType x, CoordType y);
private:
    static bool cmpPaths(const SortedPathType& a, const SortedPathType& b)
    {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    }
    unsigned    findNext(const PathType& outPath) const;
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
    PathArrayType                   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    VertexArrayType                 OutVertices;
};
}}
namespace Scaleform { namespace Render {
unsigned StrokeSorter::findNext(const PathType& outPath) const
{
    const VertexType& end = OutVertices[outPath.start + (outPath.numVer & NumVerMask) - 1];
    SortedPathType find = { end.x, end.y };
    UPInt idx = Alg::LowerBound(SortedPaths, find, cmpPaths);
    for (; idx < SortedPaths.GetSize(); ++idx)
    {
        const SortedPathType& p2 = SortedPaths[idx];
        if (p2.x != find.x || p2.y != find.y)
        {
            break;
        }
        if ((p2.thisPath->numVer & VisitedFlag) == 0)
        {
            return (unsigned)idx;
        }
    }
    return ~0U;
}
}}
}   // namespace f4m_1423896b0
