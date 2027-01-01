#include "f4_common.h"


// @f4 0x142451270
// Scaleform::Render::RectPacker::RectPacker   render_rectpacker.cpp:31
namespace f4m_142451280 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And4And20And28And30And38And48And50And58And60And70And78And80And88And98AndA0AndA8AndB0AndC0AndC8AndD0AndD8(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0x400;
    *reinterpret_cast<uint32_t*>(fields + 4) = 0x400;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint64_t*>(fields + 112) = 0;
    *reinterpret_cast<uint64_t*>(fields + 120) = 0;
    *reinterpret_cast<uint64_t*>(fields + 128) = 0;
    *reinterpret_cast<uint64_t*>(fields + 136) = 0;
    *reinterpret_cast<uint64_t*>(fields + 152) = 0;
    *reinterpret_cast<uint64_t*>(fields + 160) = 0;
    *reinterpret_cast<uint64_t*>(fields + 168) = 0;
    *reinterpret_cast<uint64_t*>(fields + 176) = 0;
    *reinterpret_cast<uint64_t*>(fields + 192) = 0;
    *reinterpret_cast<uint64_t*>(fields + 200) = 0;
    *reinterpret_cast<uint64_t*>(fields + 208) = 0;
    *reinterpret_cast<uint64_t*>(fields + 216) = 0;
    return fields;
}
}   // namespace f4m_142451280

// @f4 0x142451440
// Scaleform::Render::RectPacker::GetNumBytes   render_rectpacker.cpp:35
namespace f4m_142451450 {
// The object whose element counts determine the total size.  src: reasoned name
struct SizedObject {
    unsigned char pad00[0x28];  // 0x028
    uint64_t f28;               // 0x028
    uint64_t f30;               // 0x030
    unsigned char pad38[0x18];  // 0x038
    uint64_t f50;               // 0x050
    uint64_t f58;               // 0x058
    unsigned char pad60[0x18];  // 0x060
    uint64_t f78;               // 0x078
    uint64_t f80;               // 0x080
    unsigned char pad88[0x18];  // 0x088
    uint64_t fA0;               // 0x0a0
    uint64_t fA8;               // 0x0a8
    unsigned char padB0[0x18];  // 0x0b0
    uint64_t fC8;               // 0x0c8
    uint64_t fD0;               // 0x0d0
};

// Total size of the object's arrays.  src: reasoned name
uint64_t Render_RectPacker_GetNumBytes(SizedObject* self)
{
    return (16 * (self->f78 + 2 * (self->fC8 + 28 * self->fA0 + 12 * (self->f28 + self->f50)))
            + self->fD0 + self->fA8 + self->f80 + self->f58 + self->f30) * 8;
}
}   // namespace f4m_142451450

// @f4 0x1424514b0
// Scaleform::Render::RectPacker::Pack   render_rectpacker.cpp:45
namespace f4m_1424514c0 {
namespace Scaleform { namespace Render {

extern "C" void Scaleform_ArrayPagedBase_allocatePage(void* arr, size_t page);
template <class T, int Shift>
struct ArrayPagedLH {
    void* Reserved;
    size_t Size;
    size_t MaxPages;
    size_t PageSizeCap;
    T** Pages;
    void Clear() { Size = 0; }
    T& operator[](size_t i) const { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }
    void PushBack(const T& v);
    void allocatePage(size_t page);
};
extern "C" void Scaleform_ArrayPagedBase_allocatePage(void* arr, size_t page);
extern "C" void Scaleform_ArrayPagedBase_allocatePage_2(void* arr, size_t page);

class RectPacker {
public:
    struct RectType { unsigned w, h, id; };
    struct NodeType {
        unsigned Parent[2];
        unsigned w, h;
        int Split[2];
        int Flags;
    };
    struct PackType { unsigned Start, Count; };

    void Pack();
private:
    void packRects(unsigned, unsigned);
    void emitPacked();
public:

    unsigned Width, Height, NumPacked, MinWidth, MinHeight;
    char pad[4];
    ArrayPagedLH<RectType, 8> SrcRects;
    ArrayPagedLH<RectType, 8> PackedRects;
    ArrayPagedLH<PackType, 4> Packs;
    ArrayPagedLH<NodeType, 8> PackTree;
    char rest[224 - 184];
};

extern "C" void Scaleform_Alg_QuickSortSliced(void* arr, size_t b, size_t e, bool (*cmp)(const RectPacker::RectType&, const RectPacker::RectType&));
extern "C" bool Render_RectPacker_cmpRects(const RectPacker::RectType&, const RectPacker::RectType&);

template <class T, int Shift>
void ArrayPagedLH<T, Shift>::PushBack(const T& v)
{
    size_t page = Size >> Shift;
    if (page >= MaxPages)
        allocatePage(page);
    Pages[page][Size & ((1 << Shift) - 1)] = v;
    Size++;
}

template <> inline void ArrayPagedLH<RectPacker::NodeType, 8>::allocatePage(size_t page) { Scaleform_ArrayPagedBase_allocatePage(this, page); }
template <> inline void ArrayPagedLH<RectPacker::PackType, 4>::allocatePage(size_t page) { Scaleform_ArrayPagedBase_allocatePage_2(this, page); }

template <class A, class F>
__forceinline void QuickSort(A& arr, F cmp) { Scaleform_Alg_QuickSortSliced(&arr, 0, arr.Size, cmp); }

// src: PC_PDB_2019 0x1424514c0
void RectPacker::Pack()
{
    PackedRects.Clear();
    Packs.Clear();
    PackTree.Clear();
    if (SrcRects.Size) {
        QuickSort(SrcRects, Render_RectPacker_cmpRects);
        MinWidth = SrcRects[SrcRects.Size - 1].w;
        MinHeight = SrcRects[SrcRects.Size - 1].h;
        NumPacked = 0;
        do {
            unsigned before = NumPacked;
            NodeType n = { { 0, 0 }, Width, Height, { -1, -1 }, -1 };
            PackTree.Clear();
            PackTree.PushBack(n);
            packRects(0, 0);
            if (NumPacked > before) {
                PackType p;
                p.Start = (unsigned)PackedRects.Size;
                emitPacked();
                p.Count = (unsigned)PackedRects.Size - p.Start;
                Packs.PushBack(p);
            }
        } while (NumPacked < SrcRects.Size);
    }
}

}}
}   // namespace f4m_1424514c0

// @f4 0x1424518e0
// Scaleform::Render::RectPacker::cmpRects   render_rectpacker.h:109
namespace f4m_1424518f0 {
namespace Scaleform { namespace Render {

class RectPacker
{
public:
    struct RectType
    {
        unsigned x;
        unsigned y;
        unsigned id;
    };
};

// src: reasoned name (RectPacker::Pack sorts the rectangles with it: tallest first, then widest)
bool RectGreater(const RectPacker::RectType& a, const RectPacker::RectType& b)
{
    if (b.y != a.y)
        return b.y < a.y;
    return b.x < a.x;
}

} }
}   // namespace f4m_1424518f0

// @f4 0x142451900
// Scaleform::Render::RectPacker::emitPacked   render_rectpacker.cpp:139
namespace f4m_142451910 {
namespace Scaleform {

template <class T, int Count>
struct AllocatorPagedLH_POD {};

template <class T, unsigned S, unsigned PageSize, class Allocator>
class ArrayPagedBase
{
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t i) const { return Pages[i >> S][i & ((1u << S) - 1)]; }
    void PushBack(const T& val)
    {
        size_t pageIdx = Size >> S;
        if (pageIdx >= NumPages)
            allocatePage(pageIdx);
        Pages[pageIdx][Size & ((1u << S) - 1)] = val;
        ++Size;
    }

private:
    void allocatePage(size_t pageIdx);

protected:
    size_t MaxPages;        // 0x00
    size_t Size;            // 0x08
    size_t NumPages;        // 0x10
    size_t Reserved;        // 0x18
    T** Pages;              // 0x20
};

template <class T, unsigned S, unsigned PageSize, int Alloc>
class ArrayPagedLH_POD : public ArrayPagedBase<T, S, PageSize, AllocatorPagedLH_POD<T, Alloc> >
{
};

namespace Render {

class RectPacker
{
public:
    struct RectType
    {
        unsigned int x, y, id;
    };
    struct NodeType
    {
        unsigned int x, y;
        unsigned int pad08, pad0c;
        unsigned int id;
        unsigned int pad14, pad18;
    };
    struct PackType {};

    unsigned int Width;
    unsigned int Height;
    unsigned int NumPacked;
    unsigned int MinWidth;
    unsigned int MinHeight;
    unsigned int pad14;
    ArrayPagedLH_POD<RectType, 8, 64, 2> SrcRects;
    ArrayPagedLH_POD<RectType, 8, 64, 2> PackedRects;
    ArrayPagedLH_POD<PackType, 4, 16, 2> Packs;
    ArrayPagedLH_POD<NodeType, 8, 64, 2> PackTree;
    ArrayPagedLH_POD<unsigned int, 6, 64, 2> Failed;

private:
    void emitPacked();
};

// src: PC_PDB_2019 0x142451910
void RectPacker::emitPacked()
{
    for (size_t i = 0; i < PackTree.GetSize(); ++i)
    {
        const NodeType& node = PackTree[i];
        if (node.id != 0xffffffff)
        {
            RectType r;
            r.x = node.x;
            r.y = node.y;
            r.id = node.id;
            PackedRects.PushBack(r);
        }
    }
}

}}
}   // namespace f4m_142451910

