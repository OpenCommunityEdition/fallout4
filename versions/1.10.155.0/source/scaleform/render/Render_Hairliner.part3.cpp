#include "f4_common.h"
#include <cstddef>
#include <cstdint>
#include <math.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14238fa90
// Scaleform::Render::Math2D::TurnRatio<Scaleform::Render::Hairliner::OutVertexType,Scaleform::Render::Hairliner::OutVertexType,Scaleform::Render::Hairliner::OutVertexType>   render_math2d.h:219
namespace f4m_14238faa0 {
// Scaleform::Render::Math2D::TurnRatio<OutVertexType,OutVertexType,OutVertexType> // src: PDB 1.10.155
struct OutVertexType
{
    float x;
    float y;
    unsigned int alpha;
};

float Render_Math2D_TurnRatio(const OutVertexType* v1, const OutVertexType* v2, const OutVertexType* v3, float len1, float len2)
{
    float dx1 = v2->x - v1->x;
    float dy1 = v2->y - v1->y;
    float dx2 = v3->x - v2->x;
    float dy2 = v3->y - v2->y;
    float ratio = (dy2 * dy1 + dx2 * dx1) / (len1 * len2 * 2.0f);
    if (dx2 * dy1 > dy2 * dx1)
        ratio = 1.0f - ratio;
    return ratio - 0.5f;
}
}   // namespace f4m_14238faa0

// @f4 0x14238fc80
// Scaleform::Render::Hairliner::Hairliner   render_hairliner.cpp:60
namespace f4m_14238fc90 {
extern const uint8_t DAT_142f00710[];

// A list that keeps the allocator it was created with.
struct List_14238fc90
{
    void* allocator;   // 0x00
    void* unk08;       // 0x08
    uint64_t unk10;    // 0x10
    uint64_t unk18;    // 0x18
    uint64_t unk20;    // 0x20
};

// Gives a list its allocator and empties it.
static inline void InitList(List_14238fc90& list, void* allocator)
{
    list.allocator = allocator;
    list.unk08 = 0;
    list.unk10 = 0;
    list.unk18 = 0;
    list.unk20 = 0;
}

// The object this function sets up: an allocator, two tuning values, fifteen lists that keep the allocator and a
// bounding range reset to empty.
struct Object_14238fc90
{
    const void* vtable;          // 0x000
    void* allocator;             // 0x008
    uint32_t unk010;             // 0x010
    float unk014;                // 0x014
    float unk018;                // 0x018
    List_14238fc90 unk020;       // 0x020
    List_14238fc90 unk048;       // 0x048
    List_14238fc90 unk070;       // 0x070
    List_14238fc90 unk098;       // 0x098
    uint32_t unk0c0;             // 0x0c0
    List_14238fc90 unk0c8;       // 0x0c8
    List_14238fc90 unk0f0;       // 0x0f0
    List_14238fc90 unk118;       // 0x118
    List_14238fc90 unk140;       // 0x140
    List_14238fc90 unk168;       // 0x168
    uint64_t unk190;             // 0x190
    float unk198[6];             // 0x198: a range, minimum and maximum
    List_14238fc90 unk1b0;       // 0x1b0
    List_14238fc90 unk1d8;       // 0x1d8
    List_14238fc90 unk200;       // 0x200
    List_14238fc90 unk228;       // 0x228
    List_14238fc90 unk250;       // 0x250
    List_14238fc90 unk278;       // 0x278
};

// Sets up the object with the given allocator.
Object_14238fc90* Render_Hairliner_ctor(Object_14238fc90* self, void* allocator)
{
    self->allocator = allocator;
    self->unk014 = 0.01f;
    self->unk018 = 0.5f;
    self->vtable = DAT_142f00710;
    self->unk010 = 0;
    InitList(self->unk020, allocator);
    InitList(self->unk048, allocator);
    InitList(self->unk070, allocator);
    InitList(self->unk098, allocator);
    self->unk0c0 = 0;
    InitList(self->unk0c8, allocator);
    InitList(self->unk0f0, allocator);
    InitList(self->unk118, allocator);
    InitList(self->unk140, allocator);
    InitList(self->unk168, allocator);
    self->unk190 = 0;
    self->unk198[0] = -1.0e30f;
    self->unk198[1] = -1.0e30f;
    self->unk198[2] = 1.0e30f;
    self->unk198[3] = 1.0e30f;
    self->unk198[4] = -1.0e30f;
    self->unk198[5] = -1.0e30f;
    InitList(self->unk1b0, allocator);
    InitList(self->unk1d8, allocator);
    InitList(self->unk200, allocator);
    InitList(self->unk228, allocator);
    InitList(self->unk250, allocator);
    InitList(self->unk278, allocator);
    return self;
}
}   // namespace f4m_14238fc90

