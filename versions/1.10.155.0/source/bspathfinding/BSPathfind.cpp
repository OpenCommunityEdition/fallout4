#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <math.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <climits>
#include <xlocale>

// @f4 0x14248c360
// BSScrapNavmeshInfoPath::BSScrapNavmeshInfoPath   bspathfind.cpp:74
namespace f4m_14248c370 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_SetAllocSize(void*, void*, int, int, int);

void* BSScrapNavmeshInfoPath_ctor(Object* apArg1)
{
    StackObj30 tmp;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    BSTArrayBase_ctor(&apArg1->m18);
    Object2* sub = (Object2*)&apArg1->m20;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    BSTArrayBase_ctor(&sub->m18);
    int value2 = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    BSTArrayBase_SetAllocSize(&apArg1->m18, &tmp, value2, 0 + 0x20, 8);
    int value3 = sub->m10;
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = sub;
    BSTArrayBase_SetAllocSize(&sub->m18, &tmp, value3, 0 + 0x20, 8);
    return apArg1;
}
}   // namespace f4m_14248c370

// @f4 0x14248c5b0
// FindTriangleForLocationTraversableFilter::FindTriangleForLocationTraversableFilter   bspathfind.cpp:1996
namespace f4m_14248c5c0 {
extern unsigned char DAT_14302dec0[];

uint64_t FindTriangleForLocationTraversableFilter_ctor(uint64_t arg1, uint64_t arg2, float arg3, float arg4)
{
    *reinterpret_cast<float*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<float*>(arg1 + 0xc) = arg4;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302dec0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(arg2);
    if ((static_cast<uint8_t>(arg2) & 8) == 0) {
        return arg1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0x7f7fffff;
    return arg1;
}
}   // namespace f4m_14248c5c0

// @f4 0x14248c6d0
// FindTriangleForLocationWaterFilter::FindTriangleForLocationWaterFilter   bspathfind.cpp:1962
namespace f4m_14248c6e0 {
class FindTriangleForLocationTraversableFilter
{
public:
    FindTriangleForLocationTraversableFilter(float a, uint8_t flags, float b)
        : a(a), flags(flags), b(b)
    {
        if (flags & 8)
            this->a = 3.402823466e+38f;
    }

    virtual void Unk00();

    float a;                // 0x08
    float b;                // 0x0c
    uint8_t flags;          // 0x10
};

class FindTriangleForLocationWaterFilter : public FindTriangleForLocationTraversableFilter
{
public:
    FindTriangleForLocationWaterFilter(float height, uint8_t flags, float a, float b);

    virtual void Unk00();

    float height;           // 0x18
    uint8_t water;          // 0x1c
};

FindTriangleForLocationWaterFilter::FindTriangleForLocationWaterFilter(float height, uint8_t flags, float a, float b)
    : FindTriangleForLocationTraversableFilter(a, flags, b)
{
    this->height = height;
    water = (flags >> 3) & 1;
}
}   // namespace f4m_14248c6e0

// @f4 0x14248c790
// BSPathing::BSPathing   bspathfind.cpp:85
namespace f4m_14248c7a0 {
struct Object;
struct Object2;
struct Object3;
struct Array;
struct Lock;

extern uint8_t DAT_142c49170[];
extern unsigned char DAT_14302df08[];
extern void* DAT_1458ceb18;
Object3* BSReadWriteLock_ctor(void*) throw();
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
    __forceinline Object(const Object& rhs_) : m0(rhs_.m0), m8(rhs_.m8), m18(rhs_.m18), m28(rhs_.m28), m30(rhs_.m30) { memcpy(pad9, rhs_.pad9, sizeof(pad9)); memcpy(pad19, rhs_.pad19, sizeof(pad19)); memcpy(pad29, rhs_.pad29, sizeof(pad29)); }
    Object() {}
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    Object2(const Object2& rhs_) { m0 = rhs_.m0; m8 = rhs_.m8; mc = rhs_.mc; }
    Object2() {}
};

struct Object3
{
    volatile uint64_t m0; // +0x0
};

struct Array
{
    void* data; // +0x0
    uint32_t capacity; // +0x8
    uint32_t padC; // +0xc
    uint32_t size; // +0x10
    Array() { BSTArrayHeapAllocator_ctor(this); BSTArrayBase_ctor(&size); }
    ~Array();
};

struct Lock
{
    uint64_t value; // +0x0
    Lock() { *BSReadWriteLock_ctor(this); }
};

Object* BSPathing_ctor(Object* apArg1)
{
    unsigned char* hoist0 = &apArg1->m8;
    if (&apArg1->m8 != 0)
    {
        DAT_1458ceb18 = (uint8_t*)hoist0 - 8;
    }
    else
    {
        DAT_1458ceb18 = 0;
    }
    apArg1->m0 = DAT_14302df08;
    {
      Object2* sub;
      sub = (Object2*)hoist0;
      sub->m8 = 0x43340000;
      sub->m0 = DAT_142c49170;
      sub->mc = 0x42800000;
    }
    ((Array*)&apArg1->m18)->Array::Array();
    ((Lock*)&apArg1->m30)->Lock::Lock();
    return apArg1;
}
}   // namespace f4m_14248c7a0

// @f4 0x14248c820
// BSPathing::~BSPathing   bspathfind.cpp:91
namespace f4m_14248c830 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	void** pVtable8;
	char pad10[0x8];
	Member18_Object k18;
};

extern unsigned __int64 DAT_1458ceb18;
extern void* DAT_14302df08[];
extern void* DAT_142c49158[];
void BSTArray_dtor(void*);

void BSPathing_dtor(Object* apThis)
{
	apThis->pVtable = DAT_14302df08;
	BSTArray_dtor(&apThis->k18);
	apThis->pVtable8 = DAT_142c49158;
	DAT_1458ceb18 = 0;
}
}   // namespace f4m_14248c830

// @f4 0x14248ca30
// BSPathing::UpdateSolutionMoveToLow   bspathfind.cpp:580
namespace f4m_14248ca40 {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

// Local helper object of 0x60 bytes: built, asked for one number, torn down.
struct Scratch_FUN_1425205c0 {
    Scratch_FUN_1425205c0(void* b, void* c) throw();
    int BSPathBuilder_UpdatePathMoveToLow() throw();
    void BSPathBuilder_dtor() throw();
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
};

int BSPathing_UpdateSolutionMoveToLow(void* a, void* b, void* c)
{
    ContextSave context(0x4a);
    Scratch_FUN_1425205c0 scratch(b, c);
    int result = scratch.BSPathBuilder_UpdatePathMoveToLow();
    scratch.BSPathBuilder_dtor();
    context.Restore();
    return result;
}
}   // namespace f4m_14248ca40

// @f4 0x14248cab0
// BSPathing::UpdateSolutionMoveToHigh   bspathfind.cpp:592
namespace f4m_14248cac0 {
// Inside the thread's memory context 0x4a: builds a temporary worker from `first` and `second` (BSPathBuilder_ctor),
// runs it with `value` (BSPathBuilder_UpdatePathMoveToHigh), destroys it (BSPathBuilder_dtor) and returns the result; the previous context is
// restored afterwards. The first argument isn't used. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope14248cac0
{
    MemoryContextScope14248cac0(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope14248cac0() { etMemContextS = saved; }

    uint32_t saved;
};

struct Worker14248cac0
{
    Worker14248cac0(void* first, void* second) { BSPathBuilder_ctor(first, second); }
    ~Worker14248cac0() { BSPathBuilder_dtor(); }

    void BSPathBuilder_ctor(void* first, void* second) throw();
    void BSPathBuilder_dtor() throw();
    uint32_t BSPathBuilder_UpdatePathMoveToHigh(uint32_t value) throw();

    char data[0x60];
};

uint32_t BSPathing_UpdateSolutionMoveToHigh(void* unused, void* first, void* second, uint32_t value)
{
    MemoryContextScope14248cac0 scope(0x4a);
    Worker14248cac0 worker(first, second);
    return worker.BSPathBuilder_UpdatePathMoveToHigh(value);
}
}   // namespace f4m_14248cac0

// @f4 0x14248cb40
// BSPathing::Pathfind   bspathfind.cpp:100
namespace f4m_14248cb50 {
extern "C" void BSPathBuilder_ctor(void* self);
extern "C" uint8_t BSPathBuilder_BuildPath(void* self);
extern "C" void BSPathBuilder_dtor(void* self);

extern "C" uint8_t BSPathing_Pathfind()
{
    uint8_t buf[0x60];
    BSPathBuilder_ctor(buf);
    uint8_t result = BSPathBuilder_BuildPath(buf);
    BSPathBuilder_dtor(buf);
    return result;
}
}   // namespace f4m_14248cb50

// @f4 0x14248ccc0
// BSPathing::FindClosestEdges   bspathfind.cpp:281
namespace f4m_14248ccd0 {
void FindClosestEdgesInternal(void* a, uint8_t b, uint32_t c, void* d, float e, void* f);

void BSPathing_FindClosestEdges(void* unused, void* a, uint8_t b, uint32_t c, void* d, float e, void* f)
{
    FindClosestEdgesInternal(a, b, c, d, e, f);
}
}   // namespace f4m_14248ccd0

// @f4 0x14248cd10
// BSPathing::FindClosestEdges   bspathfind.cpp:294
namespace f4m_14248cd20 {
void FindClosestEdgesInternal_2(void* a, bool b, uint32_t c, void* d, float e, void* f);

struct Object_14248cd20
{
    void BSPathing_FindClosestEdges_2(void* a, bool b, uint32_t c, void* d, float e, void* f);
};

// Forwards everything but the object.
void Object_14248cd20::BSPathing_FindClosestEdges_2(void* a, bool b, uint32_t c, void* d, float e, void* f)
{
    FindClosestEdgesInternal_2(a, b, c, d, e, f);
}
}   // namespace f4m_14248cd20

// @f4 0x14248cf70
// BSPathing::FindIntersectingOpenEdges   bspathfind.cpp:499
namespace f4m_14248cf80 {
// src: PC_PDB_2019 0x14248cf80
// Find the open navmesh edges intersecting a point and collect them for sorting.

class BSNavmesh;
struct BSNavmeshTriangle { unsigned char data[24]; };
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class A>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSFastNavmeshEdgeLocation { unsigned char data[8]; };

template <class T>
class BSScrapArray {
public:
    void* heap;
    uint64_t allocSize;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
};

class BSPathing {
public:
    bool FindIntersectingOpenEdges(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspMesh,
                                   const NiPoint3& arLocation, float afMaxRadius, float afMaxHeightBelow,
                                   float afMaxHeightAbove, unsigned char aucActorTraversalFlags,
                                   BSScrapArray<BSFastNavmeshEdgeLocation>& arRetEdges);
};

struct EdgeLocation {
    void* vptr;
    void* heap;
    uint64_t allocSize;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
    uint32_t reserved2;
    BSScrapArray<BSFastNavmeshEdgeLocation>* ret;
    const NiPoint3* location;
    float radiusSquared;
    float heightBelow;
    float heightAbove;
    uint32_t reserved3;
};

typedef bool (*EdgeFilter)(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char);

extern __declspec(thread) uint32_t etMemContextS;
extern unsigned char DAT_14302e090[];

extern "C" void SortIntersectingEdgesFunctor_ctor(void* self, const NiPoint3& location, float radius, float heightBelow,
                               float heightAbove, BSScrapArray<BSFastNavmeshEdgeLocation>* ret);
extern "C" bool ForEachEdgeWithinRadius(EdgeFilter filter,
                               const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh,
                               const NiPoint3& location, float radius, unsigned char flags, EdgeLocation* edges);
extern "C" bool GatherOpenEdges(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char);
extern "C" void BSScrapArrayAllocator_Deallocate(void* allocator);
extern "C" void BSTArrayBase_dtor(void* arrayBase);

struct ScrapContextGuard {
    uint32_t old;
    ScrapContextGuard() : old(etMemContextS) { etMemContextS = 0x47; }
    ~ScrapContextGuard() { etMemContextS = old; }
};


bool BSPathing::FindIntersectingOpenEdges(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspMesh,
                                          const NiPoint3& arLocation, float afMaxRadius, float afMaxHeightBelow,
                                          float afMaxHeightAbove, unsigned char aucActorTraversalFlags,
                                          BSScrapArray<BSFastNavmeshEdgeLocation>& arRetEdges)
{
    ScrapContextGuard contextGuard;

    EdgeLocation collectEdges;
    SortIntersectingEdgesFunctor_ctor(&collectEdges, arLocation, afMaxRadius, afMaxHeightBelow, afMaxHeightAbove, &arRetEdges);

    ForEachEdgeWithinRadius(GatherOpenEdges, aspMesh, arLocation, afMaxRadius, aucActorTraversalFlags, &collectEdges);

    const bool found = arRetEdges.count != 0;
    collectEdges.vptr = DAT_14302e090;
    if (collectEdges.allocSize) {
        BSScrapArrayAllocator_Deallocate(&collectEdges.heap);
        collectEdges.count = 0;
    }
    BSTArrayBase_dtor(&collectEdges.count);
    return found;
}
}   // namespace f4m_14248cf80

// @f4 0x14248dda0
// BSPathing::CanCreatePath   bspathfind.cpp:896
namespace f4m_14248ddb0 {
void BSPathing_ComputeApproximatePathingDistance(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSPathing_CanCreatePath(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSPathing_ComputeApproximatePathingDistance(auiArg0, auiArg1, auiArg2, auiArg3, 0, 0);
}
}   // namespace f4m_14248ddb0

// @f4 0x14248ddc0
// BSPathing::CheckLineOfSight   bspathfind.cpp:956
namespace f4m_14248ddd0 {
extern __declspec(thread) unsigned int etMemContextS;
void BSPathing_CheckLineOfSight(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSPathing_CheckLineOfSight_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x47;
	BSPathing_CheckLineOfSight(auiArg0, auiArg1, auiArg2, auiArg3, auiArg4);
	etMemContextS = v0;
}
}   // namespace f4m_14248ddd0

// @f4 0x14248e600
// BSPathing::CheckLineOfSightRadius   bspathfind.cpp:1114
namespace f4m_14248e610 {
void BSPathingLocation_ctor(void*, void*, void*);
void BSPathingLocation_dtor(void*);
unsigned char BSPathing_CheckLineOfSightRadius(void*, void*, void*, float, void*, void*, void*, unsigned char);

unsigned char BSPathing_CheckLineOfSightRadius_2(void* apArg1, void* apArg2, void* apArg3, float apArg4, void* apArg5, void* apArg6, unsigned char apArg7)
{
    unsigned char tmp[40];
    BSPathingLocation_ctor(tmp, apArg2, apArg3);
    unsigned char result2 = BSPathing_CheckLineOfSightRadius(apArg1, apArg2, apArg3, apArg4, tmp, apArg5, apArg6, apArg7);
    BSPathingLocation_dtor(tmp);
    return result2;
}
}   // namespace f4m_14248e610

// @f4 0x14248f350
// BSPathing::GetNavmeshNormalForLocation   bspathfind.cpp:1471
namespace f4m_14248f360 {
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    NiPoint3 GetNormal(unsigned short triangle) const;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer()
    {
        T* p = pointer;
        if (p && _InterlockedDecrement((long*)((uint8_t*)p + 8)) == 0)
        {
            void** vtable = *(void***)p;
            ((void (__cdecl*)(T*, int))vtable[0])(p, 1);
        }
    }

    T* pointer;
};

class BSPathingLocation
{
public:
    bool ResolveNavMeshInfo();
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& spmesh,
        unsigned short& itriangle) const;
};

class BSPathing
{
public:
    bool GetNavmeshNormalForLocation(BSPathingLocation& aLocation, NiPoint3& aRetNormal);
};

extern "C" bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation* location);
extern "C" bool BSPathingLocation_GetNavMeshAndTriangle(BSPathingLocation* location,
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>* spmesh, unsigned short* itriangle);
extern "C" NiPoint3* BSNavmesh_GetNormal(BSNavmesh* mesh, NiPoint3* result, unsigned short itriangle);

