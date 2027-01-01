#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <float.h>
#include <math.h>
#include "TESObjectREFR.h"
#include <intrin.h>
#include <malloc.h>
#include "Setting.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <DirectXMath.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x1410bb560
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle,float>   bstarray.inl:641
namespace f4m_1410bb570 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
 ScrapHeap* pScrapHeap;
 void* pBuffer;
 unsigned int uiAllocSize;
};
class BSNavmesh;
struct BSFastNavmeshTriHandle {
 BSNavmesh* pNavMesh;
 unsigned short usTriangle;
 BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& h):pNavMesh(h.pNavMesh),usTriangle(h.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
 int iEdgeIndex;
 BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& h):BSFastNavmeshTriHandle(h),iEdgeIndex(h.iEdgeIndex) {}
};
template<class A,class B> struct BSTTuple {
 A first; B second;
 BSTTuple(A a,B b):first(a),second(b) {}
};
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
 template<class A,class B> unsigned int Add(A aP0,B aP1);
};
typedef BSTTuple<BSFastNavmeshEdgeHandle,float> EdgeCost;
// src: PC_PDB_2019 0x1410bb570
template<> template<>
unsigned int BSTArray<EdgeCost,BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle,float>(BSFastNavmeshEdgeHandle aP0,float aP1) {
 BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
 unsigned int index=AddUninitialized(allocator,uiAllocSize,sizeof(EdgeCost));
 if(index!=~0u) {
  BSFastNavmeshEdgeHandle handle(aP0);
  new (static_cast<EdgeCost*>(pBuffer)+index) EdgeCost(handle,aP1);
 }
 return index;
}
}   // namespace f4m_1410bb570

// @f4 0x1410bb5e0
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::Add<CombatMathUtilities::LineSegment,float>   bstarray.inl:641
namespace f4m_1410bb5f0 {
// src: PC_PDB_2019 0x1410bb5f0

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

class LineSegment
{
public:
    LineSegment(const LineSegment& aSrc)
        : Start(aSrc.Start), Vector(aSrc.Vector), fSquaredLength(aSrc.fSquaredLength) {}

    NiPoint3 Start;         // 0x00
    NiPoint3 Vector;        // 0x0c
    float fSquaredLength;   // 0x18
};

template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

class BSScrapArrayAllocator
{
public:
    void* unk00;        // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return data; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aFirst, V aSecond)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T value(aFirst, aSecond);
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(value);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x18
};

typedef BSTTuple<LineSegment, float> SegmentFloatPair;
typedef BSTArray<SegmentFloatPair, BSScrapArrayAllocator> SegmentFloatArray;

template unsigned int SegmentFloatArray::Add<LineSegment, float>(LineSegment aFirst, float aSecond);
}   // namespace f4m_1410bb5f0

// @f4 0x1410bcab0
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle,float>   bstarray.inl:1366
namespace f4m_1410bcac0 {
class ScrapHeap;
struct NavMeshInfo;
struct BSFastNavmeshTriangleHandle {
    const NavMeshInfo* mesh;
    unsigned short triangle;
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& other)
        : mesh(other.mesh), triangle(other.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
    BSFastNavmeshTriangleHandle surface;
    unsigned edge;
};

template<class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<class T, class Allocator>
template<class A, class B>
// src: PC_PDB_2019 0x1410bcac0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1)
{
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1);
}

template void BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::ConstructItems(
    unsigned, unsigned, BSFastNavmeshEdgeHandle, float);
}   // namespace f4m_1410bcac0

// @f4 0x1410bcbd0
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::ConstructItems<CombatMathUtilities::LineSegment,float>   bstarray.inl:1366
namespace f4m_1410bcbe0 {
class ScrapHeap;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 origin, direction;
    float length;
};
}
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& left, const B& right) : first(left), second(right) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1410bcbe0
void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::ConstructItems<CombatMathUtilities::LineSegment, float>(
    unsigned aiStartIndex, unsigned aiCount, CombatMathUtilities::LineSegment aP0, float aP1)
{
    BSTTuple<CombatMathUtilities::LineSegment, float>* next = static_cast<BSTTuple<CombatMathUtilities::LineSegment, float>*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSTTuple<CombatMathUtilities::LineSegment, float>(aP0, aP1);
}
}   // namespace f4m_1410bcbe0

// @f4 0x1410be080
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1410be090 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>, BSScrapArrayAllocator>
class BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray* BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 32  /* sizeof(BSTTuple<BSFastNavmeshEdgeHandle,float>) */);
    return this;
}
}   // namespace f4m_1410be090

// @f4 0x1410be0f0
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1410be100 {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

void BSTArrayBase_ctor(BSTArrayBase* base); // constructor
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// A scrap-heap array of 32-byte items.
struct Array_1410be100 : BSScrapArrayAllocator, BSTArrayBase
{
    Array_1410be100* BSTArray_ctor(uint32_t count);
};

// Constructor: an empty array, then room for count items.
Array_1410be100* Array_1410be100::BSTArray_ctor(uint32_t count)
{
    allocator = NULL;
    data = NULL;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 0x20);
    return this;
}
}   // namespace f4m_1410be100

// @f4 0x1410be440
// CombatMathUtilities::Plane::Plane   combatmathutilities.h:83
namespace f4m_1410be450 {
// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// src: Gamebryo (NiPlane: normal and constant, normal . p = constant)
class NiPlane
{
public:
    NiPlane() : normal(NiPoint3_ZERO) {}

    NiPoint3 normal;  // 00
    float constant;   // 0c
};

// Builds the vertical plane through a point whose horizontal normal points along a heading angle.
NiPlane CombatMathUtilities_Plane_ctor(const NiPoint3& point, float heading)
{
    NiPlane plane;
    plane.normal.x = sinf(heading);
    plane.normal.y = cosf(heading);
    plane.constant = plane.normal.y * point.y + plane.normal.x * point.x + point.z * plane.normal.z;
    return plane;
}
}   // namespace f4m_1410be450

// @f4 0x1410be980
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1410be990 {
struct BSTTupleBSFastNavmeshEdgeHandleFloat;  // BSTTuple<BSFastNavmeshEdgeHandle,float>
class ScrapHeap;

// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>, BSScrapArrayAllocator>
struct BSTTupleBSFastNavmeshEdgeHandleFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSFastNavmeshEdgeHandleFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BSFastNavmeshEdgeHandle,float>) */);
}
}   // namespace f4m_1410be990

// @f4 0x1410be9c0
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1410be9d0 {
struct BSTTupleCombatMathUtilities_LineSegmentFloat;  // BSTTuple<CombatMathUtilities::LineSegment,float>
class ScrapHeap;

// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>, BSScrapArrayAllocator>
struct BSTTupleCombatMathUtilities_LineSegmentFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleCombatMathUtilities_LineSegmentFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<CombatMathUtilities::LineSegment,float>) */);
}
}   // namespace f4m_1410be9d0

// @f4 0x1410beaf0
// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1410beb00 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_1410beb00

// @f4 0x1410beb30
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1410beb40 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_1410beb40

// @f4 0x1410beb70
// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1410beb80 {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* dest, uint32_t count, uint32_t typeSize, uint32_t moveCount, uint32_t unused);
}

void BSTArray_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rdx_dest = *(void**)((uint8_t*)param_rcx + 0x8);
    BSTArrayBase* param_rcx_adj = (BSTArrayBase*)((uint8_t*)param_rcx + 0x18);

    BSTArrayBase_MoveItems(param_rcx_adj, param_rdx_dest, param_rdx, param_r8, param_r9, 0x20);
}
}   // namespace f4m_1410beb80