// @f4 0x1424519d0
// Scaleform::Render::RectPacker::packRects   render_rectpacker.cpp:84
namespace f4m_1424519e0 {
namespace Scaleform {
template <class T, unsigned PageShift> class PagedStorage {
public:
    size_t GetSize() const { return Size; }

    T& operator[](size_t index)
    {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

private:
    void* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

namespace Render {
class RectPacker {
private:
    struct RectType {
        unsigned w, h, id;
    };

    struct NodeType {
        unsigned x, y, w, h;
        unsigned rectIndex, left, right;
    };

    void packRects(unsigned nodeIndex, unsigned firstRect);
    void splitSpace(unsigned nodeIndex, const RectType& rect);

    enum : unsigned { PackedFlag = 0x80000000u };

    unsigned Width, Height;
    unsigned NumPacked;
    unsigned MinWidth, MinHeight;
    PagedStorage<RectType, 8> Rects;
    PagedStorage<RectType, 8> PackedRects;
    PagedStorage<uint64_t, 4> Packs;
    PagedStorage<NodeType, 8> Nodes;
};

// src: PC_PDB_2019 0x1424519e0
void RectPacker::packRects(unsigned nodeIndex, unsigned firstRect)
{
    NodeType* node = &Nodes[nodeIndex];
    while (node->w >= MinWidth && node->h >= MinHeight) {
        size_t rectIndex = firstRect;
        RectType* rect;
        for (;; ++rectIndex) {
            if (rectIndex >= Rects.GetSize())
                return;
            rect = &Rects[rectIndex];
            if (!(rect->id & PackedFlag) && rect->w <= node->w && rect->h <= node->h)
                break;
        }
        splitSpace(nodeIndex, *rect);
        rect->id |= PackedFlag;
        ++NumPacked;
        firstRect = static_cast<unsigned>(rectIndex);
        packRects(node->left, firstRect);
        nodeIndex = node->right;
        node = &Nodes[nodeIndex];
    }
}
} }
}   // namespace f4m_1424519e0

// @f4 0x142451ae0
// Scaleform::Render::RectPacker::splitSpace   render_rectpacker.cpp:111
namespace f4m_142451af0 {
// src: PC_PDB_2019 0x142451af0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, GetSize, operator[], acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

        unsigned __int64 GetSize() const { return Size; }

        T& operator[](unsigned __int64 i) { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, nested types, splitSpace)
        class RectPacker
        {
        public:
            struct RectType
            {
                unsigned int x;
                unsigned int y;
                unsigned int Id;
            };

            struct PackType
            {
                uint8_t unknown000[0x8];
            };

            struct NodeType
            {
                unsigned int x;
                unsigned int y;
                unsigned int Width;
                unsigned int Height;
                unsigned int Id;
                unsigned int Node1;
                unsigned int Node2;
            };

        private:
            void splitSpace(unsigned int nodeIdx, const RectType& rect);

            unsigned int Width;
            unsigned int Height;
            unsigned int NumPacked;
            unsigned int MinWidth;
            unsigned int MinHeight;
            ArrayPagedLH_POD<RectType, 8, 64, 2> SrcRects;
            ArrayPagedLH_POD<RectType, 8, 64, 2> PackedRects;
            ArrayPagedLH_POD<PackType, 4, 16, 2> Packs;
            ArrayPagedLH_POD<NodeType, 8, 64, 2> PackTree;
            ArrayPagedLH_POD<unsigned int, 6, 64, 2> Failed;
        };

        void RectPacker::splitSpace(unsigned int nodeIdx, const RectType& rect)
        {
            // the free area is cut in two along the stored rectangle: the part to its right and the part below it
            NodeType& area = PackTree[nodeIdx];
            NodeType node1 = area;
            NodeType node2 = area;

            node1.x += rect.x;
            node1.Height = rect.y;
            node1.Width -= rect.x;
            node2.y += rect.y;
            node2.Height -= rect.y;

            PackTree.PushBack(node1);
            PackTree.PushBack(node2);

            // the node now holds the stored rectangle, with the two new areas as its children
            area.Width = rect.x;
            area.Height = rect.y;
            area.Id = rect.Id;
            area.Node1 = (unsigned int)PackTree.GetSize() - 2;
            area.Node2 = (unsigned int)PackTree.GetSize() - 1;
        }
    }
}
}   // namespace f4m_142451af0