// @f4 0x1423900e0
// Scaleform::Render::Hairliner::`scalar deleting destructor'
namespace f4m_1423900f0 {
void op_delete(void *object);

extern void *DAT_142eeade0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Render_Hairliner_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eeade0;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1423900f0

// @f4 0x142390110
// Scaleform::Render::Hairliner::AddVertex   render_hairliner.h:251
namespace f4m_142390120 {
extern "C" void Render_ArrayPaged_allocPage(void* self, uint64_t count);

struct Cls_142390120 {
    uint8_t unk00[0x48];
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void** unk60;
};

extern "C" void Render_Hairliner_AddVertex(Cls_142390120* self, float a, float b)
{
    uint64_t rdi = self->unk50 >> 4;
    Cls_142390120* rbx = reinterpret_cast<Cls_142390120*>(reinterpret_cast<uint8_t*>(self) + 0x48);
    float pair[2];
    pair[0] = a;
    pair[1] = b;
    if (rdi >= *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x10)) {
        Render_ArrayPaged_allocPage(rbx, rdi);
    }
    uint32_t edx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 8);
    void** rcx = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
    uint64_t rax = *reinterpret_cast<uint64_t*>(pair);
    void* slot = rcx[rdi];
    edx &= 0xf;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(slot) + static_cast<uint64_t>(edx) * 8) = rax;
    ++*reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8);
}
}   // namespace f4m_142390120

// @f4 0x142390210
// Scaleform::Render::Hairliner::Clear   render_hairliner.cpp:64
namespace f4m_142390220 {
extern void Render_LinearHeap_ClearAndRelease(void* owner);

struct BoundsTableEntry142390220 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void Reset()
    {
        unk18 = 0;
        unk10 = 0;
        unk08 = 0;
        unk20 = 0;
    }
};

struct BoundsTable142390220 {
    void* vtable;
    void* owner;
    char pad10[0x10];
    BoundsTableEntry142390220 entriesA[4];
    int unkC0;
    BoundsTableEntry142390220 entriesB[5];
    void* unk190;
    char pad198[0x8];
    float minX;
    float minY;
    float maxX;
    float maxY;
    BoundsTableEntry142390220 entriesC[6];
};

// src: no supportable name found (no RTTI, strings or named callers); clears every entry and the bounds, then hands off to the owner
void Render_Hairliner_Clear(BoundsTable142390220* set)
{
    for (int i = 0; i < 4; ++i) {
        set->entriesA[i].Reset();
    }
    set->unkC0 = 0;
    for (int i = 0; i < 5; ++i) {
        set->entriesB[i].Reset();
    }
    set->unk190 = 0;
    for (int i = 0; i < 6; ++i) {
        set->entriesC[i].Reset();
    }
    set->minX = 1e30f;
    set->minY = 1e30f;
    set->maxX = -1e30f;
    set->maxY = -1e30f;
    Render_LinearHeap_ClearAndRelease(set->owner);
}
}   // namespace f4m_142390220

// @f4 0x142390520
// Scaleform::Render::Hairliner::ClosePath   render_hairliner.cpp:209
namespace f4m_142390530 {
struct RingDeque_142390530;
void Render_ArrayPaged_allocPage(RingDeque_142390530* self, uint64_t block);

struct RingDeque_142390530
{
    const uint64_t& At(uint64_t index) const
    {
        return map[index >> 4][index & 0xf];
    }

    void PushBack(const uint64_t& value)
    {
        uint64_t block = size >> 4;
        if (block >= blockCount)
            Render_ArrayPaged_allocPage(this, block);
        map[block][size & 0xf] = value;
        ++size;
    }

    void* pad00;
    uint64_t size;              // 0x08
    uint64_t blockCount;        // 0x10
    void* pad18;
    uint64_t** map;             // 0x20
};

struct Queue_142390530
{
    char pad00[0x48];
    RingDeque_142390530 entries;    // 0x48
    char pad70[0xc0 - 0x70];
    uint32_t readIndex;             // 0xc0

    void Render_Hairliner_ClosePath();
};

void Queue_142390530::Render_Hairliner_ClosePath()
{
    entries.PushBack(entries.At(readIndex));
}
}   // namespace f4m_142390530

// @f4 0x142390660
// Scaleform::Render::Hairliner::GetLastX   render_hairliner.h:137
namespace f4m_142390670 {
struct FUN_142390670_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_142390670_Deque
{
    float Render_Hairliner_GetLastX() const;