// src: PC_PDB_2019 0x14248f360
bool BSPathing::GetNavmeshNormalForLocation(BSPathingLocation& aLocation, NiPoint3& aRetNormal)
{
    bool result = false;
    if (BSPathingLocation_ResolveNavMeshInfo(&aLocation))
    {
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
        unsigned short itriangle = 0;
        if (BSPathingLocation_GetNavMeshAndTriangle(&aLocation, &spmesh, &itriangle))
        {
            NiPoint3 normal;
            NiPoint3* ret = BSNavmesh_GetNormal(spmesh.pointer, &normal, itriangle);
            result = true;
            *(uint32_t*)&aRetNormal.x = *(uint32_t*)&ret->x;
            *(uint32_t*)&aRetNormal.y = *(uint32_t*)&ret->y;
            *(uint32_t*)&aRetNormal.z = *(uint32_t*)&ret->z;
        }
    }
    return result;
}
}   // namespace f4m_14248f360

// @f4 0x14248f3f0
// BSPathing::DoAABBsOverlap   bspathfind.cpp:1496
namespace f4m_14248f400 {
struct Vec3_14248f400 { float x, y, z; };

uint8_t BSPathing_DoAABBsOverlap(void* unused, const Vec3_14248f400* a, const Vec3_14248f400* b, const Vec3_14248f400* c, const Vec3_14248f400* d)
{
    if (!(b->x > c->x)) return false;
    if (a->x >= d->x) return false;
    if (!(b->y > c->y)) return false;
    if (a->y >= d->y) return false;
    if (!(b->z > c->z)) return false;
    return d->z > a->z;
}
}   // namespace f4m_14248f400

// @f4 0x14248f8f0
// BSPathing::CheckArc   bspathfind.cpp:1525
namespace f4m_14248f900 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


unsigned char BSPathing_CheckArc(void*, void*, void*, void*, void*, void*, void*, void*, void*);

int BSPathing_CheckArc_2(void* apArg1, Object* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7, void* apArg8, void* apArg9)
{
    Object2* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m8);
        value2 = (Object2*)value;
    }
    unsigned char result = BSPathing_CheckArc(apArg1, value2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8, apArg9);
    if (value2 != 0)
    {
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    return result;
}
}   // namespace f4m_14248f900

// @f4 0x1424910f0
// BSPathing::CheckSphere   bspathfind.cpp:2267
namespace f4m_142491100 {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    unsigned char m18; // +0x18
};

extern unsigned char DAT_14302e0a8[];
void ForEachEdgeWithinRadius_2(void (*)(), float, float, void*, void*);
void GatherOpenEdges();

int BSPathing_CheckSphere(void* apThis, Object* arLocation, float afRadius, void* aucActorTraversalFlags)
{
    StackObj30 tmp;
    float value = arLocation->m0;
    float value2 = arLocation->m4;
    tmp.m0 = DAT_14302e0a8;
    tmp.m8 = value;
    float value3 = arLocation->m8;
    tmp.mc = value2;
    tmp.m18 = 1;
    tmp.m10 = value3;
    tmp.m14 = afRadius;
    ForEachEdgeWithinRadius_2(GatherOpenEdges, value2, afRadius, aucActorTraversalFlags, &tmp);
    return tmp.m18;
}
}   // namespace f4m_142491100

// @f4 0x142491160
// BSPathing::CheckSphereNoWater   bspathfind.cpp:2285
namespace f4m_142491170 {
class BSNavmesh;
class BSNavmeshTriangle;

extern void* DAT_14302e0a8[];

struct CheckSphereVisitor
{
    void** vtable;
    NiPoint3 kCenter;
    float fRadius;
    bool bResult;
};

bool GatherOpenOrWaterEdges_f(BSNavmesh* apNavmesh, uint16_t ausTriangle, int aiEdge, const BSNavmeshTriangle& arTriangle, uint8_t aucFlags);
void ForEachEdgeWithinRadius_2(bool (*apfnFilter)(BSNavmesh*, uint16_t, int, const BSNavmeshTriangle&, uint8_t), const NiPoint3& arLocation, float afRadius, uint8_t aucFlags, CheckSphereVisitor& arVisitor);

class BSPathing
{
public:
    bool CheckSphereNoWater(const NiPoint3& arLocation, float afRadius, uint8_t aucActorTraversalFlags) const;
};

// src: PC_PDB_2019 0x142491170
bool BSPathing::CheckSphereNoWater(const NiPoint3& arLocation, float afRadius, uint8_t aucActorTraversalFlags) const
{
    CheckSphereVisitor kVisitor;
    kVisitor.vtable = DAT_14302e0a8;
    kVisitor.kCenter.x = arLocation.x;
    kVisitor.kCenter.y = arLocation.y;
    kVisitor.kCenter.z = arLocation.z;
    kVisitor.fRadius = afRadius;
    kVisitor.bResult = true;
    ForEachEdgeWithinRadius_2(GatherOpenOrWaterEdges_f, arLocation, afRadius, aucActorTraversalFlags, kVisitor);
    return kVisitor.bResult;
}
}   // namespace f4m_142491170

// @f4 0x142491990
// BSPathing::EdgeFoundVisitor::~EdgeFoundVisitor   bspathfind.cpp:2025
namespace f4m_1424919a0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302def0[];
}

void BSPathing_EdgeFoundVisitor_dtor(void* self)
{
    *(void**)self = DAT_14302def0;
}
}   // namespace f4m_1424919a0

// @f4 0x1424919b0
// BSPathing::ForEachOpenEdgeWithinRadius   bspathfind.cpp:2245
namespace f4m_1424919c0 {
void GatherOpenEdges();
void ForEachEdgeWithinRadius_2(void (*function)());

void BSPathing_ForEachOpenEdgeWithinRadius()
{
    ForEachEdgeWithinRadius_2(GatherOpenEdges);
}
}   // namespace f4m_1424919c0

// @f4 0x1424919d0
// BSPathing::ForEachOpenEdgeWithinRadius   bspathfind.cpp:2256
namespace f4m_1424919e0 {
class BSNavmesh;
class NiPoint3;
class BSNavmeshTriangle;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer;
class BSPathing
{
public:
    struct EdgeFoundVisitor;
    void ForEachOpenEdgeWithinRadius(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh, const NiPoint3& location, float radius, unsigned char traversalFlags, EdgeFoundVisitor& visitor) const;
};
extern bool GatherOpenEdges(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char);
extern void ForEachEdgeWithinRadius(bool (*callback)(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char), const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh, const NiPoint3& location, float radius, unsigned char traversalFlags, BSPathing::EdgeFoundVisitor& visitor);

// src: PC_PDB_2019 0x1424919e0
void BSPathing::ForEachOpenEdgeWithinRadius(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh, const NiPoint3& location, float radius, unsigned char traversalFlags, EdgeFoundVisitor& visitor) const
{
    ForEachEdgeWithinRadius(GatherOpenEdges, mesh, location, radius, traversalFlags, visitor);
}
}   // namespace f4m_1424919e0

// @f4 0x1424928d0
// BSPathing::PiecewiseSmoothPath   bspathfind.cpp:3433
namespace f4m_1424928e0 {
// Forward declarations
struct BSPathingRequest {};
struct BSPathingSolution {};
struct IPathSmootherRayCast {};
struct BSFastNavmeshTriLocation {};
struct BSFastNavmeshEdgeHandle {};

// BSScrapArrayAllocator: pScrapHeap(8) + pBuffer(8) + uiAllocSize(4) + pad(4) = 24 bytes
struct BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// BSScrapArray<T> = BSScrapArrayAllocator (24 bytes) + BSTArrayBase (4 bytes)
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
};

// Callees
extern "C" {
    void BSTArrayBase_ctor(BSTArrayBase* pArrayBase);
    void BSTArrayBase_dtor(BSTArrayBase* pArrayBase);
    void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* pAlloc);
    bool BSPathing_PiecewiseSmoothPath_f(
        void* pThis,
        BSPathingRequest* arRequest,
        BSPathingSolution* arSolution,
        IPathSmootherRayCast* arPreferredRayCast,
        const NiPoint3* arStartLocation,
        const NiPoint3* arGoalLocation,
        BSScrapArray<BSFastNavmeshEdgeHandle>* ignoreBadNodes,
        const BSScrapArray<BSFastNavmeshTriLocation>* arNodes,
        const BSScrapArray<BSFastNavmeshEdgeHandle>* arLinks);
}

// BSPathing::PiecewiseSmoothPath  // src: PC_PDB_2019 0x1424928e0
bool BSPathing_PiecewiseSmoothPath(
    void* pThis,
    BSPathingRequest* arRequest,
    BSPathingSolution* arSolution,
    IPathSmootherRayCast* arPreferredRayCast,
    const NiPoint3* arStartLocation,
    const NiPoint3* arGoalLocation,
    const BSScrapArray<BSFastNavmeshTriLocation>* arNodes,
    const BSScrapArray<BSFastNavmeshEdgeHandle>* arLinks)
{
    BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
    ignoreBadNodes.pScrapHeap = nullptr;
    ignoreBadNodes.pBuffer = nullptr;
    ignoreBadNodes.uiAllocSize = 0;
    BSTArrayBase* pBase = (BSTArrayBase*)((char*)&ignoreBadNodes + 0x18);
    BSTArrayBase_ctor(pBase);
    bool result = BSPathing_PiecewiseSmoothPath_f(
        pThis,
        arRequest,
        arSolution,
        arPreferredRayCast,
        arStartLocation,
        arGoalLocation,
        &ignoreBadNodes,
        arNodes,
        arLinks);
    if (ignoreBadNodes.pBuffer != nullptr)
    {
        BSScrapArrayAllocator_Deallocate(&ignoreBadNodes);
        ignoreBadNodes.size = 0;
    }
    BSTArrayBase_dtor(pBase);
    return result;
}
}   // namespace f4m_1424928e0

// @f4 0x1424941a0
// BSPathing::TryLockExpiredNavMeshesForWrite   bspathfind.cpp:3797
namespace f4m_1424941b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

unsigned char BSReadWriteLock_TryLockForWrite(void*);

void BSPathing_TryLockExpiredNavMeshesForWrite(Object* apArg1)
{
    BSReadWriteLock_TryLockForWrite(&apArg1->m30);
}
}   // namespace f4m_1424941b0

// @f4 0x1424941b0
// BSPathing::UnlockExpiredNavMeshesForWrite   bspathfind.cpp:3803
namespace f4m_1424941c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BSReadWriteLock_UnlockWrite(void*);

void BSPathing_UnlockExpiredNavMeshesForWrite(Object* apArg1)
{
    BSReadWriteLock_UnlockWrite(&apArg1->m30);
}
}   // namespace f4m_1424941c0

// @f4 0x1424941c0
// BSPathing::LockExpiredNavMeshesForRead   bspathfind.cpp:3809
namespace f4m_1424941d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BSReadWriteLock_LockForRead(void*);

void BSPathing_LockExpiredNavMeshesForRead(Object* apArg1)
{
    BSReadWriteLock_LockForRead(&apArg1->m30);
}
}   // namespace f4m_1424941d0

// @f4 0x1424941d0
// BSPathing::UnlockExpiredNavMeshesForRead   bspathfind.cpp:3815
namespace f4m_1424941e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    unsigned char m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0(int);
    int m8; // +0x8
};


unsigned char BSReadWriteLock_TryLockForWrite(void*);
void BSReadWriteLock_UnlockRead(void*);
void BSReadWriteLock_UnlockWrite(void*);
void BSTArrayHeapAllocator_Deallocate(Object2*);

void BSPathing_UnlockExpiredNavMeshesForRead(Object* apArg1)
{
    BSReadWriteLock_UnlockRead(&apArg1->m30);
    Object3* value10 = (Object3*)apArg1;
    if (apArg1->m28 != 0 && BSReadWriteLock_TryLockForWrite(&apArg1->m30) != 0)
    {
        Object3* value8 = (Object3*)apArg1->m18;
        Object2* value9 = (Object2*)&apArg1->m18;
        if (apArg1->m18 != 0)
        {
            Object2* sub = (Object2*)&apArg1->m18;
            Object3* value7 = (Object3*)apArg1->m18;
            if (sub->m10 != 0)
            {
                void* value2 = apArg1->m18;
                int value3 = sub->m10;
                Object3* cur = (Object3*)value2;
                unsigned __int64 cur2 = (unsigned int)value3;
                do
                {
                    if (cur->m0 != 0)
                    {
                        Object4* value6 = cur->m0;
                        if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                        {
                            value6->vf0(1);
                        }
                    }
                    cur = (Object3*)((uint8_t*)cur + 0x8);
                    cur2 = cur2 - 1;
                } while ((cur2) != 0);
                value7 = cur;
            }
            BSTArrayHeapAllocator_Deallocate(sub);
            sub->m10 = 0;
            value8 = value7;
            value9 = sub;
        }
        BSReadWriteLock_UnlockWrite(&apArg1->m30);
        value10 = value8;
    }
}
}   // namespace f4m_1424941e0

// @f4 0x142494280
// BSPathing::AddExpiredNavmesh   bspathfind.cpp:3829
namespace f4m_142494290 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);

struct GlobalMgr {
    uint8_t unk00[0x30];
    BSReadWriteLock lock30;
};

struct RefObj {
    uint8_t unk00[8];
    int32_t refCount;
};

struct Arr18;
struct AllocProxy {
    void* vtbl;
    Arr18* arr;
};

extern GlobalMgr* DAT_1458ceb18;
extern void* DAT_142c4a948;
extern int32_t BSTArrayBase_AddUninitialized(uint32_t* pCount, AllocProxy* proxy, uint32_t oldCap, uint32_t elemSize);
extern void BSPathing_UnlockExpiredNavMeshesForRead(GlobalMgr* mgr);

struct Arr18 {
    RefObj** data;
    uint32_t cap;
    uint32_t unk0c;
    uint32_t count;

    void Add(RefObj* item) {
        AllocProxy proxy;
        proxy.vtbl = &DAT_142c4a948;
        proxy.arr = this;
        int32_t idx = BSTArrayBase_AddUninitialized(&count, &proxy, cap, 8);
        if (idx != -1) {
            RefObj** slot = &data[(uint32_t)idx];
            if (slot) {
                *slot = item;
                if (item) {
                    _InterlockedIncrement((long*)&item->refCount);
                }
            }
        }
    }
};

struct Obj2494290 {
    uint8_t unk00[0x18];
    Arr18 arr18;
};

// src: PC_PDB_2019 0x142494290
void fn_142494290(Obj2494290* self, RefObj* item) {
    BSReadWriteLock_LockForRead(&DAT_1458ceb18->lock30);
    self->arr18.Add(item);
    BSPathing_UnlockExpiredNavMeshesForRead(DAT_1458ceb18);
}
}   // namespace f4m_142494290

// @f4 0x142494310
// TrianglePathWaterAndLedgeSplitter::TrianglePathWaterAndLedgeSplitter   bspathfind.cpp:3142
namespace f4m_142494320 {
uint64_t GenerateNodeForArcParameters_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

extern unsigned char DAT_14302df60[];

uint64_t TrianglePathWaterAndLedgeSplitter_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302df60);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x14) - 0x4) = value3;
    GenerateNodeForArcParameters_ctor((arg1 + 0x14));
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = 0;
    BSTArrayBase_ctor(arg1 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = 0;
    BSTArrayBase_ctor(arg1 + 0x60);
    return arg1;
}
}   // namespace f4m_142494320

// @f4 0x142494c90
// ExpiredNavmeshesAutoReadLock::ExpiredNavmeshesAutoReadLock   bspathfind.cpp:3836
namespace f4m_142494ca0 {
extern unsigned __int64 DAT_1458ceb18;
void BSReadWriteLock_LockForRead(unsigned __int64);

unsigned __int64 ExpiredNavmeshesAutoReadLock_ctor(unsigned __int64 auiArg0)
{
	BSReadWriteLock_LockForRead(DAT_1458ceb18 + 0x30);
	return auiArg0;
}
}   // namespace f4m_142494ca0

