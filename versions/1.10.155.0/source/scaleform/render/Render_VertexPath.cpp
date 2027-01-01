#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x14242f950
// Scaleform::Render::VertexPath::AddVertex   render_vertexpath.cpp:28
namespace f4m_14242f960 {
extern "C" void Render_ArrayPaged_allocPage(void* self, uint64_t count);

struct Cls_14242f960 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** unk20;
};

extern "C" void Render_VertexPath_AddVertex(Cls_14242f960* self, float a, float b)
{
    uint64_t rdi = self->unk10 >> 4;
    Cls_14242f960* rbx = reinterpret_cast<Cls_14242f960*>(reinterpret_cast<uint8_t*>(self) + 8);
    float pair[2];
    pair[0] = a;
    pair[1] = b;
    if (rdi >= rbx->unk10) {
        Render_ArrayPaged_allocPage(rbx, rdi);
    }
    uint32_t edx = static_cast<uint32_t>(rbx->unk08);
    void** rcx = rbx->unk20;
    uint64_t rax = *reinterpret_cast<uint64_t*>(pair);
    rcx = reinterpret_cast<void**>(rcx[rdi]);
    edx &= 0xf;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + static_cast<uint64_t>(edx) * 8) = rax;
    ++rbx->unk08;
}
}   // namespace f4m_14242f960

// @f4 0x14242f9d0
// Scaleform::Render::VertexPath::Clear   render_vertexpath.cpp:21
namespace f4m_14242f9e0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields20And18And10And28And48And40And38And50And58(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint32_t*>(fields + 88) = 0;
}
}   // namespace f4m_14242f9e0

// @f4 0x14242fa00
// Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic,2,4>::ClearAndRelease   render_containers.h:199
namespace f4m_14242fa10 {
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
}   // namespace f4m_14242fa10

// @f4 0x14242fa20
// Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic,4,16>::ClearAndRelease   render_containers.h:199
namespace f4m_14242fa30 {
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
}   // namespace f4m_14242fa30

// @f4 0x14242fa40
// Scaleform::Render::VertexPath::ClosePath   render_vertexpath.cpp:34
namespace f4m_14242fa50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_VertexPath.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14242fa50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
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
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
    float x,y;
};
struct PathBasic
{
};
class TessBase
{
};
class VertexPath : public TessBase
{
public:
    virtual void        ClosePath();
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
void VertexPath::ClosePath()
{
    if (Vertices.GetSize() - LastVertex > 2 &&
        (Vertices[LastVertex].x != Vertices.Back().x ||
         Vertices[LastVertex].y != Vertices.Back().y))
    {
        Vertices.PushBack(Vertices[LastVertex]);
    }
}
}}
}   // namespace f4m_14242fa50

// @f4 0x14242fb40
// Scaleform::Render::VertexPath::FinalizePath   render_vertexpath.cpp:44
namespace f4m_14242fb50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_VertexPath.cpp (VertexPath::FinalizePath)
// src: Scaleform GFx 4.3.28, Src/Render/Render_TessDefs.h (VertexPath, TessBase, VertexBasic, PathBasic)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_ArrayPaged.h (ArrayPagedBase accessors, PushBack, CutAt)

namespace Scaleform {

typedef size_t UPInt;

struct LinearHeap;

// The LH allocator holds the heap pointer; it is the first base, so the array starts 8 bytes in.
struct AllocatorBaseLH
{
    LinearHeap* Heap;
};

template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH {};

// Out-of-line page growth (ArrayPagedBase::allocatePage) for the paths array.
extern "C" void Render_ArrayPaged_allocPage_2(void* self, UPInt nb);

template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    void PushBack(const T& val)
    {
        *acquireDataPtr() = val;
        ++Size;
    }

    void CutAt(UPInt newSize)
    {
        if (newSize < Size)
        {
            Size = newSize;
        }
    }

    UPInt GetSize() const { return Size; }

    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    const T& At(UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& At(UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    const T& Back() const { return At(Size - 1); }
    T& Back() { return At(Size - 1); }

private:
    T* acquireDataPtr()
    {
        UPInt np = Size >> PageShift;
        if (np >= NumPages)
        {
            Render_ArrayPaged_allocPage_2(this, np);
        }
        return Pages[np] + (Size & PageMask);
    }

    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

template<class T, int PageSh = 6, int PtrPoolInc = 64, int SID = 2>
class ArrayPagedPOD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};

namespace Render {

struct VertexBasic
{
    float x, y;
};

struct PathBasic
{
    unsigned Start, Count;
};

struct Matrix2F
{
    float M[2][3];
};

class TessBase
{
public:
    virtual ~TessBase() {}
    virtual void        Clear() = 0;
    virtual float       GetLastX() const = 0;
    virtual float       GetLastY() const = 0;
    virtual void        AddVertex(float x, float y) = 0;
    virtual void        ClosePath() = 0;
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex) = 0;
    virtual void        Transform(const Matrix2F& m) = 0;
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2) = 0;
    virtual unsigned    GetVertexCount() const = 0;
    virtual unsigned    GetMeshCount() const = 0;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx) const = 0;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const = 0;
};