    uint8_t          unk00[0x50];
    uint64_t         count; // 0x50
    uint8_t          unkPad[0x10];
    FUN_142390670_Entry**   map;   // 0x68
};

float FUN_142390670_Deque::Render_Hairliner_GetLastX() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142390670

// @f4 0x142390690
// Scaleform::Render::Hairliner::GetLastY   render_hairliner.h:138
namespace f4m_1423906a0 {
struct FUN_1423906a0_Entry
{
    float    first;
    float    value;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_1423906a0_Deque
{
    float Render_Hairliner_GetLastY() const;

    uint8_t          unk00[0x50];
    uint64_t         count; // 0x50
    uint8_t          unkPad[0x10];
    FUN_1423906a0_Entry**   map;   // 0x68
};

float FUN_1423906a0_Deque::Render_Hairliner_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_1423906a0

// @f4 0x1423906c0
// Scaleform::Render::Hairliner::GetMesh   render_hairliner.cpp:1202
namespace f4m_1423906d0 {
struct Arg2;
struct Object;

#pragma pack(push, 1)
struct Arg2
{
	unsigned int u0;
	unsigned __int64 u4;
	unsigned __int64 uc;
	unsigned int u14;
	unsigned int u18;
};
#pragma pack(pop)

struct Object
{
	char pad00[0x78];
	unsigned int u78;
};



void Render_Hairliner_GetMesh(Object* apThis, void*, Arg2* apArg2)
{
	apArg2->u4 = 1;
	apArg2->u0 = 0;
	apArg2->uc = 0;
	apArg2->u14 = 0;
	unsigned int v0 = apThis->u78;
	apArg2->u18 = v0;
}
}   // namespace f4m_1423906d0

// @f4 0x1423906f0
// Scaleform::Render::Hairliner::GetMeshTriangleCount   render_hairliner.h:153
namespace f4m_142390700 {
struct Obj {
    char m_pad[0xa0];
    int m_value;
};

int Render_Hairliner_GetMeshTriangleCount(Obj* self) { return self->m_value; }
}   // namespace f4m_142390700

// @f4 0x142390700
// Scaleform::Render::Hairliner::GetMeshVertexCount   render_hairliner.h:152
namespace f4m_142390710 {
struct Record_142390710
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
};
int Render_Hairliner_GetMeshVertexCount(const Record_142390710* record)
{
    return record->unk78;
}
}   // namespace f4m_142390710

// @f4 0x1423907b0
// Scaleform::Render::Hairliner::GetTrianglesI16   render_hairliner.cpp:1233
namespace f4m_1423907c0 {
struct Object2_1423907c0 {
    uint16_t unk00;  
    uint16_t unk02;  
    uint16_t unk04;  
    uint16_t unk06;  
    uint16_t unk08;  
    uint16_t unk0a;  
};

struct Object_1423907c0 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
    uint64_t unk78;  
    uint64_t unk80;  
    uint64_t unk88;  
    uint64_t unk90;  
    uint64_t unk98;  
    uint64_t unka0;  
    uint64_t unka8;  
    uint64_t unkb0;  
    Object2_1423907c0** blocks;  
};

void Render_Hairliner_GetTrianglesI16(Object_1423907c0* object, void* unused, uint16_t* out, uint32_t base, uint32_t count)
{
    uint32_t i = 0;
    if (count != 0) {
        do {
            uint32_t index = i + base;
            ++i;
            Object2_1423907c0* entry = &object->blocks[index >> 4][index & 0xf];
            *out++ = entry->unk00;
            *out++ = entry->unk04;
            *out++ = entry->unk08;
        } while (i < count);
    }
}
}   // namespace f4m_1423907c0

// @f4 0x142390830
// Scaleform::Render::Hairliner::GetVertexCount   render_hairliner.h:150
namespace f4m_142390840 {
struct Object_142390840
{
    uint8_t unk00[0x78];
    uint32_t value; // 0x78
};

// Returns the 32-bit field at offset 0x78.
uint32_t Render_Hairliner_GetVertexCount(const Object_142390840* object)
{
    return object->value;
}
}   // namespace f4m_142390840

// @f4 0x142390840
// Scaleform::Render::Hairliner::GetVertices   render_hairliner.cpp:1214
namespace f4m_142390850 {
namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class LinearHeap;

struct TessMesh {
    uint32_t MeshIdx;
    uint32_t Style1;
    uint32_t Style2;
    uint32_t Flags1;
    uint32_t Flags2;
    uint32_t StartVertex;
    uint32_t VertexCount;
};

struct TessVertex {
    float x;
    float y;
    uint32_t Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

template <typename T, int PageSh, int PtrPoolInc>
class ArrayPaged {
public:
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
};

class Hairliner : public TessBase {
public:
    struct OutVertexType {
        float x;
        float y;
        uint32_t alpha;
    };