// @f4 0x142494cc0
// ExpiredNavmeshesAutoReadLock::~ExpiredNavmeshesAutoReadLock   bspathfind.cpp:3842
namespace f4m_142494cd0 {
extern void* DAT_1458ceb18;
void BSPathing_UnlockExpiredNavMeshesForRead(void*);

void ExpiredNavmeshesAutoReadLock_dtor()
{
    BSPathing_UnlockExpiredNavMeshesForRead(DAT_1458ceb18);
}
}   // namespace f4m_142494cd0

// @f4 0x142494ce0
// ExpiredNavmeshesReadLock::Lock   bspathfind.cpp:3848
namespace f4m_142494cf0 {
uint64_t BSReadWriteLock_LockForRead(uint64_t);

extern uint64_t DAT_1458ceb18;

void ExpiredNavmeshesReadLock_Lock(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1);
    if (value1 != 0) {
        return;
    }
    const uint64_t value2 = DAT_1458ceb18;
    BSReadWriteLock_LockForRead((value2 + 0x30));
    *reinterpret_cast<uint8_t*>(arg1) = 1;
    return;
}
}   // namespace f4m_142494cf0

// @f4 0x142494d10
// ExpiredNavmeshesReadLock::Unlock   bspathfind.cpp:3858
namespace f4m_142494d20 {
uint64_t BSPathing_UnlockExpiredNavMeshesForRead(uint64_t);

extern uint64_t DAT_1458ceb18;

void ExpiredNavmeshesReadLock_Unlock(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = DAT_1458ceb18;
    BSPathing_UnlockExpiredNavMeshesForRead(value2);
    *reinterpret_cast<uint8_t*>(arg1) = 0;
    return;
}
}   // namespace f4m_142494d20

// @f4 0x142494de0
// `anonymous namespace'::TangentScalerEdgeTraversalFunctor   bspathfind.cpp:2515
namespace f4m_142494df0 {
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshEdgeHandle;

// extra information of a navmesh edge
enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_UNKNOWN_M1 = -1,
    EDGE_EXTRA_INFO_UNKNOWN_0 = 0
};

// tells the ray cast of BSPathing::CheckTangents whether it may cross an edge: only edges of type -1 or 0
bool TangentScalerEdgeTraversalFunctor_f(BSFastNavmeshEdgeLocation& location, BSFastNavmeshEdgeHandle& handle, EDGE_EXTRA_INFO_TYPE type)
{
    return type == EDGE_EXTRA_INFO_UNKNOWN_M1 || type == EDGE_EXTRA_INFO_UNKNOWN_0;
}
}   // namespace f4m_142494df0

// @f4 0x142495420
// `anonymous namespace'::TripleCheckRayFromEdge   bspathfind.cpp:3314
namespace f4m_142495430 {
struct BSNavmesh;

// src: PDB 1.10.155 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// src: PDB 1.10.155 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

// src: PDB 1.10.155 (BSFastNavmeshEdgeLocation)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

};

// src: PDB 1.10.155 (FindMatchingEdgeFunctorUseHandles and NullEdgeTraversalFunctor are both empty
// policies; one stand-in object serves both parameters).
struct EdgeRaycastPolicy {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& start, const NiPoint3& end)
        : Start(start), End(end)
    {}

private:
    const BSFastNavmeshEdgeLocation& Start;
    const NiPoint3& End;
};

bool BSNavmeshRaycast_Cast(const BSNavmeshRaycast& raycast, const EdgeRaycastPolicy& match,
                   const EdgeRaycastPolicy& traverse, BSFastNavmeshEdgeLocation& location);

namespace {

// src: PDB 1.10.155 (TripleCheckRayData)
struct TripleCheckRayData {
    BSFastNavmeshEdgeLocation StartLocation;
    NiPoint3 UnitEdgeVector;
    NiPoint3 UnitPerpVector;
    float fActorRadius;
};

inline void CopyPoint(NiPoint3& point, const NiPoint3& source)
{
    point.x = source.x;
    point.y = source.y;
    point.z = source.z;
}

inline void ScalePoint(NiPoint3& point, float scale)
{
    point.x *= scale;
    point.y *= scale;
    point.z *= scale;
}

inline void AddPoint(NiPoint3& point, const NiPoint3& offset)
{
    point.x += offset.x;
    point.y += offset.y;
    point.z += offset.z;
}

inline void SubtractPoint(NiPoint3& point, const NiPoint3& offset)
{
    point.x -= offset.x;
    point.y -= offset.y;
    point.z -= offset.z;
}

// src: PC_PDB_2019 0x142495430
bool TripleCheckRayFromEdge(const TripleCheckRayData& arInData,
                           BSFastNavmeshEdgeLocation& arOutLocation)
{
    EdgeRaycastPolicy policy;
    BSFastNavmeshEdgeLocation hcenterLocation;
    BSFastNavmeshEdgeLocation hignore;
    BSFastNavmeshEdgeLocation hleftEdgeLocation;
    BSFastNavmeshEdgeLocation hrightEdgeLocation;

    // Q14: the point arithmetic is staged through these helpers in the order the game keeps it.
    NiPoint3 centerPoint = arInData.UnitPerpVector;
    ScalePoint(centerPoint, arInData.fActorRadius);
    AddPoint(centerPoint, arInData.StartLocation.Location);
    bool passed = BSNavmeshRaycast_Cast(BSNavmeshRaycast(arInData.StartLocation, centerPoint),
                                  policy, policy, hcenterLocation);
    if (passed) {
        NiPoint3 centerCheckPoint = arInData.UnitPerpVector;
        ScalePoint(centerCheckPoint, arInData.fActorRadius);
        AddPoint(centerCheckPoint, centerPoint);
        passed = BSNavmeshRaycast_Cast(BSNavmeshRaycast(hcenterLocation, centerCheckPoint),
                              policy, policy, hignore);
        if (passed) {
            NiPoint3 across = arInData.UnitEdgeVector;
            ScalePoint(across, arInData.fActorRadius);
            NiPoint3 leftEdgePoint;
            CopyPoint(leftEdgePoint, arInData.StartLocation.Location);
            SubtractPoint(leftEdgePoint, across);
            NiPoint3 rightEdgePoint;
            CopyPoint(rightEdgePoint, arInData.StartLocation.Location);
            AddPoint(rightEdgePoint, across);
            {
                BSNavmeshRaycast castToRight(arInData.StartLocation, rightEdgePoint);
                BSNavmeshRaycast castToLeft(arInData.StartLocation, leftEdgePoint);
                passed = BSNavmeshRaycast_Cast(castToLeft, policy, policy, hleftEdgeLocation) &&
                         BSNavmeshRaycast_Cast(castToRight, policy, policy, hrightEdgeLocation);
            }
            if (passed)

            {
                hleftEdgeLocation.iEdgeIndex = -1;
                hrightEdgeLocation.iEdgeIndex = -1;
                NiPoint3 leftPoint;
                CopyPoint(leftPoint, arInData.UnitPerpVector);
                ScalePoint(leftPoint, arInData.fActorRadius * 1.5f);
                AddPoint(leftPoint, leftEdgePoint);
                NiPoint3 rightPoint;
                CopyPoint(rightPoint, arInData.UnitPerpVector);
                ScalePoint(rightPoint, arInData.fActorRadius * 1.5f);
                AddPoint(rightPoint, rightEdgePoint);
                BSNavmeshRaycast rightCast(hrightEdgeLocation, rightPoint);
                BSNavmeshRaycast leftCast(hleftEdgeLocation, leftPoint);
                passed = BSNavmeshRaycast_Cast(leftCast, policy, policy, hignore) &&
                         BSNavmeshRaycast_Cast(rightCast, policy, policy, hignore);
                if (passed)
                {
                    arOutLocation.pNavMesh = hcenterLocation.pNavMesh;
                    arOutLocation.usTriangle = hcenterLocation.usTriangle;
                    arOutLocation.iEdgeIndex = hcenterLocation.iEdgeIndex;
                    CopyPoint(arOutLocation.Location, hcenterLocation.Location);
                }
            }
        }
    }
    return passed;
}

}  // namespace
}   // namespace f4m_142495430

// @f4 0x142495790
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add<BSNavmesh *>   bstarray.inl:629
namespace f4m_1424957a0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1424957a0

// @f4 0x142495800
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::Add<BSNavmesh *,unsigned short,int,NiPoint3>   bstarray.inl:665
namespace f4m_142495810 {
struct NiPoint3_142495810
{
    float x, y, z;
};

struct BSFastNavmeshEdgeLocation
{
    void* pNavmesh;                  // 0x00
    uint16_t edgeIndex;              // 0x08
    uint8_t pad0A[6];                // 0x0a
    uint32_t flags;                  // 0x10
    uint8_t pad14[4];                // 0x14
    float positionX;                 // 0x18
    float positionY;                 // 0x1c
    float positionZ;                 // 0x20
    uint8_t pad24[4];                // 0x24
};

class BSScrapArrayAllocator
{
public:
    void* heap;                      // 0x00
    BSFastNavmeshEdgeLocation* data; // 0x08
    uint32_t capacity;               // 0x10
};

class ScrapArray_142495810 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;               // 0x18
};

uint32_t BSTArray_Add_2(ScrapArray_142495810* array, void* owner, uint16_t kind, int flags, NiPoint3_142495810 pos)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(BSFastNavmeshEdgeLocation));
    if (index != 0xffffffffu) {
        float x = pos.x;
        float y = pos.y;
        float z = pos.z;
        BSFastNavmeshEdgeLocation* element = array->data + index;
        if (element) {
            element->pNavmesh = owner;
            element->edgeIndex = kind;
            element->flags = flags;
            float* position = &element->positionX;
            position[0] = x;
            position[1] = y;
            position[2] = z;
        }
    }
    return index;
}
}   // namespace f4m_142495810

// @f4 0x1424958b0
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle,NiPoint3>   bstarray.inl:641
namespace f4m_1424958c0 {
struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct BSFastNavmeshTriHandle
{
    uint64_t cell;              // 0x00
    uint16_t tri;               // 0x08
    char pad0a[6];
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& o) : cell(o.cell), tri(o.tri) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;             // 0x10
    int pad14;
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& o) : BSFastNavmeshTriHandle(o), iEdgeIndex(o.iEdgeIndex) {}
};

struct BSFastNavmeshEdgeLocation
{
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeHandle& h, const NiPoint3& p) : handle(h), position(p) {}
    BSFastNavmeshEdgeHandle handle;     // 0x00
    NiPoint3 position;                  // 0x18
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    BSFastNavmeshEdgeLocation* data;    // 0x08
    uint32_t capacity;          // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class P1, class P2>
    uint32_t Add(P1 aP0, P2 aP1);

    BSTArrayBase base;          // 0x18
};

// src: PC_PDB_2019 0x1424958c0
template <class T, class Allocator>
template <class P1, class P2>
uint32_t BSTArray<T, Allocator>::Add(P1 aP0, P2 aP1)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xffffffff)
    {
        NiPoint3 pos(aP1);
        T value(aP0, pos);
        new (&this->data[index]) T(value);
    }
    return index;
}

template uint32_t BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle, NiPoint3>(BSFastNavmeshEdgeHandle, NiPoint3);
}   // namespace f4m_1424958c0

// @f4 0x142495960
// BSPathingSolution::AddPathingNodes<BSScrapArrayAllocator>   bspathingsolution.h:457
namespace f4m_142495970 {
struct Object;

struct Member90_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x90];
	Member90_Object k90;
	unsigned int ua0;
};

void BSTArray_AppendTo(unsigned __int64, void*);

unsigned int BSPathingSolution_AddPathingNodes(Object* apThis, unsigned __int64 auiArg1)
{
	BSTArray_AppendTo(auiArg1, &apThis->k90);
	return apThis->ua0 - 1;
}
}   // namespace f4m_142495970

// @f4 0x142495990
// AllocateSufficient<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_1424959a0 {
struct BSFastNavmeshEdgeLocation;  // BSFastNavmeshEdgeLocation
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSFastNavmeshEdgeLocationArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
    }
}
}   // namespace f4m_1424959a0

// @f4 0x142495ad0
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorKeepSmartPointers,bool __cdecl(BSFastNavmeshEdgeLocation const &,BSFastNavmeshEdgeHandle const &,enum EDGE_EXTRA_INFO_TYPE)>   bsnavmeshraycast.h:78
namespace f4m_142495ae0 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int BSNavmesh_FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE BSNavmesh_GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool BSNavmeshMath_LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::BSNavmesh_GetMatchingEdge(edge, matchingEdge);
    }
};

// Finds the matching edge of the neighbouring triangle, keeping smart pointers to the navmeshes.
// src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorKeepSmartPointers {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return FindMatchingEdgeFunctorKeepSmartPointers_op_call(edge, matchingEdge);
    }

    // FindMatchingEdgeFunctorKeepSmartPointers::operator()  // src: modding community (Buffout 4 PDB)
    bool FindMatchingEdgeFunctorKeepSmartPointers_op_call(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->BSNavmesh_FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::BSNavmesh_GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->BSNavmesh_GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::BSNavmeshMath_LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->BSNavmesh_ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorKeepSmartPointers, bool(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE)>(
    FindMatchingEdgeFunctorKeepSmartPointers& matchEdge, bool(&canTraverse)(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE), BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_142495ae0

// @f4 0x142496da0
// BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>::ConstructItems<FastNavMeshEdgeLocationProxy const &>   bstarray.inl:1352
namespace f4m_142496db0 {
// src: PC_PDB_2019 0x142496db0
// BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>::ConstructItems<FastNavMeshEdgeLocationProxy const&>
// (BSPathfinding/BSPathfind.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& o) : pNavMesh(o.pNavMesh), usTriangle(o.usTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

struct FastNavMeshEdgeLocationProxy {
    BSFastNavmeshEdgeLocation Edge;
    float fSqrDistToLocation;
    float fzDelta;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::ConstructItems<const FastNavMeshEdgeLocationProxy&>(unsigned int, unsigned int, const FastNavMeshEdgeLocationProxy&);
}   // namespace f4m_142496db0

// @f4 0x142496f90
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::ConstructItems<BSNavmesh *,unsigned short,int,NiPoint3>   bstarray.inl:1394
namespace f4m_142496fa0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(BSNavmesh* mesh, unsigned short triangle)
        : pNavMesh(mesh), usTriangle(triangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;
    BSFastNavmeshEdgeHandle(BSNavmesh* mesh, unsigned short triangle, int edge)
        : BSFastNavmeshTriHandle(mesh, triangle), iEdge(edge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation(BSNavmesh* mesh, unsigned short triangle, int edge, const NiPoint3& point)
        : BSFastNavmeshEdgeHandle(mesh, triangle, edge), Location(point) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
};

template<> template<>
// src: PC_PDB_2019 0x142496fa0
void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSNavmesh*, unsigned short, int, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, BSNavmesh* aP0, unsigned short aP1, int aP2, NiPoint3 aP3)
{
    BSFastNavmeshEdgeLocation* next = static_cast<BSFastNavmeshEdgeLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshEdgeLocation(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_142496fa0

// @f4 0x1424970e0
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle,NiPoint3>   bstarray.inl:1366
namespace f4m_1424970f0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;

};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeHandle& handle, const NiPoint3& point)
        : BSFastNavmeshEdgeHandle(handle), Location(point) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1424970f0
void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, BSFastNavmeshEdgeHandle aP0, NiPoint3 aP1)
{
    BSFastNavmeshEdgeLocation* next = static_cast<BSFastNavmeshEdgeLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshEdgeLocation(aP0, aP1);
}
}   // namespace f4m_1424970f0

// @f4 0x142497250
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::CopyTo<BSNavmeshInfo const *,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_142497260 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown142497260Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142497260Functor {
    const void* const* vtable;
    Unknown142497260Allocator* allocator;
};

class Unknown142497260Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown142497260Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_SetSize(Unknown142497260Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown142497260Iterator {
public:
    explicit Unknown142497260Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown142497260Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown142497260Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown142497260Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown142497260Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown142497260Iterator<void*>(first);
    }
    Unknown142497260Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown142497260Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown142497260Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown142497260Array& other) const;

    Unknown142497260Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown142497260Array::CopyTo(Unknown142497260Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        BSTArray_SetSize(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown142497260Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_142497260

// @f4 0x1424973d0
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::CopyTo<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_1424973e0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424973e0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1424973e0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class Unknown1424973e0Object {
public:
    virtual ~Unknown1424973e0Object();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&refCount))) {
            delete this;
        }
    }

    uint32_t refCount;
};