class VertexPath : public TessBase
{
public:
    typedef float CoordType;
    typedef VertexBasic VertexType;

    virtual void        Clear();
    virtual float       GetLastX() const { return Vertices.Back().x; }
    virtual float       GetLastY() const { return Vertices.Back().y; }
    virtual void        AddVertex(float x, float y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);

    virtual void        Transform(const Matrix2F&) {}
    virtual Matrix2F    StretchTo(float, float, float, float) { Matrix2F m; return m; }

    virtual unsigned    GetVertexCount() const { return 0; }
    virtual unsigned    GetMeshCount() const { return 0; }
    virtual unsigned    GetMeshVertexCount(unsigned) const { return 0; }
    virtual unsigned    GetMeshTriangleCount(unsigned) const { return 0; }

private:
    ArrayPagedPOD<VertexBasic, 4, 16>  Vertices;
    ArrayPagedPOD<PathBasic, 2, 4>     Paths;
    unsigned                           LastVertex;
};

void VertexPath::FinalizePath(unsigned, unsigned, bool, bool)
{
    if (Vertices.GetSize() - LastVertex < 3)
    {
        Vertices.CutAt(LastVertex);
    }
    else
    {
        PathBasic p = { LastVertex, (unsigned)Vertices.GetSize() - LastVertex };
        Paths.PushBack(p);
        LastVertex = (unsigned)Vertices.GetSize();
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14242fb50

// @f4 0x14242fbd0
// Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic,2,4>::PushBack   render_containers.h:204
namespace f4m_14242fbe0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    uint64_t** blocks;
};

void Render_ArrayPaged_allocPage_2(Object* object, uint64_t blockIndex);

void Render_ArrayPaged_PushBack(Object* object, uint64_t* value)
{
    uint64_t blockIndex = object->count >> 2;
    if (blockIndex >= object->capacity)
        Render_ArrayPaged_allocPage_2(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 3;
    object->blocks[blockIndex][slot] = *value;
    ++object->count;
}
}   // namespace f4m_14242fbe0

// @f4 0x14242fc30
// Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic,4,16>::PushBack   render_containers.h:204
namespace f4m_14242fc40 {
// A segmented array of pointers: 16 items per block.
struct BlockList14242fc40 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void Render_ArrayPaged_PushBack_2(void* const& item);
};
// Make room for block `block`.
void Render_ArrayPaged_allocPage(BlockList14242fc40* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList14242fc40::Render_ArrayPaged_PushBack_2(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        Render_ArrayPaged_allocPage(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_14242fc40

// @f4 0x14242fc90
// Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic,2,4>::allocPage   render_containers.h:250
namespace f4m_14242fca0 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize20_14242fca0(uintptr_t* fields, size_t index) {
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
}   // namespace f4m_14242fca0

// @f4 0x14242fd30
// Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic,4,16>::allocPage   render_containers.h:250
namespace f4m_14242fd40 {
extern void* Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize80_14242fd40(uintptr_t* fields, size_t index) {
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
}   // namespace f4m_14242fd40

// @f4 0x14242fdd0
// Scaleform::Render::ArrayPaged<Scaleform::Render::PathBasic,2,4>::dataPtr   render_containers.h:271
namespace f4m_14242fde0 {
struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void Render_ArrayPaged_allocPage_2(Object* object, uint64_t blockIndex);

Element* Render_ArrayPaged_dataPtr(Object* object)
{
    uint64_t blockIndex = object->count >> 2;
    if (blockIndex >= object->capacity)
    {
        Render_ArrayPaged_allocPage_2(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 3;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14242fde0

// @f4 0x14242fe10
// Scaleform::Render::ArrayPaged<Scaleform::Render::VertexBasic,4,16>::dataPtr   render_containers.h:271
namespace f4m_14242fe20 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void Render_ArrayPaged_allocPage(PagedStorage* storage, size_t pageIndex);

uint64_t* Render_ArrayPaged_dataPtr_2(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        Render_ArrayPaged_allocPage(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14242fe20