    LinearHeap* pHeap;
    float Epsilon;
    float IntersectionEpsilon;
    float Width;
    uint8_t unk20[0x50];
    ArrayPaged<OutVertexType, 4, 16> OutVertices;

    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

// src: PC_PDB_2019 0x142390850
uint32_t Hairliner::GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const {
    uint32_t n = 0;
    for (; n < num; ++n) {
        if (mesh->StartVertex >= OutVertices.GetSize()) {
            break;
        }
        const OutVertexType& v = OutVertices[mesh->StartVertex];
        vertices->x = v.x;
        vertices->y = v.y;
        vertices->Idx = 0;
        vertices->Styles[0] = 1;
        vertices->Styles[1] = 0;
        vertices->Flags = v.alpha ? 2 : 0;
        ++vertices;
        ++mesh->StartVertex;
    }
    return n;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142390850

// @f4 0x1423911d0
// Scaleform::Render::Hairliner::Tessellate   render_hairliner.cpp:1103
namespace f4m_1423911e0 {
// src: PC_PDB_2019 0x1423911e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, slot 0)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (QuickSortSliced, with its instance's template arguments)
        template <class Container, class Order>
        void QuickSortSliced(Container& items, unsigned __int64 first, unsigned __int64 last, Order before);

        // src: PDB 1.10.155 (QuickSort)
        template <class Container, class Order>
        inline void QuickSort(Container& items, Order before)
        {
            QuickSortSliced(items, 0, items.GetSize(), before);
        }
    }

    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, GetSize, operator[], Clear, CutAt)
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 i) { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

            void Clear() { Size = 0; }

            void CutAt(unsigned __int64 newSize)
            {
                if (newSize < Size)
                {
                    Size = newSize;
                }
            }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested types, Tessellate, buildGraph, generateContourAA, generateTriangles)
        class Hairliner : public TessBase
        {
        public:
            struct TriangleType;

            // src: PDB 1.10.155 (members, Visited)
            struct FanEdgeType
            {
                enum
                {
                    Visited = 0x80000000U
                };

                unsigned int node1;
                unsigned int node2;
                float slope;
            };

            void Tessellate();

        private:
            void buildGraph();
            void generateContourAA(unsigned int startEdgeIdx);
            void generateTriangles(float width);

            // Hairliner::cmpEdges (src: PDB 1.10.155); the shared map has no name there
            static bool Render_Hairliner_cmpEdges(const FanEdgeType& a, const FanEdgeType& b);

            uint8_t unknown008[0x10];
            float Width;
            uint8_t unknown01c[0x7c];
            ArrayPaged<TriangleType, 4, 16> Triangles;
            uint8_t unknown0c0[0xe0];
            float MinX;
            float MinY;
            float MaxX;
            float MaxY;
            uint8_t unknown1b0[0xc8];
            ArrayPaged<FanEdgeType, 4, 16> FanEdges;
        };

        // sort the fan edges, drop repeated ones, then trace and fill every contour not yet visited
        void Hairliner::Tessellate()
        {
            // an empty box: the minimum at the top of the coordinate range, the maximum at its bottom
            MinX = 1e30f;
            MinY = 1e30f;
            MaxX = -1e30f;
            MaxY = -1e30f;
            Triangles.Clear();

            buildGraph();
            if (FanEdges.GetSize() < 2)
            {
                return;
            }

            Alg::QuickSort(FanEdges, Render_Hairliner_cmpEdges);

            unsigned __int64 n, kept;
            for (n = 1, kept = 1; n < FanEdges.GetSize(); ++n)
            {
                const FanEdgeType& prev = FanEdges[n - 1];
                const FanEdgeType& cur = FanEdges[n];
                if (prev.node1 != cur.node1 || prev.node2 != cur.node2)
                {
                    FanEdges[kept++] = cur;
                }
            }
            FanEdges.CutAt(kept);

            for (n = 0; n < FanEdges.GetSize(); ++n)
            {
                if ((FanEdges[n].node1 & FanEdgeType::Visited) == 0)
                {
                    generateContourAA((unsigned int)n);
                    generateTriangles(-Width);
                }
            }
        }
    }
}
}   // namespace f4m_1423911e0

// @f4 0x142391390
// Scaleform::Render::Hairliner::Transform   render_hairliner.cpp:1147
namespace f4m_1423913a0 {
// src: PC_PDB_2019 0x1423913a0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (member)
        template <class Type>
        class Matrix2x4Data
        {
        public:
            Type M[2][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, Transform)
        template <class Type>
        class Matrix2x4 : public Matrix2x4Data<Type>
        {
        public:
            void Transform(Type* x, Type* y) const
            {
                Type oldX = *x;
                Type oldY = *y;
                *x = this->M[0][0] * oldX + this->M[0][1] * oldY + this->M[0][3];
                *y = this->M[1][0] * oldX + this->M[1][1] * oldY + this->M[1][3];
            }
        };