// Holds a reference to an Unknown1424973e0Object.
struct Unknown1424973e0Ptr {
    Unknown1424973e0Ptr(const Unknown1424973e0Ptr& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    Unknown1424973e0Ptr& operator=(const Unknown1424973e0Ptr& other)
    {
        Unknown1424973e0Object* held = other.object;
        Unknown1424973e0Object* old = object;
        if (held != old) {
            if (held) {
                held->IncRef();
            }
            object = held;
            if (old) {
                old->DecRef();
            }
        }
        return *this;
    }

    Unknown1424973e0Object* object;
};

// A BSScrapArray of references.
struct Unknown1424973e0Array {
    Unknown1424973e0Ptr* Data() const { return static_cast<Unknown1424973e0Ptr*>(allocator.data); }
    Unknown1424973e0Ptr* begin() const
    {
        Unknown1424973e0Ptr* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return first;
    }
    Unknown1424973e0Ptr* end() const
    {
        Unknown1424973e0Ptr* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    bool BSTArray_CopyTo(Unknown1424973e0Array* dest) const;

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_SetSize_2(Unknown1424973e0Array* array, uint32_t count);

// Copies the references into dest: over its items when it has enough of them (then cutting it to length),
// otherwise growing it first and appending the rest. Fails when dest cannot grow.
bool Unknown1424973e0Array::BSTArray_CopyTo(Unknown1424973e0Array* dest) const
{
    uint32_t count = base.size;
    if (dest->base.size >= count) {
        uint32_t i = 0;
        for (auto& item : *this) {
            dest->Data()[i++] = item;
        }
        BSTArray_SetSize_2(dest, base.size);
        return true;
    }
    if (dest->allocator.capacity < count) {
        Unknown1424973e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &dest->allocator;
        if (!BSTArrayBase_SetAllocSize(&dest->base, functor, dest->allocator.capacity, count, sizeof(Unknown1424973e0Ptr))) {
            return false;
        }
        functor.vtable = DAT_142c496c8;
    }
    uint32_t i = 0;
    uint32_t used = dest->base.size;
    for (auto& item : *this) {
        if (i < used) {
            dest->Data()[i++] = item;
        } else {
            Unknown1424973e0Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &dest->allocator;
            uint32_t index = dest->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), dest->allocator.capacity, sizeof(Unknown1424973e0Ptr));
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                Unknown1424973e0Ptr* slot = dest->Data() + index;
                if (slot) {
                    new (slot) Unknown1424973e0Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1424973e0

// @f4 0x1424975c0
// BSNavmeshInfoPathBase<BSScrapArrayAllocator>::CopyTo<BSScrapArrayAllocator>   bsnavmeshinfopath.h:57
namespace f4m_1424975d0 {
struct Arg1;
struct Object;

struct Member20_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x20];
	Member20_Arg1 k20;
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
};

void BSTArray_CopyTo_2();
void BSTArray_CopyTo(void*, void*);

void BSNavmeshInfoPathBase_CopyTo(Object* apThis, Arg1* apArg1)
{
	BSTArray_CopyTo_2();
	BSTArray_CopyTo(&apThis->k20, &apArg1->k20);
}
}   // namespace f4m_1424975d0

// @f4 0x142498350
// FindFirstGreaterEqualSorted<float,ArrayQuickSortFunctor<float>,BSScrapArrayAllocator,float>   bstarrayalg.inl:210
namespace f4m_142498360 {
// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// Three-way comparison used by the array sort and sorted-search helpers: 1 when a > b, -1 when a < b, else 0.
// src: PC_PDB_2019 (name)
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& a, const T& b) const {
        if (a > b) return 1;
        if (a < b) return -1;
        return 0;
    }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor, bool& arbFoundExact);

// Binary search of a sorted array: the index of an element equal to arValue (arbFoundExact set), otherwise the index
// of the first element greater than arValue (the array's size when there is none).
// src: PC_PDB_2019 0x142498360
template <>
unsigned int FindFirstGreaterEqualSorted<float, ArrayQuickSortFunctor<float>, BSScrapArrayAllocator, float>(
    const BSTArray<float, BSScrapArrayAllocator>& arArray, const float& arValue, const ArrayQuickSortFunctor<float>& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiFound = (unsigned int)-1;
    int iLow = 0;
    unsigned int uiResult = 0;
    if (arArray.GetSize() != 0) {
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiFound == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[uiMid]);
            if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else if (iCmp == 0) {
                uiFound = uiMid;
                arbFoundExact = true;
            } else {
                iLow = uiMid + 1;
            }
        }
        if (uiFound != (unsigned int)-1) {
            uiResult = uiFound;
        } else {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace f4m_142498360

// @f4 0x1424983f0
// FindFirstGreaterEqualSorted<float,BSScrapArrayAllocator>   bstarrayalg.inl:274
namespace f4m_142498400 {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.  src: RTTI
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray;

// BSTArray<float, BSScrapArrayAllocator>
template <>
class BSTArray<float, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, T& key);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<float, BSScrapArrayAllocator>(BSTArray<float, BSScrapArrayAllocator>& array, float& key)
{
    ArrayQuickSortFunctor<float> compare;
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            float& item = static_cast<float*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_142498400

// @f4 0x142498910
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned in   bstscattertable.h:342
namespace f4m_142498920 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_142498920

// @f4 0x142498980
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::Insert<BSNavmesh *,unsigned short,int,NiPoint3>   bstarray.inl:835
namespace f4m_142498990 {
struct Vec3_142498990
{
    Vec3_142498990(float x, float y, float z) throw() : x(x), y(y), z(z) {}
    float x, y, z;
};

struct Element_142498990
{
    Element_142498990(void* target, uint16_t kind, uint32_t flags, float x, float y, float z) throw()
        : target(target), kind(kind), flags(flags), position(x, y, z)
    {
    }

    void* target;               // 0x00
    uint16_t kind;              // 0x08
    char pad0a[6];
    uint32_t flags;             // 0x10
    char pad14[4];
    Vec3_142498990 position;    // 0x18
    char pad24[4];
};

class ScrapArray_142498990 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18

    bool BSTArray_Insert(uint32_t index, void* target, uint16_t kind, uint32_t flags, const Vec3_142498990* vec);
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool ScrapArray_142498990::BSTArray_Insert(uint32_t index, void* target, uint16_t kind, uint32_t flags, const Vec3_142498990* vec)
{
    uint32_t cap = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = BSTArrayBase_InsertUninitialized(&base, functor, oldData, cap, index, 0x28);
    if (ok)
    {
        float x = vec->x;
        float y = vec->y;
        float z = vec->z;
        new (&((Element_142498990*)data)[index]) Element_142498990(target, kind, flags, x, y, z);
    }
    return ok;
}
}   // namespace f4m_142498990

// @f4 0x142498a60
// BSNavmeshInfoPathBase<BSScrapArrayAllocator>::BSNavmeshInfoPathBase<BSScrapArrayAllocator>   bsnavmeshinfopath.h:51
namespace f4m_142498a70 {
extern "C" void BSTArrayBase_ctor(void* self);

struct FUN_142498a70_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" FUN_142498a70_Struct* BSNavmeshInfoPathBase_ctor(FUN_142498a70_Struct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x18);
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x38);
    return self;
}
}   // namespace f4m_142498a70

// @f4 0x142498ab0
// BSScrapArray<IPathingNodeGenerator *>::BSScrapArray<IPathingNodeGenerator *>   bsscraparray.inl:23
namespace f4m_142498ac0 {
struct InitializedOwner142498ac0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142498ac0* BSScrapArray_ctor(InitializedOwner142498ac0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142498ac0

// @f4 0x142498ae0
// BSScrapArray<ISmoothingRayValidator *>::BSScrapArray<ISmoothingRayValidator *>   bsscraparray.inl:23
namespace f4m_142498af0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_ctor_2(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_142498af0

// @f4 0x142498b10
// BSScrapArray<BSFastNavmeshEdgeLocation>::BSScrapArray<BSFastNavmeshEdgeLocation>   bsscraparray.inl:35
namespace f4m_142498b20 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFastNavmeshEdgeLocation>: a BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>.
class BSFastNavmeshEdgeLocationScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshEdgeLocationScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshEdgeLocationScrapArray* BSFastNavmeshEdgeLocationScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
    return this;
}
}   // namespace f4m_142498b20

// @f4 0x142498b80
// BSScrapArray<CrossedTriangle>::BSScrapArray<CrossedTriangle>   bsscraparray.inl:48
namespace f4m_142498b90 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor_3(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142498b90

// @f4 0x142498ba0
// BSScrapArray<FastNavMeshEdgeLocationProxy>::BSScrapArray<FastNavMeshEdgeLocationProxy>   bsscraparray.inl:23
namespace f4m_142498bb0 {
struct InitializedOwner142498bb0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142498bb0* BSScrapArray_ctor_4(InitializedOwner142498bb0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142498bb0

// @f4 0x142498bd0
// BSScrapArray<TrianglePathSegment>::BSScrapArray<TrianglePathSegment>   bsscraparray.inl:48
namespace f4m_142498be0 {
struct Sub_FUN_141b10d00 {
    Sub_FUN_141b10d00() throw();
    void* pad;
};

struct Obj_FUN_142498be0 {
    void* a;
    void* b;
    uint32_t c;
    Sub_FUN_141b10d00 sub;

    Obj_FUN_142498be0(uint32_t x, uint32_t y) throw();
};

void BSTArray_InitialSetup(Obj_FUN_142498be0* self, uint32_t x, uint32_t y) throw();

Obj_FUN_142498be0::Obj_FUN_142498be0(uint32_t x, uint32_t y) throw()
    : a(0), b(0), c(0)
{
    BSTArray_InitialSetup(this, x, y);
}
}   // namespace f4m_142498be0

// @f4 0x142498c20
// BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >::BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >   bsscraparray.inl:35
namespace f4m_142498c30 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>>: a BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>.
class BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray* BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace f4m_142498c30

// @f4 0x142498c90
// BSScrapArray<BSPathingNode>::BSScrapArray<BSPathingNode>   bsscraparray.inl:35
namespace f4m_142498ca0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSPathingNode>: a BSTArray<BSPathingNode, BSScrapArrayAllocator>.
class BSPathingNodeScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathingNodeScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathingNodeScrapArray* BSPathingNodeScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 72  /* sizeof(BSPathingNode) */);
    return this;
}
}   // namespace f4m_142498ca0

// @f4 0x142498d00
// BSTArray<IPathingNodeGenerator *,BSScrapArrayAllocator>::BSTArray<IPathingNodeGenerator *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_142498d10 {
struct InitializedOwner142498d10 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142498d10* BSTArray_ctor_2(InitializedOwner142498d10* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142498d10

// @f4 0x142498d30
// BSTArray<ISmoothingRayValidator *,BSScrapArrayAllocator>::BSTArray<ISmoothingRayValidator *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_142498d40 {
struct InitializedOwner142498d40 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142498d40* BSTArray_ctor_3(InitializedOwner142498d40* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142498d40

// @f4 0x142498d60
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_142498d70 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>
class BSFastNavmeshEdgeLocationScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshEdgeLocationScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshEdgeLocationScrapBSTArray* BSFastNavmeshEdgeLocationScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
    return this;
}
}   // namespace f4m_142498d70

// @f4 0x142498dd0
// BSTArray<CrossedTriangle,BSScrapArrayAllocator>::BSTArray<CrossedTriangle,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_142498de0 {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* BSTArray_ctor(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::BSTArray_ctor(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_142498de0

// @f4 0x142498e60
// BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>::BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_142498e70 {
struct InitializedOwner142498e70 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142498e70* BSTArray_ctor_4(InitializedOwner142498e70* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142498e70

// @f4 0x142498e90
// BSTArray<`anonymous namespace'::SegmentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::BSTArray<`anonymous namespace'::SegmentData,BSTAlignedScrapArrayAllocator<16>::Allocator>   bstarray.inl:56
namespace f4m_142498ea0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const DAT_14302e0d8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);
extern void BSTAlignedScrapArrayAllocatorBase_ctor(void*);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedScrapArrayFor40ByteEntries(uint8_t* fields, uint32_t count) {
    BSTAlignedScrapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_14302e0d8, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x40);
    return fields;
}
}   // namespace f4m_142498ea0

// @f4 0x142498ef0
// BSTArray<`anonymous namespace'::TangentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::BSTArray<`anonymous namespace'::TangentData,BSTAlignedScrapArrayAllocator<16>::Allocator>   bstarray.inl:56
namespace f4m_142498f00 {
template <int Alignment>
class BSTAlignedScrapArrayAllocator
{
public:
    void* scrapHeap;
    void* entries;
    uint32_t capacity;

    BSTAlignedScrapArrayAllocator();

    struct AllocatorFunctor
    {
        virtual bool Reserve(uint32_t capacity, uint32_t elementSize);
        BSTAlignedScrapArrayAllocator* allocator;

        explicit AllocatorFunctor(BSTAlignedScrapArrayAllocator* source) : allocator(source) {}
    };
};

typedef BSTAlignedScrapArrayAllocator<16> AlignedAllocator;

struct ArrayCount
{
    uint32_t size;

    ArrayCount();
};

AlignedAllocator* BSTAlignedScrapArrayAllocatorBase_ctor(AlignedAllocator* allocator);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);
bool BSTArrayBase_InitialReserve(ArrayCount* count, AlignedAllocator::AllocatorFunctor* allocator,
    uint32_t capacity, uint32_t elementSize);

template <int Alignment>
inline BSTAlignedScrapArrayAllocator<Alignment>::BSTAlignedScrapArrayAllocator()
{
    BSTAlignedScrapArrayAllocatorBase_ctor(this);
}

inline ArrayCount::ArrayCount()
{
    BSTArrayBase_ctor(this);
}

struct AlignedScrapArray : AlignedAllocator
{
    ArrayCount count;

    AlignedScrapArray(uint32_t capacity)
    {
        AllocatorFunctor reserve(this);
        BSTArrayBase_InitialReserve(&count, &reserve, capacity, 32);
    }

    AlignedScrapArray* BSTArray_ctor_5(uint32_t capacity);
};

AlignedScrapArray* AlignedScrapArray::BSTArray_ctor_5(uint32_t capacity)
{
    this->AlignedScrapArray::AlignedScrapArray(capacity);
    return this;
}
}   // namespace f4m_142498f00

// @f4 0x142498f50
// BSTArray<TrianglePathSegment,BSScrapArrayAllocator>::BSTArray<TrianglePathSegment,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_142498f60 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_ctor_6(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_142498f60

// @f4 0x142498fa0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_142498fb0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
class BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace f4m_142498fb0

// @f4 0x142499010
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::BSTArray<BSPathingNode,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_142499020 {
void BSTArrayBase_ctor(void* array);
void BSTArrayBase_InitialReserve(void* array, void* functor, uint32_t count, uint32_t itemSize);

class BSScrapArrayAllocator;

struct ScrapArray {
    void* field0;
    void* field8;
    uint32_t field10;
    uint32_t reserved;
    BSTArrayBase array;
};

// src: modding community - BSTArray of 0x48-byte records with a BSScrapArrayAllocator,
// initialised with room for `count` elements.
ScrapArray* InitRecordScrapArray(ScrapArray* self, uint32_t count)
{
    self->field0 = nullptr;
    self->field8 = nullptr;
    self->field10 = 0;
    BSTArrayBase_ctor(&self->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    BSTArrayBase_InitialReserve(&self->array, &functor, count, 0x48);
    return self;
}
}   // namespace f4m_142499020

// @f4 0x142499120
// BSTAlignedScrapArrayAllocator<16>::Allocator::Allocator   bstalignedscraparrayallocator.h:123
namespace f4m_142499130 {
void BSTAlignedScrapArrayAllocatorBase_ctor(void* apThis);

void* BSTAlignedScrapArrayAllocator_Allocator_ctor(void* apThis)
{
	BSTAlignedScrapArrayAllocatorBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142499130

// @f4 0x142499170
// AngleSinCos::AngleSinCos   anglesincos.h:71
namespace f4m_142499180 {
struct Vector2 {
    Vector2* AngleSinCos_ctor(float angle);

    float x;
    float y;
};

// Sets the vector to the unit vector at the given angle (in radians) and returns it.
Vector2* Vector2::AngleSinCos_ctor(float angle)
{
    x = cosf(angle);
    y = sinf(angle);
    return this;
}
}   // namespace f4m_142499180

// @f4 0x1424993c0
// `anonymous namespace'::PathSmootherRayCastBuildNodesForLargeZDelta::PathSmootherRayCastBuildNodesForLargeZDelta   bspathfind.cpp:3022
namespace f4m_1424993d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x1];
    unsigned char m9; // +0x9
    uint8_t pada[0x6];
    unsigned char m10; // +0x10
    uint8_t pad11[0x4f];
    void* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_14302e0c0[];
void PathSmootherAddNodeForLargeZDeltaFunctor_ctor(void*, void*, void*, void*, void*, float, float, unsigned char);

Object* PathSmootherRayCastBuildNodesForLargeZDelta_ctor(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7, float apArg8, float apArg9, unsigned char apArg10)
{
    apArg1->m0 = DAT_14302e0c0;
    apArg1->m9 = apArg2->m10;
    PathSmootherAddNodeForLargeZDeltaFunctor_ctor(&apArg1->m10, apArg4, apArg5, apArg6, apArg7, apArg8, apArg9, apArg10);
    apArg1->m60 = apArg3;
    return apArg1;
}
}   // namespace f4m_1424993d0

// @f4 0x142499460
// `anonymous namespace'::SortIntersectingEdgesFunctor::SortIntersectingEdgesFunctor   bspathfind.cpp:391
namespace f4m_142499470 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x1f];
    Object4* m28;
    void* m30;
    float m38;
    float m3c;
    float m40;
    Object* SortIntersectingEdgesFunctor_ctor(void* apArg2, float apArg3, float apArg4, float apArg5, Object3* apArg6);
};

struct Object2
{
    void* __restrict m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x8];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned int m10;
    uint8_t pad14[0x4];
    int m18;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_14302e090[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayBase_SetAllocSize(void*, void*, int, int, int);

Object* Object::SortIntersectingEdgesFunctor_ctor(void* apArg2, float apArg3, float apArg4, float apArg5, Object3* apArg6)
{
    StackObj30 tmp;
    void* allocatorVtable;
    allocatorVtable = DAT_142c49db8;
    auto t1 = (uint8_t*)this;
    Object2* sub = (Object2*)(t1 + 8);
    this->m0 = (DAT_14302e090);
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    auto t2 = (uint8_t*)sub;
    BSTArrayBase_ctor(t2 + 0x18);
    tmp.m0 = allocatorVtable;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve((uint8_t*)sub + 0x18, &tmp, 0xa, 4);
    this->m38 = apArg3 * apArg3;
    this->m3c = apArg4;
    this->m40 = apArg5;
    this->m28 = (Object4*)apArg6;
    this->m30 = apArg2;
    if (0 != apArg6->m8)
    {
        apArg6->m18 = 0;
    }
    Object4* edges = this->m28;
    unsigned int hoist0 = edges->m18;
    unsigned int hoist1 = edges->m10;
    if ((hoist0 + 0xa) > hoist1)
    {
        tmp.m0 = allocatorVtable;
        tmp.m8 = edges;
        BSTArrayBase_SetAllocSize((uint8_t*)edges + 0x18, &tmp, hoist1, hoist0 + 0xa, 0x28);
    }
    return this;
}
}   // namespace f4m_142499470

// @f4 0x142499580
// TrianglePathSegment::TrianglePathSegment
namespace f4m_142499590 {
// The shared BSTArray header does not declare this constructor; call it by its
// placeholder as a free function taking the object pointer.
extern "C" void* BSTArrayBase_ctor(void* array);

// Stand-in for the owning object, laid out from the fields this routine touches.
// src: reasoned name from the field layout (two array headers at +0x68 and +0x88)
class Owner {
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t field20;
    uint64_t unk28, unk30, unk38, unk40;
    uint64_t field48, field50, field58;
    uint32_t field60;
    uint32_t unk64;
    uint32_t array68;
    uint32_t unk6c;
    uint64_t field70, field78;
    uint32_t field80;
    uint32_t unk84;
    uint32_t array88;
    uint32_t unk8c;

    Owner* TrianglePathSegment_ctor();
};

Owner* Owner::TrianglePathSegment_ctor()
{
    field20 = 0;
    field48 = 0;
    field50 = 0;
    field58 = 0;
    field60 = 0;
    BSTArrayBase_ctor(&array68);
    field70 = 0;
    field78 = 0;
    field80 = 0;
    BSTArrayBase_ctor(&array88);
    return this;
}
}   // namespace f4m_142499590

// @f4 0x142499610
// BSScrapArray<IPathingNodeGenerator *>::~BSScrapArray<IPathingNodeGenerator *>
namespace f4m_142499620 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142499620

// @f4 0x142499640
// BSScrapArray<ISmoothingRayValidator *>::~BSScrapArray<ISmoothingRayValidator *>
namespace f4m_142499650 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142499650

// @f4 0x142499670
// BSScrapArray<BSFastNavmeshEdgeLocation>::~BSScrapArray<BSFastNavmeshEdgeLocation>
namespace f4m_142499680 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142499680

// @f4 0x1424996a0
// BSScrapArray<CrossedTriangle>::~BSScrapArray<CrossedTriangle>
namespace f4m_1424996b0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424996b0

// @f4 0x1424996d0
// BSScrapArray<FastNavMeshEdgeLocationProxy>::~BSScrapArray<FastNavMeshEdgeLocationProxy>
namespace f4m_1424996e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_5();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_5()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424996e0

// @f4 0x142499700
// BSScrapArray<TrianglePathSegment>::~BSScrapArray<TrianglePathSegment>
namespace f4m_142499710 {
extern void TrianglePathSegment_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_dtor_6(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                TrianglePathSegment_dtor(data);
                data += 0x90;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_142499710

// @f4 0x142499760
// BSTArray<IPathingNodeGenerator *,BSScrapArrayAllocator>::~BSTArray<IPathingNodeGenerator *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142499770 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142499770

// @f4 0x142499790
// BSTArray<ISmoothingRayValidator *,BSScrapArrayAllocator>::~BSTArray<ISmoothingRayValidator *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424997a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424997a0

// @f4 0x1424997c0
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::~BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424997d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424997d0

// @f4 0x1424997f0
// BSTArray<CrossedTriangle,BSScrapArrayAllocator>::~BSTArray<CrossedTriangle,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142499800 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_5();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_5()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142499800

// @f4 0x142499820
// BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>::~BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142499830 {
// BSScrapArrayAllocator  // src: PDB 1.10.155
struct ScrapArrayAllocator
{
    void* pScrapHeap;      // +0x00
    void* pBuffer;         // +0x08
    uint32_t uiAllocSize;  // +0x10
};

// BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
void BSScrapArrayAllocator_Deallocate(ScrapArrayAllocator* apAllocator);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct __declspec(align(8)) FastNavMeshEdgeLocationArray
{
    ScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;              // +0x18
};

// BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::~BSTArray  // src: PDB 1.10.155
void BSTArray_dtor_6(FastNavMeshEdgeLocationArray* this_)
{
    if (this_->allocator.pBuffer != nullptr)
    {
        BSScrapArrayAllocator_Deallocate(&this_->allocator);
        this_->base.size = 0;
    }
    BSTArrayBase_dtor(&this_->base);
}
}   // namespace f4m_142499830

// @f4 0x142499850
// BSTArray<`anonymous namespace'::SegmentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::~BSTArray<`anonymous namespace'::SegmentData,BSTAlignedScrapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_142499860 {
extern "C" void BSTAlignedScrapArrayAllocatorBase_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTAlignedScrapArrayAllocatorBase_dtor(void* self);

extern "C" void BSTArray_dtor_7(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<uint64_t*>(p + 8) != 0) {
        BSTAlignedScrapArrayAllocatorBase_Deallocate(self);
        *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
    }
    BSTArrayBase_dtor(p + 0x18);
    BSTAlignedScrapArrayAllocatorBase_dtor(self);
}
}   // namespace f4m_142499860

// @f4 0x142499890
// BSTArray<`anonymous namespace'::TangentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::~BSTArray<`anonymous namespace'::TangentData,BSTAlignedScrapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_1424998a0 {
extern "C" void BSTAlignedScrapArrayAllocatorBase_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTAlignedScrapArrayAllocatorBase_dtor(void* self);

extern "C" void BSTArray_dtor_8(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<uint64_t*>(p + 8) != 0) {
        BSTAlignedScrapArrayAllocatorBase_Deallocate(self);
        *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
    }
    BSTArrayBase_dtor(p + 0x18);
    BSTAlignedScrapArrayAllocatorBase_dtor(self);
}
}   // namespace f4m_1424998a0

// @f4 0x1424998d0
// BSTArray<TrianglePathSegment,BSScrapArrayAllocator>::~BSTArray<TrianglePathSegment,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1424998e0 {
struct Entry_1424998e0
{
    char data[0x90];
};

void TrianglePathSegment_dtor(Entry_1424998e0* entry) throw();

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct Owner_1424998e0
{
    void* unknown00;                // 0x00
    Entry_1424998e0* data;          // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase_FUN_141b10fc0 base;    // 0x18
};

void BSScrapArrayAllocator_Deallocate(Owner_1424998e0* owner) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

void BSTArray_dtor_9(Owner_1424998e0* owner)
{
    Entry_1424998e0* entry = owner->data;
    if (entry)
    {
        uint32_t count = owner->base.size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                TrianglePathSegment_dtor(entry);
                ++entry;
            } while (--n);
        }
        BSScrapArrayAllocator_Deallocate(owner);
        owner->base.size = 0;
    }
    BSTArrayBase_dtor(&owner->base);
}
}   // namespace f4m_1424998e0

// @f4 0x1424999c0
// PathSmootherAddNodeForLargeZDeltaFunctor::~PathSmootherAddNodeForLargeZDeltaFunctor
namespace f4m_1424999d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void PathSmootherAddNodeForLargeZDeltaFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::PathSmootherAddNodeForLargeZDeltaFunctor_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1424999d0

// @f4 0x1424999f0
// `anonymous namespace'::PathSmootherRayCastBuildNodesForLargeZDelta::~PathSmootherRayCastBuildNodesForLargeZDelta   bspathfind.cpp:3027
namespace f4m_142499a00 {
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern "C" void BSScrapArrayAllocator_Deallocate(void* allocator) throw();
extern "C" void IPathSmootherRayCast_dtor(void* obj) throw();

extern const void* const DAT_14302e0c0[];

struct BSScrapArrayAllocatorData {
    void* allocator;
    void* data;
    uint64_t pad10;
};

struct PathSmootherRayCastBuildNodesForLargeZDeltaData {
    BSScrapArrayAllocatorData allocator;
    BSTArrayBase base;
};

class IPathSmootherRayCast {
public:
    virtual ~IPathSmootherRayCast() throw();
};

namespace {

class PathSmootherRayCastBuildNodesForLargeZDelta : public IPathSmootherRayCast {
public:
    virtual ~PathSmootherRayCastBuildNodesForLargeZDelta() throw();

    uint64_t pad08;
    PathSmootherRayCastBuildNodesForLargeZDeltaData nodes;
};

// src: PC_PDB_2019 0x142499a00
PathSmootherRayCastBuildNodesForLargeZDelta::~PathSmootherRayCastBuildNodesForLargeZDelta() throw()
{
    PathSmootherRayCastBuildNodesForLargeZDeltaData* nodesPtr = &nodes;
    *reinterpret_cast<const void* const**>(this) = DAT_14302e0c0;
    if (nodesPtr->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&nodesPtr->allocator);
        nodesPtr->base.size = 0;
    }
    BSTArrayBase_dtor(&nodesPtr->base);
}

}
}   // namespace f4m_142499a00

// @f4 0x142499a90
// TrianglePathSegment::~TrianglePathSegment
namespace f4m_142499aa0 {
void BSScrapArrayAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);

struct RefObject {
    void** vtbl;
    uint32_t refCount;
};

struct Arr {
    uint64_t header;
    void* data;
    uint64_t capacity;
    uint32_t size;
};

struct Target {
    uint8_t pad0[0x20];
    RefObject* ref20;
    uint8_t pad28[0x20];
    RefObject* ref48;
    Arr arrA;
    Arr arrB;
};

static inline void Release(RefObject* obj)
{
    if (obj)
    {
        if (_InterlockedDecrement((long*)((uint8_t*)obj + 8)) == 0)
        {
            ((void(*)(RefObject*, int))obj->vtbl[0])(obj, 1);
        }
    }
}

static inline void ClearArr(Arr* a)
{
    if (a->data != 0)
    {
        BSScrapArrayAllocator_Deallocate(a);
        a->size = 0;
    }
    BSTArrayBase_dtor(&a->size);
}

void TrianglePathSegment_dtor(Target* t)
{
    ClearArr(&t->arrB);
    ClearArr(&t->arrA);
    Release(t->ref48);
    Release(t->ref20);
}
}   // namespace f4m_142499aa0

// @f4 0x142499b20
// TrianglePathSplitData::~TrianglePathSplitData
namespace f4m_142499b30 {
// Reference-counted object released here.  src: reasoned name
struct RefObject;

struct RefVtbl {
    void (*release)(RefObject* self, int mode);    // +0
};

struct RefObject {
    RefVtbl* vtable;            // +0
    volatile long refCount;     // +8
};

// Owner of the two references.  src: reasoned name
struct RefOwner {
    char pad000[0x20];
    RefObject* second;          // +0x20
    char pad028[0x20];
    RefObject* first;           // +0x48
};

// Releases both references held by the object.  src: reasoned name
void TrianglePathSplitData_dtor(RefOwner* self)
{
    RefObject* first = self->first;
    if (first && _InterlockedDecrement(&first->refCount) == 0)
        first->vtable->release(first, 1);

    RefObject* second = self->second;
    if (second && _InterlockedDecrement(&second->refCount) == 0)
        second->vtable->release(second, 1);
}
}   // namespace f4m_142499b30

// @f4 0x142499bc0
// TrianglePathSplitLocationAndAction::operator=
namespace f4m_142499bd0 {
class SharedResource {
public:
    virtual ~SharedResource();

    volatile long refCount;
};

struct ResourcePointer {
    ResourcePointer& operator=(const ResourcePointer& other) {
        SharedResource* incoming = other.object;
        SharedResource* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    SharedResource* object;
};

struct ShaderBinding {
    ShaderBinding& TrianglePathSplitLocationAndAction_op_assign(const ShaderBinding& other);