        // src: PDB 1.10.155 (members, GetSize, operator[])
        template <class T, unsigned Shift, unsigned PoolStep>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }
            // the page is the index's upper bits, the slot its low Shift bits
            T& operator[](unsigned __int64 index) { return Pages[index >> Shift][index & ((1u << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (members, OutVertexType, Transform)
        class Hairliner
        {
        public:
            struct OutVertexType
            {
                float x;
                float y;
                unsigned int alpha;
            };

            void Transform(const Matrix2x4<float>& m);

            uint8_t unknown000[0x70];
            ArrayPaged<OutVertexType, 4, 16> OutVertices;
            uint8_t unknown098[0x108];
            float MinX;
            float MinY;
            float MaxX;
            float MaxY;
        };

        // every output vertex through the matrix, with the bounds grown around the moved points
        void Hairliner::Transform(const Matrix2x4<float>& m)
        {
            // the bounds start inverted at plus and minus 1e30
            MinX = 1e30f;
            MinY = 1e30f;
            MaxX = -1e30f;
            MaxY = -1e30f;
            for (unsigned __int64 n = 0; n < OutVertices.GetSize(); ++n)
            {
                OutVertexType& vertex = OutVertices[n];
                m.Transform(&vertex.x, &vertex.y);
                if (vertex.x < MinX) MinX = vertex.x;
                if (vertex.y < MinY) MinY = vertex.y;
                if (vertex.x > MaxX) MaxX = vertex.x;
                if (vertex.y > MaxY) MaxY = vertex.y;
            }
        }
    }
}
}   // namespace f4m_1423913a0

// @f4 0x1423914c0
// Scaleform::Render::Hairliner::addEventVertex   render_hairliner.cpp:480
namespace f4m_1423914d0 {
struct Vec2f { float x, y; };
union Slot { float f; int i; };
struct Vec3Block { float x, y; Slot z; };

struct PointDeque {
    char pad0[8];
    unsigned long long count;      // 0x08 within deque (0x78 in owner)
    unsigned long long mapSize;    // 0x10
    char pad1[8];
    Vec3Block** map;               // 0x20
};

struct PointPath {
    char pad0[0x70];
    PointDeque points;
    char pad1[0x198 - 0x70 - sizeof(PointDeque)];
    float lastX;
    float lastY;
};

extern "C" void Render_ArrayPaged_allocPage_7(PointDeque* dq, unsigned long long blockIndex);

inline void PushBack(PointDeque* dq, const Vec3Block& v)
{
    unsigned long long block = dq->count >> 4;
    if (block >= dq->mapSize)
        Render_ArrayPaged_allocPage_7(dq, block);
    dq->map[block][(unsigned int)dq->count & 0xf] = v;
    ++dq->count;
}

// Appends a point (with weight 1) if it differs from the last one; returns last index.
int Render_Hairliner_addEventVertex(PointPath* self, const Vec2f* p)
{
    if (p->y != self->lastY || p->x != self->lastX) {
        self->lastX = p->x;
        self->lastY = p->y;
        Vec3Block pt;
        pt.x = p->x;
        pt.y = p->y;
        pt.z.i = 1;
        PushBack(&self->points, pt);
    }
    return (int)self->points.count - 1;
}
}   // namespace f4m_1423914d0

// @f4 0x142391590
// Scaleform::Render::Hairliner::addEventVertex   render_hairliner.cpp:495
namespace f4m_1423915a0 {
// src: PC_PDB_2019 0x1423915a0
namespace Scaleform {
namespace Render {

typedef float CoordType;
typedef uint64_t UPInt;

extern "C" void* Render_ArrayPaged_allocPage_7(void* hash, uint64_t index);

template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    T& operator [] (UPInt i)
    {
        UPInt nb = i >> PageSh;
        return Pages[nb][i & ((1u << PageSh) - 1)];
    }
    const T& operator [] (UPInt i) const
    {
        UPInt nb = i >> PageSh;
        return Pages[nb][i & ((1u << PageSh) - 1)];
    }
    UPInt GetSize() const { return Size; }
    void PushBack(const T& val) { *dataPtr() = val; ++Size; }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageSh;
        if (nb >= NumPages)
            ((void (*)(void*, UPInt))Render_ArrayPaged_allocPage_7)(this, nb);
        return Pages[nb] + (Size & ((1u << PageSh) - 1));
    }
    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

class TessBase
{
    void* pad[1];
};

class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
        CoordType x, y;
    };
    struct OutVertexType
    {
        CoordType x, y;
        unsigned alpha;
    };
public:
    struct PathType { unsigned start, end; };
    struct SrcEdgeType
    {
        unsigned lower;
        unsigned upper;
        CoordType slope;
        SrcEdgeType* next;
    };
    struct MonoChainType
    {
        SrcEdgeType* edge;
        CoordType ySort;
        CoordType xb;
        CoordType xt;
        unsigned flags;
        unsigned prevVertex;
    };
    struct TriangleType { unsigned v1, v2, v3; };
    struct HorizontalEdgeType
    {
        CoordType x1, x2, y;
        unsigned lv, rv;
    };
    enum { EndChainFlag = 1, EventFlag = 2 };
    CoordType calcX(const SrcEdgeType* edge, CoordType y) const;
    unsigned addEventVertex(const MonoChainType* mc, CoordType yb, bool enforce);
private:
    unsigned addEventVertex(const SrcVertexType& v1);

    void* pHeap;                                   // 0x08
    CoordType Epsilon;                             // 0x10
    CoordType IntersectionEpsilon;                 // 0x14
    CoordType Width;                               // 0x18
    ArrayPaged<PathType, 4, 4> Paths;              // 0x20
    ArrayPaged<SrcVertexType, 4, 16> SrcVertices;  // 0x48
    ArrayPaged<OutVertexType, 4, 16> OutVertices;  // 0x70
    ArrayPaged<TriangleType, 4, 16> Triangles;     // 0x98
    unsigned LastVertex;                           // 0xc0
    uint8_t padC4[4];
    ArrayPaged<SrcEdgeType, 4, 16> SrcEdges;       // 0xc8
    ArrayPaged<MonoChainType, 4, 8> MonoChains;    // 0xf0
    ArrayPaged<MonoChainType*, 4, 8> MonoChainsSorted; // 0x118
    ArrayPaged<unsigned, 4, 16> Scanbeams;         // 0x140
    ArrayPaged<HorizontalEdgeType, 2, 4> HorizontalEdges; // 0x168
    unsigned StartHorizontals;                     // 0x190
    unsigned NumHorizontals;                       // 0x194
    CoordType LastX;                               // 0x198
    CoordType LastY;                               // 0x19c
    uint8_t tail[0x260];
};

} // namespace Render
} // namespace Scaleform

typedef Scaleform::Render::Hairliner Hairliner;
typedef Scaleform::Render::Hairliner::SrcVertexType SrcVertex;
typedef Scaleform::Render::Hairliner::SrcEdgeType SrcEdge;
typedef Scaleform::Render::Hairliner::MonoChainType MonoChain;

extern double DAT_142c5ac20;

inline float Hairliner::calcX(const SrcEdge* edge, float y) const
{
    const SrcVertex& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

unsigned int Hairliner::addEventVertex(const MonoChain* mc, float yb, bool enforce)
{
    if (!enforce)
    {
        if ((mc->flags & EventFlag) != 0 && SrcVertices[mc->edge->lower].y == yb)
            return this->addEventVertex(SrcVertices[mc->edge->lower]);
        else
            return ~0U;
    }
    else
    {
        if ((mc->flags & EndChainFlag) != 0 && SrcVertices[mc->edge->upper].y == yb)
            return this->addEventVertex(SrcVertices[mc->edge->upper]);

        if (SrcVertices[mc->edge->lower].y == yb)
            return this->addEventVertex(SrcVertices[mc->edge->lower]);

        float x = calcX(mc->edge, yb);
        if (yb != LastY)
        {
            LastX = x;
            LastY = yb;
            OutVertexType v2 = { x, yb, 1 };
            OutVertices.PushBack(v2);
        }
        else if (fabsf(x - LastX) > Epsilon)
        {
            LastX = x;
            LastY = yb;
            OutVertexType v2 = { x, yb, 1 };
            OutVertices.PushBack(v2);
        }
    }
    return (unsigned int)OutVertices.GetSize() - 1;
}
}   // namespace f4m_1423915a0

// @f4 0x142392c10
// Scaleform::Render::Hairliner::cmpMonoChains   render_hairliner.cpp:103
namespace f4m_142392c20 {
// Same code as 0x142377450 (matched). Original name unknown.

struct PositionedItem
{
    void* owner;
    float x;
    float y;
    float z;
};

bool Render_Hairliner_cmpMonoChains(const PositionedItem* first, const PositionedItem* second)
{
    if (first->x != second->x)
        return first->x < second->x;
    if (first->y != second->y)
        return first->y < second->y;
    return first->z < second->z;
}
}   // namespace f4m_142392c20

// @f4 0x142393370
// Scaleform::Render::Hairliner::emitEdge   render_hairliner.cpp:571
namespace f4m_142393380 {
// src: PC_PDB_2019 0x142393380 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        typedef float CoordType;

        // src: PDB 1.10.155 (class, the linear heap the paged arrays take their pages from; not used here)
        class LinearHeap;