    uint64_t key;
    uint16_t slot;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t unk1c;
    ResourcePointer resource;
};

// Copy-assigns the binding.
ShaderBinding& ShaderBinding::TrianglePathSplitLocationAndAction_op_assign(const ShaderBinding& other) {
    key = other.key;
    slot = other.slot;
    a = other.a;
    b = other.b;
    c = other.c;
    resource = other.resource;
    return *this;
}
}   // namespace f4m_142499bd0

// @f4 0x142499e30
// `anonymous namespace'::EdgeTraversal3FunctorWrapper<`anonymous namespace'::EdgeFilterFunctor_NoLedgesNoWater,PathSmootherAddNodeForLargeZDeltaFunctor,A0xb07dcb94::CheckLineOfSightFilterAdapter>::opera   bspathfind.cpp:2921
namespace f4m_142499e40 {
// src: PC_PDB_2019 0x142499e40
struct BSFastNavmeshEdgeLocation;
// src: PC_PDB_2019 0x142499e40
struct BSFastNavmeshEdgeHandle;
// src: PC_PDB_2019 0x142499e40
enum EDGE_EXTRA_INFO_TYPE : int;

// src: symbol map 0x142557d20
class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    // src: symbol map 0x142557d20
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);
};

struct EdgeFilter_142499e40;

bool EdgeFilterFunctor_NoLedgesNoWater_op_call(EdgeFilter_142499e40*, const BSFastNavmeshEdgeLocation&, const BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE);

struct LineOfSightCheck_142499e40 {
    virtual void unk00();
    virtual bool unk08(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest);
};

struct LineOfSightAdapter_142499e40 {
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType) {
        bool bResult = false;
        if (!pCheck || pCheck->unk08(arSource, arDest)) {
            bResult = aEdgeType != 1;
        }
        return bResult;
    }

    LineOfSightCheck_142499e40* pCheck;
};

struct Wrapper_142499e40 {
    EdgeFilter_142499e40* pFilter;
    PathSmootherAddNodeForLargeZDeltaFunctor* pAddNode;
    LineOfSightAdapter_142499e40* pLineOfSight;
};

// src: PC_PDB_2019 0x142499e40
bool EdgeTraversal3FunctorWrapper_op_call(Wrapper_142499e40* apThis, const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType) {
    if (EdgeFilterFunctor_NoLedgesNoWater_op_call(apThis->pFilter, arSource, arDest, aEdgeType)
        && (*apThis->pAddNode)(arSource, arDest, aEdgeType)
        && (*apThis->pLineOfSight)(arSource, arDest, aEdgeType)) {
        return true;
    }
    return false;
}
}   // namespace f4m_142499e40

// @f4 0x142499ec0
// `anonymous namespace'::CheckLineOfSightFilterAdapter::operator()   bspathfind.cpp:922
namespace f4m_142499ed0 {
class Inner {
public:
    virtual void Slot0();
    virtual bool Check();
};

class Holder {
public:
    bool Test(void* a, void* b, int mode);

    Inner* obj;
};

bool Holder::Test(void* a, void* b, int mode)
{
    Inner* o = obj;
    bool result = true;
    if (o) {
        result = o->Check();
    }
    if (result) {
        result = (mode != 1);
    }
    return result;
}
}   // namespace f4m_142499ed0

// @f4 0x142499ef0
// `anonymous namespace'::CheckSphereVisitor::operator()   bspathfind.cpp:2209
namespace f4m_142499f00 {
struct Vector16 {
    float x;
    float y;
    float z;
    float w;
};

bool BSNavmesh_GetEdgeVertices(void* source, uint16_t index, uint32_t flags, Vector16* first, Vector16* second);
bool BSNavmeshMath_DoCircleAndSegmentIntersect(void* shape, float radius, Vector16* first, Vector16* second);

struct ClearanceVisitor {
    uint32_t CheckSphereVisitor_op_call(void* source, uint16_t index, uint32_t flags);

    uint64_t unk00;
    uint8_t shape[0xc];
    float radius;
    bool blocked;
};

// Records whether the segment is clear of the shape.
uint32_t ClearanceVisitor::CheckSphereVisitor_op_call(void* source, uint16_t index, uint32_t flags) {
    Vector16 second;
    Vector16 first;
    blocked = BSNavmesh_GetEdgeVertices(source, index, flags, &first, &second) && !BSNavmeshMath_DoCircleAndSegmentIntersect(shape, radius, &first, &second);
    return blocked != false;
}
}   // namespace f4m_142499f00

// @f4 0x142499f70
// `anonymous namespace'::EdgeFilterFunctor_NoLedgesNoWater::operator()   bspathfind.cpp:2958
namespace f4m_142499f80 {
// One navmesh triangle (24 bytes); only what this function needs.
struct BSNavmeshTriangle {
    unsigned short ausVertices[3];        // 0x00
    unsigned short ausEdges[3];           // 0x06
    float fCoverValue;                    // 0x0c
    unsigned int uiCoverFlags;            // 0x10
    unsigned char ucFlag0 : 1;            // 0x14 bit 0
    unsigned char ucFlag1 : 1;            //      bit 1
    unsigned char bLedge : 1;             //      bit 2
    unsigned char ucFlag3 : 1;            //      bit 3
    unsigned char bWater : 1;             //      bit 4
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSNavmesh {
public:
    char acUnknown[0x28];                 // 0x00
    BSNavmeshTriangle* pTriangles;        // 0x28 (BSTArray data)
};

// src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    const BSNavmeshTriangle* GetTriangle() const { return pNavmesh ? &pNavmesh->pTriangles[usTriangle] : 0; }

    BSNavmesh* pNavmesh;                  // 0x00
    unsigned short usTriangle;            // 0x08
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;                       // 0x10
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle {
    NiPoint3 Location;                    // 0x18
};

enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1,            // reasoned names
    EDGE_EXTRA_INFO_PORTAL = 0,
    EDGE_EXTRA_INFO_LEDGE_UP = 1
};

namespace {

// Lets a path cross only flat, dry edges.  src: PC_PDB_2019 (name); flag names reasoned
class EdgeFilterFunctor_NoLedgesNoWater {
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    unsigned char ucOption0 : 1;          // bit 0
    unsigned char ucOption1 : 1;          // bit 1
    unsigned char ucOption2 : 1;          // bit 2
    unsigned char bAllowWater : 1;        // bit 3
    unsigned char bAvoidFlag0 : 1;        // bit 4
};

// src: PC_PDB_2019 0x142499f80
bool EdgeFilterFunctor_NoLedgesNoWater::operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest,
                                                     EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    const BSNavmeshTriangle* pSourceTri = arSource.GetTriangle();
    const BSNavmeshTriangle* pDestTri = arDest.GetTriangle();
    if (!pSourceTri || !pDestTri)
        return false;

    // Q14: the order of these flag reads is the one that reproduces the game's instruction order
    const bool bSourceLedge = pSourceTri->bLedge;
    const bool bDestFlag0 = pDestTri->ucFlag0;
    const bool bDestLedge = pDestTri->bLedge;
    const bool bIgnoreFlag0 = !bAvoidFlag0;
    const bool bDestWater = pDestTri->bWater;
    const bool bAllowsWater = bAllowWater;

    if (aEdgeType != EDGE_EXTRA_INFO_NONE && aEdgeType != EDGE_EXTRA_INFO_PORTAL)
        return false;
    if (bSourceLedge || bDestLedge)
        return false;
    if (!bIgnoreFlag0 && bDestFlag0)
        return false;
    if (!bAllowsWater && bDestWater)
        return false;
    return true;
}

} // namespace
}   // namespace f4m_142499f80

// @f4 0x14249a150
// FindMatchingEdgeFunctorKeepSmartPointers::operator()   bsnavmeshraycast.h:225
namespace f4m_14249a160 {
struct BSTSmartPointerIntrusiveRefCount;

class BSNavmesh;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) throw() : pPtr(rhs.pPtr) { if (pPtr) pPtr->IncRef(); }
    ~BSTSmartPointer() throw() { if (pPtr) pPtr->DecRef(); }
    bool operator!=(const BSTSmartPointer& rhs) const throw() { return pPtr != rhs.pPtr; }
    T* get() const throw() { return pPtr; }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual void ScalarDeletingDestructor(unsigned int auiFlags) throw() = 0;
    bool GetMatchingEdge(unsigned short ausTriangle, int aiEdge, BSTSmartPointer<BSNavmesh>& arspMesh, unsigned short& arusTriangle, int& ariEdge) throw();

    void IncRef() throw() { _InterlockedIncrement(&iRefCount); }
    void DecRef() throw() { if (_InterlockedDecrement(&iRefCount) == 0) ScalarDeletingDestructor(1); }

    volatile long iRefCount;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool empty() const throw() { return size == 0; }
    T& back() throw() { return static_cast<T*>(data)[size - 1]; }
    unsigned int push_back(const T& item) throw()
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&static_cast<T*>(data)[index]) T(item);
        return index;
    }
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

class FindMatchingEdgeFunctorKeepSmartPointers {
public:
    bool operator()(const BSFastNavmeshEdgeHandle& arSource, BSFastNavmeshEdgeHandle& arDest) throw();

    BSScrapArray<BSTSmartPointer<BSNavmesh> >& rKeepMeshes;
};

// src: PC_PDB_2019 0x14249a160
bool FindMatchingEdgeFunctorKeepSmartPointers::operator()(const BSFastNavmeshEdgeHandle& arSource, BSFastNavmeshEdgeHandle& arDest) throw()
{
    unsigned short ustri = 0xFFFF;
    BSTSmartPointer<BSNavmesh> spmesh;
    int iedge = -1;
    bool bResult = arSource.pNavmesh->GetMatchingEdge(arSource.usTriangle, arSource.iEdgeIndex, spmesh, ustri, iedge);
    if (bResult) {
        if (rKeepMeshes.empty() || rKeepMeshes.back() != spmesh)
            rKeepMeshes.push_back(spmesh);
        arDest.pNavmesh = spmesh.get();
        arDest.usTriangle = ustri;
        arDest.iEdgeIndex = iedge;
    }
    return bResult;
}
}   // namespace f4m_14249a160

// @f4 0x14249a4e0
// BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::`scalar deleting destructor'
namespace f4m_14249a4f0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142c496c8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14249a4f0 {
    const void* const* vftable;

    EventSink14249a4f0* BSTAlignedScrapArrayAllocator_AllocatorFunctor_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14249a4f0* EventSink14249a4f0::BSTAlignedScrapArrayAllocator_AllocatorFunctor_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142c496c8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14249a4f0

// @f4 0x14249a530
// BSPathing::`scalar deleting destructor'
namespace f4m_14249a540 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c49158[];
extern unsigned char DAT_14302df08[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458ceb18;
void* BSTArray_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSPathing_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14302df08;
    BSTArray_dtor(&apArg1->m18, apArg2);
    apArg1->m8 = DAT_142c49158;
    DAT_1458ceb18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14249a540

// @f4 0x14249a5b0
// `anonymous namespace'::CheckSphereVisitor::`scalar deleting destructor'
namespace f4m_14249a5c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUEdgeFoundVisitor@BSPathing@@)
class BSPathing {
public:
    struct EdgeFoundVisitor {
    public:
        virtual ~EdgeFoundVisitor() {}
    };
};

// src: RTTI (.?AUCheckSphereVisitor@?A0xd30d6719@@; in an anonymous namespace in the original)
struct CheckSphereVisitor : public BSPathing::EdgeFoundVisitor {
public:
    virtual ~CheckSphereVisitor() {}
};

// src: RTTI (slot 0 of CheckSphereVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CheckSphereVisitor* object, unsigned int flags)
{
    object->CheckSphereVisitor::~CheckSphereVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14249a5c0

// @f4 0x14249a600
// BSPathing::EdgeFoundVisitor::`scalar deleting destructor'
namespace f4m_14249a610 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302def0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSPathing_EdgeFoundVisitor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14302def0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14249a610

// @f4 0x14249a650
// `anonymous namespace'::FindClosestOpenEdgeFunctor::`scalar deleting destructor'
namespace f4m_14249a660 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302def0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* FindClosestOpenEdgeFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14302def0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14249a660

// @f4 0x14249a6a0
// FindTriangleForLocationTraversableFilter::`scalar deleting destructor'
namespace f4m_14249a6b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (FindTriangleForLocationFilter, vtable slot 0 is its scalar deleting destructor)
class FindTriangleForLocationFilter
{
public:
	virtual ~FindTriangleForLocationFilter() {}

	void* FindTriangleForLocationTraversableFilter_scalar_deleting_destructor(unsigned int flags);
};

void* FindTriangleForLocationFilter::FindTriangleForLocationTraversableFilter_scalar_deleting_destructor(unsigned int flags)
{
	this->FindTriangleForLocationFilter::~FindTriangleForLocationFilter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14249a6b0

// @f4 0x14249a6f0
// FindTriangleForLocationWaterFilter::`scalar deleting destructor'
namespace f4m_14249a700 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (FindTriangleForLocationFilter, vtable slot 0 is its scalar deleting destructor)
class FindTriangleForLocationFilter
{
public:
	virtual ~FindTriangleForLocationFilter() {}

	void* FindTriangleForLocationWaterFilter_scalar_deleting_destructor(unsigned int flags);
};

void* FindTriangleForLocationFilter::FindTriangleForLocationWaterFilter_scalar_deleting_destructor(unsigned int flags)
{
	this->FindTriangleForLocationFilter::~FindTriangleForLocationFilter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14249a700

// @f4 0x14249a740
// IPathSmootherRayCast::`scalar deleting destructor'
namespace f4m_14249a750 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPathSmootherRayCast_dtor(void*, int);

void* IPathSmootherRayCast_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IPathSmootherRayCast_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14249a750

// @f4 0x14249a7a0
// ITrianglePathSplitter::`scalar deleting destructor'
namespace f4m_14249a7b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ITrianglePathSplitter, vtable slot 0 is its scalar deleting destructor)
class ITrianglePathSplitter
{
public:
	virtual ~ITrianglePathSplitter() {}

	void* ITrianglePathSplitter_scalar_deleting_destructor(unsigned int flags);
};

void* ITrianglePathSplitter::ITrianglePathSplitter_scalar_deleting_destructor(unsigned int flags)
{
	this->ITrianglePathSplitter::~ITrianglePathSplitter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14249a7b0

// @f4 0x14249a7f0
// `anonymous namespace'::PathSmootherRayCastBuildNodesForLargeZDelta::`scalar deleting destructor'
namespace f4m_14249a800 {
// src: PC_PDB_2019 0x14249a800
// `anonymous namespace'::PathSmootherRayCastBuildNodesForLargeZDelta::`scalar deleting destructor'
// Virtual function slot 0, 141 bytes, BSPathfinding/BSPathfind.cpp.
//
// A compiler-generated scalar deleting destructor: reset the vptr to this
// class's vftable, release the BSScrapArray's heap block when it is non-empty,
// chain through the BSTArrayBase and IPathSmootherRayCast destructors, then —
// when the low flag bit is set — hand the object back to MemoryManager's
// Deallocate (reinitialising the allocation fence first if needed).

extern "C" {
    extern char DAT_1438cc980[];        // cbuffer
    extern unsigned int DAT_1438cce00;  // uiinitFence
    void MemoryManager_UpdateInitState(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void MemoryManager_Deallocate(char*, void*, bool);     // MemoryManager::Deallocate
    void BSTArrayBase_dtor(void*);                  // BSTArrayBase::~BSTArrayBase
    void BSScrapArrayAllocator_Deallocate(void*);                  // BSScrapArrayAllocator::Deallocate
    void IPathSmootherRayCast_dtor(void*);                  // IPathSmootherRayCast::~IPathSmootherRayCast
    extern char DAT_14302e0c0[];                // ??_7PathSmootherRayCastBuildNodesForLargeZDelta@?A0xd30d6719@@6B@
}

// BSScrapArrayAllocator: heap at +0, data at +8, capacity at +0x10 (+4 pad).
typedef struct {
    void* scrapHeap;       // +0x00
    void* data;            // +0x08
    unsigned int capacity; // +0x10
    char pad[4];           // +0x14
} Alloc;

// Target object: vptr at +0, an 8-byte field at +8,
// BSScrapArray allocator at +0x10, BSTArrayBase size at +0x28.
typedef struct {
    void* vptr;            // +0x00
    void* field8;          // +0x08
    Alloc alloc;           // +0x10 .. +0x28
    unsigned int size;     // +0x28
} Obj;

// src: PC_PDB_2019 0x14249a800
void* PathSmootherRayCastBuildNodesForLargeZDelta_scalar_deleting_destructor(Obj* obj, unsigned int flags)
{
    // Taking the address of the vptr slot (rather than assigning the member
    // directly) keeps the vftable LEA ahead of the allocator null test, as in
    // the original compiler-generated scalar deleting destructor.
    void** pv = &obj->vptr;
    unsigned int* pSize = &obj->size;
    *pv = DAT_14302e0c0;
    if (obj->alloc.data != 0) {
        BSScrapArrayAllocator_Deallocate(&obj->alloc);
        *pSize = 0;
    }
    BSTArrayBase_dtor(pSize);
    IPathSmootherRayCast_dtor(obj);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_14249a800

// @f4 0x14249a910
// TrianglePathSegment::`scalar deleting destructor'
namespace f4m_14249a920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void TrianglePathSegment_dtor(void*, int);

void* TrianglePathSegment_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TrianglePathSegment_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14249a920

// @f4 0x14249a970
// TrianglePathWaterAndLedgeSplitter::`scalar deleting destructor'
namespace f4m_14249a980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void TrianglePathWaterAndLedgeSplitter_dtor(void*, int);

void* TrianglePathWaterAndLedgeSplitter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TrianglePathWaterAndLedgeSplitter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14249a980

// @f4 0x14249a9d0
// BSTArray<IPathingNodeGenerator *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14249a9e0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_3(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14249a9e0

// @f4 0x14249aa30
// BSTArray<ISmoothingRayValidator *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14249aa40 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_4(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14249aa40

// @f4 0x14249aa90
// BSTArray<BSNavmeshEdgeLocation,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_14249aaa0 {
struct BSNavmeshEdgeHandle
{
    BSNavmeshEdgeHandle(BSNavmeshEdgeHandle&& other) : first(other.first), second(other.second), third(other.third) {}

    uint64_t first;             // 0x00
    uint16_t second;            // 0x08
    char pad0a[6];
    uint32_t third;             // 0x10
    char pad14[4];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x, y, z;
};

struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle
{
    BSNavmeshEdgeLocation(BSNavmeshEdgeLocation&& other) : BSNavmeshEdgeHandle((BSNavmeshEdgeHandle&&)other), Location(other.Location) {}

    NiPoint3 Location;          // 0x18
};

// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    BSNavmeshEdgeLocation* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_14249aaa0 : public BSScrapArrayAllocator
{
public:
    uint32_t BSTArray_Add_5(BSNavmeshEdgeLocation&& amValue);

    BSTArrayBase base;          // 0x18
};

uint32_t ScrapArray_14249aaa0::BSTArray_Add_5(BSNavmeshEdgeLocation&& amValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(BSNavmeshEdgeLocation));
    new (data + index) BSNavmeshEdgeLocation((BSNavmeshEdgeLocation&&)amValue);
    return index;
}
}   // namespace f4m_14249aaa0

// @f4 0x14249ab20
// BSTArray<CrossedTriangle,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_14249ab30 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_Add_6(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_14249ab30

// @f4 0x14249ab80
// BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14249ab90 {
extern uint8_t DAT_142c49db8;
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);

inline uint32_t acc_0x10_0(uint8_t *r) { return *(uint32_t *)(r + 0x10); }

uint32_t BSTArray_Add_7(uint8_t *self, uint8_t *a1)
{
    uint32_t v1;
    uint64_t *v2;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&DAT_142c49db8);
    m_s18.f1 = self;
    v1 = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x18),(uint8_t *)&m_s18.f0, acc_0x10_0((uint8_t *)(self)),0x30);
    if ((v1 != 0xffffffff) && (v2 = (uint64_t *)((uint64_t)v1 * 0x30 + *(int64_t *)(self + 8)), v2 != (uint64_t *)0x0)) {
        *v2 = *(uint64_t *)a1;
        *(uint16_t *)(v2 + 1) = *(uint16_t *)(a1 + 8);
        *(uint32_t *)(v2 + 2) = *(uint32_t *)(a1 + 0x10);
        *(uint32_t *)(v2 + 3) = *(uint32_t *)(a1 + 0x18);
        *(uint32_t *)((int64_t)v2 + 0x1c) = *(uint32_t *)(a1 + 0x1c);
        *(uint32_t *)(v2 + 4) = *(uint32_t *)(a1 + 0x20);
        *(uint32_t *)(v2 + 5) = *(uint32_t *)(a1 + 0x28);
        *(uint32_t *)((int64_t)v2 + 0x2c) = *(uint32_t *)(a1 + 0x2c);
    }
    return v1;
}
}   // namespace f4m_14249ab90