        namespace Math2D
        {
            // src: PDB 1.10.155 (function, the slope ratio of a segment: a value in [-0.5, 0.5) that grows with the segment's angle)
            inline CoordType SlopeRatio(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
            {
                CoordType bx = x2 - x1;
                CoordType by = y2 - y1;
                CoordType den = ((CoordType)(bx * bx + by * by) * 2);
                if (den == 0)
                {
                    return 0;
                }
                CoordType a = (bx * bx) / den;
                if (bx < 0)
                {
                    a = -a;
                }
                if (by > 0)
                {
                    a = 1 - a;
                }
                return a - 0.5f;
            }

            template <class First, class Second>
            inline CoordType SlopeRatio(const First& v1, const Second& v2)
            {
                return SlopeRatio(v1.x, v1.y, v2.x, v2.y);
            }
        }

        // src: PDB 1.10.155 (class template, an array of fixed-size pages; the page allocation stays in the library)
        template <class ElemT, unsigned PageBits, unsigned PoolStep>
        class ArrayPaged
        {
        public:
            enum PageScale_e
            {
                PageShift = PageBits,
                PageSize = 1 << PageShift,
                PageMask = PageSize - 1
            };

            void PushBack(const ElemT& val)
            {
                *dataPtr() = val;
                ++Size;
            }

            ElemT& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }

        private:
            void allocPage(size_t nb);

            ElemT* dataPtr()
            {
                size_t nb = Size >> PageShift;
                if (nb >= NumPages)
                {
                    allocPage(nb);
                }
                return Pages[nb] + (Size & PageMask);
            }

            LinearHeap* pHeap;
            size_t Size;
            size_t NumPages;
            size_t MaxPages;
            ElemT** Pages;
        };

        // src: PDB 1.10.155 (class Hairliner: the output vertices at +0x70 and the fan edges at +0x278; the rest is named by offset)
        class Hairliner
        {
        public:
            // src: PDB 1.10.155 (struct)
            struct OutVertexType
            {
                CoordType x, y;
                unsigned alpha;
            };

            // src: PDB 1.10.155 (struct)
            struct FanEdgeType
            {
                unsigned node1, node2;
                CoordType slope;
            };

        private:
            void emitEdge(unsigned v1, unsigned v2);

            unsigned char unknown000[0x70];
            ArrayPaged<OutVertexType, 4, 16> OutVertices;
            unsigned char unknown098[0x278 - 0x70 - sizeof(ArrayPaged<OutVertexType, 4, 16>)];
            ArrayPaged<FanEdgeType, 4, 16> FanEdges;
        };

        void Hairliner::emitEdge(unsigned v1, unsigned v2)
        {
            FanEdgeType e;
            e.node1 = v1;
            e.node2 = v2;
            e.slope = Math2D::SlopeRatio(OutVertices[v1], OutVertices[v2]);
            FanEdges.PushBack(e);

            e.node1 = v2;
            e.node2 = v1;
            e.slope -= 1;
            if (e.slope < -1.0f)
            {
                e.slope += 2.0f;
            }
            FanEdges.PushBack(e);
        }
    }
}
}   // namespace f4m_142393380

// @f4 0x142394670
// Scaleform::Render::Hairliner::processHorizontalEdges   render_hairliner.cpp:609
namespace f4m_142394680 {
namespace Scaleform {
namespace Render {

typedef uint64_t UPInt;

struct Hairliner
{
    struct PathType
    {
        unsigned start, end;
    };

    struct SrcVertexType
    {
        float x, y;
    };

    struct OutVertexType
    {
        float x, y;
        unsigned alpha;
    };

    struct TriangleType
    {
        unsigned v1, v2, v3;
    };

    struct SrcEdgeType
    {
        unsigned lower, upper;
        float slope;
        SrcEdgeType* next;
    };

    struct MonoChainType
    {
        SrcEdgeType* edge;
        float ySort, xb, xt;
        unsigned flags, prevVertex;
    };

    struct HorizontalEdgeType
    {
        float x1, x2, y;
        unsigned lv, rv;
    };

    template <class T, unsigned Shift>
    struct ArrayPaged
    {
        char reserved[0x20];
        T** Pages;

        T& operator[](UPInt index)
        {
            return Pages[index >> Shift][index & ((1u << Shift) - 1)];
        }
        const T& operator[](UPInt index) const
        {
            return Pages[index >> Shift][index & ((1u << Shift) - 1)];
        }
    };

    char TessBase[8];
    void* pHeap;
    float Epsilon, IntersectionEpsilon, Width;
    char pad0[4];
    ArrayPaged<PathType, 4> Paths;
    ArrayPaged<SrcVertexType, 4> SrcVertices;
    ArrayPaged<OutVertexType, 4> OutVertices;
    ArrayPaged<TriangleType, 4> Triangles;
    unsigned LastVertex;
    char pad1[4];
    ArrayPaged<SrcEdgeType, 4> SrcEdges;
    ArrayPaged<MonoChainType, 4> MonoChains;
    ArrayPaged<MonoChainType*, 4> MonoChainsSorted;
    ArrayPaged<unsigned, 4> Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2> HorizontalEdges;
    unsigned StartHorizontals;
    unsigned NumHorizontals;

    float calcX(const SrcEdgeType* edge, float y) const;
    void emitEdge(HorizontalEdgeType* he, unsigned vertex);
    unsigned processHorizontalEdges(MonoChainType* mc, unsigned vertex, float yb);
};

extern "C" unsigned Render_Hairliner_addEventVertex(Hairliner* self, const Hairliner::SrcVertexType& v);
extern "C" void Render_Hairliner_emitEdge(Hairliner* self, unsigned v1, unsigned v2);

inline float Hairliner::calcX(const SrcEdgeType* edge, float y) const
{
    const SrcVertexType& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

inline void Hairliner::emitEdge(HorizontalEdgeType* he, unsigned vertex)
{
    if (he->rv != ~0U && he->rv != vertex)
        Render_Hairliner_emitEdge(this, he->rv, vertex);
    he->rv = vertex;
}

unsigned Hairliner::processHorizontalEdges(MonoChainType* mc, unsigned vertex, float yb) // src: PC_PDB_2019 0x142394680
{
    unsigned i;
    bool xFlag = false;
    float x = 0;
    for (i = 0; i < NumHorizontals; ++i)
    {
        HorizontalEdgeType* he = &HorizontalEdges[StartHorizontals + i];
        if (vertex != ~0U && he->rv == ~0U && he->x1 == OutVertices[vertex].x)
        {
            he->lv = vertex;
            he->rv = vertex;
        }
        else if (vertex != ~0U && he->x2 == OutVertices[vertex].x)
        {
            emitEdge(he, vertex);
            if (he->lv == ~0U) he->lv = vertex;
        }
        else
        {
            if (!xFlag)
            {
                const SrcVertexType& lower = SrcVertices[mc->edge->lower];
                const SrcVertexType& upper = SrcVertices[mc->edge->upper];
                     if (yb == lower.y) x = lower.x;
                else if (yb == upper.y) x = upper.x;
                else x = calcX(mc->edge, yb);
                xFlag = true;
            }
            if (x == he->x1)
            {
                SrcVertexType v = { x, yb };
                if (vertex == ~0U) vertex = Render_Hairliner_addEventVertex(this, v);
                he->rv = vertex;
            }
            else if (x >= he->x1 && x <= he->x2)
            {
                SrcVertexType v = { x, yb };
                if (vertex == ~0U) vertex = Render_Hairliner_addEventVertex(this, v);
                emitEdge(he, vertex);
                if (he->lv == ~0U) he->lv = vertex;
            }
        }
    }
    return vertex;
}

} } // namespace Scaleform::Render
}   // namespace f4m_142394680

// @f4 0x1423948b0
// Scaleform::Render::Hairliner::processInterior   render_hairliner.cpp:703
namespace f4m_1423948c0 {
// src: PC_PDB_2019 0x1423948c0
namespace Scaleform { namespace Render {
template<class T,int Shift,int Increment> class ArrayPaged {
public:
    void* heap;
    size_t size,pageCount,capacity;
    T** pages;
    T& operator[](size_t index) const { return pages[index >> Shift][index & ((1u<<Shift)-1)]; }
};
class Hairliner {
    struct MonoChainType { void* edge; float xb,xt; unsigned flags,position,lastVertex; };
    struct IntersectionType { MonoChainType* chain1; MonoChainType* chain2; float y; };
    char sweepState[0x1d8];
    ArrayPaged<MonoChainType*,4,8> chainsAtBottom;
    ArrayPaged<unsigned,4,16> validChains;
    ArrayPaged<IntersectionType,4,4> intersections;
    void sweepScanbeam(const ArrayPaged<MonoChainType*,4,8>&,float);
    unsigned addEventVertex(const MonoChainType*,float,bool);
    void emitEdge(unsigned,unsigned);
    void Connect(MonoChainType* chain,unsigned vertex) {
        if (chain->lastVertex != ~0u && chain->lastVertex != vertex) emitEdge(chain->lastVertex,vertex);
        chain->lastVertex = vertex;
    }
public: void processInterior(float yb);
};
void Hairliner::processInterior(float yb) {
    sweepScanbeam(chainsAtBottom,yb);
    for (size_t i=0; i<intersections.size; ++i) {
        IntersectionType& hit = intersections[i];
        if (hit.y > yb) {
            unsigned first = addEventVertex(hit.chain1,hit.y,true);
            Connect(hit.chain1,first);
            unsigned second = addEventVertex(hit.chain2,hit.y,true);
            Connect(hit.chain2,second);
        }
    }
}
}}
}   // namespace f4m_1423948c0