// @f4 0x14249ac10
// BSTArray<TrianglePathSegment,BSScrapArrayAllocator>::Add   bstarray.inl:616
namespace f4m_14249ac20 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
void BSTArrayBase_ctor(void* a1);

struct S14249ac20_Elem {
    char m_o0[0x20];
    uint64_t m_o20;
    char m_o28[0x20];
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    uint32_t m_o60;
    char m_o64[0x4];
    char m_o68[0x8];
    uint64_t m_o70;
    uint64_t m_o78;
    uint32_t m_o80;
    char m_o84[0x4];
    char m_o88[0x8];
};

struct S14249ac20_Arr {
    char m_o0[0x8];
    S14249ac20_Elem* m_o8;
    uint32_t m_o10;
    char m_o14[0x4];
    char m_o18[0x1];
};

struct S14249ac20_Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t BSTArray_Add_8(S14249ac20_Arr* a1) {
    S14249ac20_Functor functor;
    functor.m_o0 = &DAT_142c49db8;
    functor.m_o8 = a1;

    uint32_t idx = BSTArrayBase_AddUninitialized(a1->m_o18, &functor, a1->m_o10, 0x90);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != 0xffffffff) {
        S14249ac20_Elem* elem = a1->m_o8 + idx;
        if (elem) {
            elem->m_o20 = 0;
            elem->m_o48 = 0;
            elem->m_o50 = 0;
            elem->m_o58 = 0;
            elem->m_o60 = 0;
            BSTArrayBase_ctor(elem->m_o68);
            elem->m_o70 = 0;
            elem->m_o78 = 0;
            elem->m_o80 = 0;
            BSTArrayBase_ctor(elem->m_o88);
        }
    }
    return idx;
}
}   // namespace f4m_14249ac20

// @f4 0x14249acd0
// BSTArray<IPathingNodeGenerator *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14249ace0 {
struct IPathingNodeGenerator;  // IPathingNodeGenerator
class ScrapHeap;

// BSTArray<IPathingNodeGenerator*, BSScrapArrayAllocator>
struct IPathingNodeGeneratorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IPathingNodeGeneratorPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IPathingNodeGenerator*));
}
}   // namespace f4m_14249ace0

// @f4 0x14249ad10
// BSTArray<ISmoothingRayValidator *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14249ad20 {
struct ISmoothingRayValidator;  // ISmoothingRayValidator
class ScrapHeap;

// BSTArray<ISmoothingRayValidator*, BSScrapArrayAllocator>
struct ISmoothingRayValidatorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ISmoothingRayValidatorPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ISmoothingRayValidator*));
}
}   // namespace f4m_14249ad20

// @f4 0x14249ad50
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14249ad60 {
struct BSFastNavmeshEdgeLocation;  // BSFastNavmeshEdgeLocation
class ScrapHeap;

// BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshEdgeLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
}
}   // namespace f4m_14249ad60

// @f4 0x14249ad90
// BSTArray<BSNavmeshEdgeLocation,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14249ada0 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation
class ScrapHeap;

// BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSNavmeshEdgeLocation) */);
}
}   // namespace f4m_14249ada0

// @f4 0x14249add0
// BSTArray<CrossedTriangle,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14249ade0 {
struct CrossedTriangle;  // CrossedTriangle
class ScrapHeap;

// BSTArray<CrossedTriangle, BSScrapArrayAllocator>
struct CrossedTriangleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CrossedTriangleArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(CrossedTriangle) */);
}
}   // namespace f4m_14249ade0

// @f4 0x14249ae10
// BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14249ae20 {
struct FastNavMeshEdgeLocationProxy;  // FastNavMeshEdgeLocationProxy
class ScrapHeap;

// BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>
struct FastNavMeshEdgeLocationProxyArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FastNavMeshEdgeLocationProxyArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(FastNavMeshEdgeLocationProxy) */);
}
}   // namespace f4m_14249ae20

// @f4 0x14249ae50
// BSTArray<TrianglePathSegment,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14249ae60 {
struct TrianglePathSegment;  // TrianglePathSegment
class ScrapHeap;

// BSTArray<TrianglePathSegment, BSScrapArrayAllocator>
struct TrianglePathSegmentArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TrianglePathSegmentArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 144  /* sizeof(TrianglePathSegment) */);
}
}   // namespace f4m_14249ae60

// @f4 0x14249aea0
// BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::Allocate   bstalignedscraparrayallocator.h:91
namespace f4m_14249aeb0 {
void BSTAlignedScrapArrayAllocatorBase_Allocate(void* target, uint8_t type, uint32_t a, uint32_t b);

// Reasoned: forwards to the target at 0x08 as type 16.
struct FUN_14249aeb0_Owner
{
    void BSTAlignedScrapArrayAllocator_AllocatorFunctor_Allocate(uint32_t a, uint32_t b);

    uint64_t unk00;
    void*    target; // 0x08
};

void FUN_14249aeb0_Owner::BSTAlignedScrapArrayAllocator_AllocatorFunctor_Allocate(uint32_t a, uint32_t b)
{
    BSTAlignedScrapArrayAllocatorBase_Allocate(target, 0x10, a, b);
}
}   // namespace f4m_14249aeb0

// @f4 0x14249aec0
// `anonymous namespace'::PathSmootherRayCastBuildNodesForLargeZDelta::CheckSegmentAgainstNavMesh   bspathfind.cpp:3041
namespace f4m_14249aed0 {
struct Pair2 {
    void* a;
    void* b;
};

struct Triple {
    uint8_t* a;
    uint8_t* b;
    uint8_t* c;
};

struct Obj {
    uint8_t unk00[0x08];
    uint8_t b08;
    uint8_t b09;
    uint8_t unk0A[0x06];
    uint8_t b10;
    uint8_t unk11[0x4F];
    uint8_t b60;
};

extern bool BSNavmeshRaycast_Cast_2(Pair2* p, uint8_t* b08, Triple* t);
extern void PathSmootherAddNodeForLargeZDeltaFunctor_GenerateLocationsAndTangents(uint8_t* b10);

// src: reasoned from disassembly
bool PathSmootherRayCastBuildNodesForLargeZDelta_CheckSegmentAgainstNavMesh(Obj* obj, void* a2, void* a3, void* a4, uint32_t* a5) {
    *a5 = 0;
    Pair2 p;
    p.a = a2;
    p.b = a3;
    Triple t;
    t.a = &obj->b09;
    t.b = &obj->b10;
    t.c = &obj->b60;
    bool ok = BSNavmeshRaycast_Cast_2(&p, &obj->b08, &t);
    if (ok) {
        PathSmootherAddNodeForLargeZDeltaFunctor_GenerateLocationsAndTangents(&obj->b10);
    }
    return ok;
}
}   // namespace f4m_14249aed0

// @f4 0x14249af30
// BSNavmeshInfoPathBase<BSScrapArrayAllocator>::Clear   bsnavmeshinfopath.h:65
namespace f4m_14249af40 {
struct BSScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct RefObj {
    virtual void* Delete(uint32_t flags);
    volatile long refCount;
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();

struct PtrArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct Holder_14249af40 {
    BSScrapArrayAllocator first;    // 0x00
    uint32_t firstSize;             // 0x18
    PtrArray second;                // 0x20
    void Clear(bool freeMemory);
};

void BSNavmeshInfoPathBase_Clear(Holder_14249af40* self, bool freeMemory)
{
    if (self->first.data) {
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate(&self->first);
        self->firstSize = 0;
    }
    PtrArray* arr = &self->second;
    RefObj** e = (RefObj**)arr->data;
    if (e) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t i = n;
            do {
                RefObj* p = *e;
                if (p && _InterlockedDecrement(&p->refCount) == 0)
                    p->Delete(1);
                ++e;
            } while (--i != 0);
        }
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate(arr);
        arr->size = 0;
    }
}
}   // namespace f4m_14249af40

// @f4 0x14249afd0
// BSTArray<IPathingNodeGenerator *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14249afe0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249afe0

// @f4 0x14249b000
// BSTArray<ISmoothingRayValidator *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14249b010 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b010

// @f4 0x14249b030
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14249b040 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b040

// @f4 0x14249b060
// BSTArray<CrossedTriangle,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14249b070 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b070

// @f4 0x14249b090
// BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14249b0a0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_5(bool enable);
};

void NiCamera::BSTArray_Clear_5(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b0a0

// @f4 0x14249b0c0
// BSTArray<`anonymous namespace'::SegmentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_14249b0d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSTAlignedScrapArrayAllocatorBase_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_6(bool enable);
};

void NiCamera::BSTArray_Clear_6(bool enable)
{
    if (unk08) {
        if (enable) {
            BSTAlignedScrapArrayAllocatorBase_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b0d0

// @f4 0x14249b0f0
// BSTArray<`anonymous namespace'::TangentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_14249b100 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSTAlignedScrapArrayAllocatorBase_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_7(bool enable);
};

void NiCamera::BSTArray_Clear_7(bool enable)
{
    if (unk08) {
        if (enable) {
            BSTAlignedScrapArrayAllocatorBase_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b100

// @f4 0x14249b120
// BSTArray<TrianglePathSegment,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14249b130 {
// One 0x90-byte element of the array.  src: reasoned name
struct Element {
    char bytes[0x90];
};

// The array whose elements are destroyed here.  src: reasoned name
struct ElementArray {
    void* allocator;     // +0x00
    Element* base;       // +0x08
    uint32_t capacity;   // +0x10
    char pad14[0x04];
    uint32_t count;      // +0x18
};

void TrianglePathSegment_dtor(Element* element);
void BSScrapArrayAllocator_Deallocate(ElementArray* array);

// Destroys every element and optionally releases the storage.  src: reasoned name
void BSTArray_Clear_8(ElementArray* self, bool release)
{
    Element* element = self->base;
    if (element != NULL) {
        uint32_t count = self->count;
        for (uint32_t i = 0; i < count; ++i) {
            TrianglePathSegment_dtor(element);
            ++element;
        }

        if (release)
            BSScrapArrayAllocator_Deallocate(self);

        self->count = 0;
    }
}
}   // namespace f4m_14249b130

// @f4 0x14249b2c0
// BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::Deallocate   bstalignedscraparrayallocator.h:100
namespace f4m_14249b2d0 {
class PinnedArrayAllocator;
void BSTAlignedScrapArrayAllocatorBase_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTAlignedScrapArrayAllocator_AllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTAlignedScrapArrayAllocator_AllocatorFunctor_Deallocate()
{
    BSTAlignedScrapArrayAllocatorBase_Deallocate(allocator);
}
}   // namespace f4m_14249b2d0

// @f4 0x14249b2d0
// BSTArray<IPathingNodeGenerator *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14249b2e0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14249b2e0

// @f4 0x14249b2e0
// BSTArray<ISmoothingRayValidator *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14249b2f0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_14249b2f0

// @f4 0x14249b2f0
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14249b300 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_14249b300

// @f4 0x14249b300
// BSTArray<CrossedTriangle,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14249b310 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_14249b310

// @f4 0x14249b310
// BSTArray<FastNavMeshEdgeLocationProxy,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14249b320 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_5()
{
}
}   // namespace f4m_14249b320

// @f4 0x14249b320
// BSTArray<`anonymous namespace'::SegmentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_14249b330 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_6()
{
}
}   // namespace f4m_14249b330

// @f4 0x14249b330
// BSTArray<`anonymous namespace'::TangentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_14249b340 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_7()
{
}
}   // namespace f4m_14249b340

// @f4 0x14249b340
// BSTArray<TrianglePathSegment,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14249b350 {
void TrianglePathSegment_dtor(void* element);

struct Element144_14249b350
{
    uint8_t unk00[0x90];
};

struct ElementOwner_14249b350
{
    void* unk00;
    Element144_14249b350* elements;
};

void BSTArray_DestructItems_8(ElementOwner_14249b350* owner, uint32_t index, uint32_t count)
{
    Element144_14249b350* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        TrianglePathSegment_dtor(element);
        ++element;
    }
}
}   // namespace f4m_14249b350

// @f4 0x14249b380
// BSNavmeshMath::Find2DIntersection   bsnavmeshmath.h:351
namespace f4m_14249b390 {
// A 2D point of floats.
struct Point2 {
    Point2(const Point2& other) : x(other.x), y(other.y) {}
    float x;
    float y;
};

void BSNavmeshMath_Find2DIntersection(Point2 a, Point2 b, Point2 c, Point2 d);

// Forwards four points to BSNavmeshMath_Find2DIntersection by value.
void BSNavmeshMath_Find2DIntersection_2(const Point2& a, const Point2& b, const Point2& c, const Point2& d) {
    BSNavmeshMath_Find2DIntersection(a, b, c, d);
}
}   // namespace f4m_14249b390

// @f4 0x14249b4b0
// `anonymous namespace'::GatherOpenOrWaterEdges   bspathfind.cpp:2067
namespace f4m_14249b4c0 {
// src: PC_PDB_2019 0x14249b4c0

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

class BSIntrusiveRefCounted
{
public:
    volatile long RefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class P>
class BSTSmartPointer
{
public:
    T* ptr;

    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->RefCount) == 0)
        {
            delete p;
        }
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int i) { return ((T*)data)[i]; }
    const T& operator[](unsigned int i) const { return ((const T*)data)[i]; }
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    bool GetMatchingTri(
        unsigned short ausTri,
        int aiEdge,
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspOtherMesh,
        unsigned short& ausOtherTri) throw();

    BSTArray<unsigned char, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

__declspec(noalias) bool TraversalFlagsAreCompatible(unsigned char aucFlags1, unsigned char aucFlags2) throw();

namespace
{
    bool GatherOpenOrWaterEdges(
        BSNavmesh* apNavmesh,
        unsigned short ausTri,
        int aiEdge,
        BSNavmeshTriangle const& arTriangle,
        unsigned char aucActorTraversalFlags)
    {
        bool bResult = (arTriangle.Triangles[aiEdge] == 0xffff);
        if (!bResult)
        {
            bResult = true;
            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
            unsigned short usotherTri;
            if (apNavmesh->GetMatchingTri(ausTri, aiEdge, spotherMesh, usotherTri))
            {
                const BSNavmeshTriangle* pOtherTri = &spotherMesh.ptr->Triangles[usotherTri];
                if (pOtherTri)
                {
                    unsigned char ucOtherFlags = pOtherTri->ucTraversalFlags;
                    if (TraversalFlagsAreCompatible(aucActorTraversalFlags, ucOtherFlags) &&
                        ((arTriangle.ucTraversalFlags ^ ucOtherFlags) & 4) == 0)
                    {
                        bResult = false;
                    }
                    else
                    {
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }
}
}   // namespace f4m_14249b4c0

// @f4 0x14249b5b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned in   bstscattertable.h:301
namespace f4m_14249b5c0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14249b5c0

// @f4 0x14249b620
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPathBuilderFactoryBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned int,   bstscattertable.h:1133
namespace f4m_14249b630 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_14249b630

// @f4 0x14249b710
// BSTFactoryManager<unsigned int,IPathBuilderFactoryBase,48,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_14249b720 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_14249b720 { uint32_t key; void* value; ScatterEntry_14249b720* next; };

struct ScatterTable_14249b720 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14249b720* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_14249b720* entries;

    __forceinline ScatterEntry_14249b720* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_14249b720* result = 0;
        if (entries) {
            ScatterEntry_14249b720* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_14249b720 {
    uint8_t pad0[0x8];
    ScatterTable_14249b720 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_14249b720(Owner_14249b720* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_14249b720* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_14249b720

// @f4 0x14249b8d0
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14249b8e0 {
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
    BSTArrayBase_InitialReserve(&base, functor, count, 40);
}
}   // namespace f4m_14249b8e0

// @f4 0x14249b910
// BSTArray<CrossedTriangle,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14249b920 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14249b920 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_2(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14249b920::BSTArray_InitialReserve_2(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14249b920

// @f4 0x14249b950
// BSTArray<`anonymous namespace'::SegmentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14249b960 {
extern const void* const DAT_14302e0d8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedScrapArrayFor40ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_14302e0d8, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, count, 0x40);
}
}   // namespace f4m_14249b960

// @f4 0x14249b990
// BSTArray<`anonymous namespace'::TangentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14249b9a0 {
extern const void* const DAT_14302e0d8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedScrapArrayFor20ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_14302e0d8, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, count, 0x20);
}
}   // namespace f4m_14249b9a0

// @f4 0x14249b9d0
// BSTArray<TrianglePathSegment,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14249b9e0 {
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

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 144);
}
}   // namespace f4m_14249b9e0

// @f4 0x14249ba10
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14249ba20 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14249ba20 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_4(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14249ba20::BSTArray_InitialReserve_4(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14249ba20

// @f4 0x14249ba50
// BSTArray<BSPathingNode,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14249ba60 {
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

    void BSTArray_InitialReserve_5(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_5(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 72);
}
}   // namespace f4m_14249ba60

// @f4 0x14249ba90
// BSTArray<CrossedTriangle,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_14249baa0 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries_14249baa0(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_14249baa0

// @f4 0x14249baf0
// BSTArray<TrianglePathSegment,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_14249bb00 {
extern "C" void* DAT_142c49db8;
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void BSTArray_ConstructDefaultItems(void* self, uint32_t index, uint32_t count);

struct BSTArray_14249bb00 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    void* allocator;
};

extern "C" bool BSTArray_InitialSetup(BSTArray_14249bb00* self, uint32_t count, uint32_t required)
{
    uint32_t cap = (count > required) ? count : required;
    self->pad18 = 0;
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c49db8;
    functor.allocator = self;
    bool ok = reinterpret_cast<bool(*)(void*, void*, uint32_t, uint32_t)>(BSTArrayBase_InitialReserve)(&self->pad18, &functor, cap, 0x90);
    if (ok && required != 0) {
        BSTArray_ConstructDefaultItems(self, 0, required);
        self->pad18 = required;
    }
    return ok;
}
}   // namespace f4m_14249bb00

// @f4 0x14249bb80
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_14249bb90 {
class ScrapArray_14249bb90 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Makes room for one 0x28-byte element at the index without constructing it.
bool BSTArray_InsertUninitialized(ScrapArray_14249bb90* array, uint32_t index)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return BSTArrayBase_InsertUninitialized(&array->base, functor, data, capacity, index, 0x28);
}
}   // namespace f4m_14249bb90

// @f4 0x14249bbe0
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14249bbf0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize18_14249bbf0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x18);
}
}   // namespace f4m_14249bbf0

// @f4 0x14249bc10
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14249bc20 {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* dest, uint32_t count, uint32_t typeSize, uint32_t moveCount, uint32_t unused);
}

void BSTArray_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rdx_dest = *(void**)((uint8_t*)param_rcx + 0x8);
    BSTArrayBase* param_rcx_adj = (BSTArrayBase*)((uint8_t*)param_rcx + 0x18);

    BSTArrayBase_MoveItems(param_rcx_adj, param_rdx_dest, param_rdx, param_r8, param_r9, 0x20);
}
}   // namespace f4m_14249bc20

// @f4 0x14249bd00
// BSTAlignedScrapArrayAllocator<16>::Allocator::Reallocate   bstalignedscraparrayallocator.h:134
namespace f4m_14249bd10 {
bool BSTAlignedScrapArrayAllocatorBase_Reallocate(void* a1, unsigned char a2, uint32_t a3, uint32_t a4,
                   uint32_t a5, uint32_t a6, uint32_t a7);

bool BSTAlignedScrapArrayAllocator_Allocator_Reallocate(void* a1, uint32_t a2, uint32_t a3, uint32_t a4,
                   uint32_t a5, uint32_t a6)
{
    return BSTAlignedScrapArrayAllocatorBase_Reallocate(a1, 0x10, a2, a3, a4, a5, a6);
}
}   // namespace f4m_14249bd10

// @f4 0x14249bd30
// BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::Reallocate   bstalignedscraparrayallocator.h:97
namespace f4m_14249bd40 {
struct Object {
    uint8_t unknown000[8];
    void* target;
};

void BSTAlignedScrapArrayAllocatorBase_Reallocate(void* object, uint8_t flag, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);

void BSTAlignedScrapArrayAllocator_AllocatorFunctor_Reallocate(Object* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth)
{
    BSTAlignedScrapArrayAllocatorBase_Reallocate(object->target, 0x10, first, second, third, fourth, fifth);
}
}   // namespace f4m_14249bd40

// @f4 0x14249bd60
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_14249bd70 {
void BSTArray_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x18);
        base->size -= count;
    }
}
}   // namespace f4m_14249bd70

// @f4 0x14249bdd0
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_14249bde0 {
void BSTArray_Remove_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x20);
        base->size -= count;
    }
}
}   // namespace f4m_14249bde0

// @f4 0x14249be40
// BSTArray<BSFastNavmeshEdgeLocation,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14249be50 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_14249be50

// @f4 0x14249be80
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14249be90 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14249be90

// @f4 0x14249bf00
// BSTArray<`anonymous namespace'::SegmentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::SetSize   bstarray.inl:380
namespace f4m_14249bf10 {
class BSTAlignedScrapArrayAllocatorBase {
public:
    bool Allocate(uint8_t alignment, uint32_t count, uint32_t itemSize);
    bool Reallocate(uint8_t alignment, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    void* heap;
    void* data;
    uint32_t capacity;
};

struct AlignedScrapArray16 : public BSTAlignedScrapArrayAllocatorBase, public BSTArrayBase {
    void Clear() {
        if (this->data != 0) {
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 0x14249bf10
extern "C" bool BSTArray_SetSize_3(AlignedScrapArray16* self, unsigned int aiNewSize) {
    bool result = true;
    if (aiNewSize == 0) {
        self->Clear();
    } else if (aiNewSize == self->size) {
        result = true;
    } else {
        if (aiNewSize > self->capacity) {
            if (self->capacity == 0) {
                result = self->Allocate(16, aiNewSize, 0x40);
            } else {
                result = self->Reallocate(16, aiNewSize, self->size, 0, 0, 0x40);
            }
        }
    }
    if (result) {
        self->size = aiNewSize;
    }
    return result;
}
}   // namespace f4m_14249bf10

// @f4 0x14249bfa0
// BSTArray<`anonymous namespace'::TangentData,BSTAlignedScrapArrayAllocator<16>::Allocator>::SetSize   bstarray.inl:380
namespace f4m_14249bfb0 {
class ScrapHeap;

class BSTAlignedScrapArrayAllocatorBase
{
public:
    bool Allocate(unsigned char alignment, unsigned int count, unsigned int elementSize);
    bool Reallocate(unsigned char alignment, unsigned int count, unsigned int frontCount,
                    unsigned int shiftCount, unsigned int backCount, unsigned int elementSize);

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

class TangentDataArray : public BSTAlignedScrapArrayAllocatorBase, public BSTArrayBase
{
public:
    bool BSTArray_SetSize_4(unsigned int aiNewSize);

private:
    void Clear()
    {
        size = 0;
    }
};

// src: PC_PDB_2019 0x14249bfb0
bool TangentDataArray::BSTArray_SetSize_4(unsigned int aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            Clear();
    }
    else
    {
        const unsigned int oldSize = size;
        if (aiNewSize == oldSize)
        {
            success = true;
            goto commitSize;
        }

        const unsigned int oldCapacity = capacity;
        if (aiNewSize > oldCapacity)
        {
            if (oldCapacity == 0)
                success = Allocate(16, aiNewSize, oldCapacity + 32);
            else
                success = Reallocate(16, aiNewSize, oldSize, 0, 0, 32);
        }
    }
    if (success)
    {
    commitSize:
        size = aiNewSize;
    }
    return success;
}
}   // namespace f4m_14249bfb0

// @f4 0x14249c040
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14249c050 {
extern "C" {
bool __fastcall BSScrapArrayAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_9(void*, uint32_t, uint32_t);
}

struct RefObj {
    virtual ~RefObj() = 0;
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                delete p;
            }
        }
    }
};

struct SmartPtrScrapAlloc {
    void* scrapHeap;
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrScrapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x14249c050
    bool BSTArray_SetSize_2(uint32_t newSize);
};

bool SmartPtrArray::BSTArray_SetSize_2(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(SmartPtr));
        } else {
            ok = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_9(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_14249c050

// @f4 0x142b388a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b388b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b388b0

// @f4 0x142b388c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b388d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b388d0

// @f4 0x142b389c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b389d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b389d0

// @f4 0x142b38a50
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b38a60 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b38a60

// @f4 0x142b38a70
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b38a80 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b38a80

// @f4 0x142c01ec0
// `dynamic atexit destructor for 'fFindClosestEdgesRadius''
namespace f4m_142c01ed0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fFindClosestEdgesRadius_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fFindClosestEdgesRadius:BSPathing" (the key of the setting at fFindClosestEdgesRadius_f)
void DestroyINISetting_fFindClosestEdgesRadius_BSPathing()
{
	fFindClosestEdgesRadius_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fFindClosestEdgesRadius_f));
	Setting_dtor(&fFindClosestEdgesRadius_f);
}
}   // namespace f4m_142c01ed0

// @f4 0x142c01f00
// `anonymous namespace'::`dynamic atexit destructor for 'fLedgeJumpHeightBufferSC''
namespace f4m_142c01f10 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a3358;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fLedgeJumpHeightBuffer:Pathfinding" (the key of the setting at DAT_1438a3358)
void DestroyINISetting_fLedgeJumpHeightBuffer_Pathfinding()
{
	DAT_1438a3358 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a3358));
	Setting_dtor(&DAT_1438a3358);
}
}   // namespace f4m_142c01f10

// @f4 0x142c01f40
// `dynamic atexit destructor for 'fPseudoSweptSegmentMinObstacleWidth''
namespace f4m_142c01f50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fPseudoSweptSegmentMinObstacleWidth_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPseudoSweptSegmentMinObstacleWidth:BSPathing" (the key of the setting at fPseudoSweptSegmentMinObstacleWidth_f)
void DestroyINISetting_fPseudoSweptSegmentMinObstacleWidth_BSPathing()
{
	fPseudoSweptSegmentMinObstacleWidth_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fPseudoSweptSegmentMinObstacleWidth_f));
	Setting_dtor(&fPseudoSweptSegmentMinObstacleWidth_f);
}
}   // namespace f4m_142c01f50

// @f4 0x142c01f80
// `anonymous namespace'::`dynamic atexit destructor for 'fStaticPathTangentSmoothingFactorC''
namespace f4m_142c01f90 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a3340;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fStaticPathTangentSmoothingFactor:Pathfinding" (the key of the setting at DAT_1438a3340)
void DestroyINISetting_fStaticPathTangentSmoothingFactor_Pathfinding()
{
	DAT_1438a3340 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a3340));
	Setting_dtor(&DAT_1438a3340);
}
}   // namespace f4m_142c01f90
