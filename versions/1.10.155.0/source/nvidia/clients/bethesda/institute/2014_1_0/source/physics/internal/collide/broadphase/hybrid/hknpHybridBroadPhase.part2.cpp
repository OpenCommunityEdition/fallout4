#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14179a1a0
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::`scalar deleting destructor'
namespace f4m_14179a1b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpHybridAabbTree_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14179a1b0(void* self, uint32_t flags) {
    hknpHybridAabbTree_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace f4m_14179a1b0

// @f4 0x14179a1f0
// hknpBroadPhase::`scalar deleting destructor'
namespace f4m_14179a200 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dc5e58[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBroadPhase_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc5e58);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_14179a200

// @f4 0x14179a230
// hknpHybridBroadPhase::`scalar deleting destructor'
namespace f4m_14179a240 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpHybridBroadPhase_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14179a240(void* self, uint32_t flags) {
    hknpHybridBroadPhase_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0xa0);
    }
    return self;
}
}   // namespace f4m_14179a240

// @f4 0x14179a280
// hknpHybridBroadPhaseTaskContext::`scalar deleting destructor'
namespace f4m_14179a290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpHybridBroadPhaseTaskContext_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14179a290(void* self, uint32_t flags) {
    hknpHybridBroadPhaseTaskContext_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x100);
    }
    return self;
}
}   // namespace f4m_14179a290

// @f4 0x14179a590
// hkArrayBase<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData>::_expandOne   hkarray.inl:361
namespace f4m_14179a5a0 {
struct RecordArray_14179c500;

struct Object_14179a5a0
{
    uint8_t unk00[512];                 
};

struct EntryArray_14179a5a0
{
    Object_14179a5a0* data;              
    int32_t size;                       
    uint32_t flags;                     
};
void hkArrayUtil_reserveMore(void*,RecordArray_14179c500*,uint32_t);

Object_14179a5a0* hkArrayBase_expandOne(EntryArray_14179a5a0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (RecordArray_14179c500*)array, 0x200);

    return array->data + array->size++;
}
}   // namespace f4m_14179a5a0

// @f4 0x14179a630
// hkArrayBase<OptimizeStruct>::_pushBack   hkarray.inl:274
namespace f4m_14179a640 {
struct RecordArray_14179c500;

struct Object_14179a640
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_14179a640
{
    Object_14179a640* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,RecordArray_14179c500*,uint32_t);

void hkArrayBase_pushBack(EntryArray_14179a640* array, void* allocator, const Object_14179a640* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, (RecordArray_14179c500*)array, 0x20);

    Object_14179a640* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_14179a640

// @f4 0x14179a9e0
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::allocateLeafDataIdx   hknphybridaabbtree.inl:49
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14179a9f0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?allocateLeafDataIdx@?$hknpHybridAabbTree@IIUhkAabb16@@@@QEAAIXZ
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridBroadPhase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		unsigned char pad_0008[0x8];
		hkAabb16 m_aabbs[31];
	};
	unsigned int allocateLeafDataIdx();
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
unsigned int hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::allocateLeafDataIdx()
{
    ++m_numLeaves;
    unsigned int freeIdx;
    if (m_freeLeafDataIdx.getSize() != 0) {
        freeIdx = m_freeLeafDataIdx.back();
        m_freeLeafDataIdx.popBack();
        LeafData& leaf = m_leafDatas[(int)freeIdx];
        leaf.m_numAabbs = 0;
        leaf.m_age = 0;
        return freeIdx;
    }
    freeIdx = m_leafDatas.getSize();
    m_leafDatas.expandOne();
    LeafData& leaf = m_leafDatas[(int)freeIdx];
    leaf.m_numAabbs = 0;
    leaf.m_age = 0;
    return freeIdx;
}
}   // namespace f4m_14179a9f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14179af70
// buildLeafIncremental   hknphybridbroadphaseutils.cxx:476
namespace f4m_14179af80 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};

void hkAlgorithm_insertionSort(void*, int);
void hkAabb16_setExtents(void*, void*, int);

void buildLeafIncremental_f(void* apArg1, Object* apArg2)
{
    hkAabb16_setExtents(apArg1, &apArg2->m10, apArg2->m0);
    hkAlgorithm_insertionSort(&apArg2->m10, apArg2->m0);
}
}   // namespace f4m_14179af80

// @f4 0x14179afc0
// hknpShapeQueryInterface::castRay   hknpshapequeryinterface.inl:55
namespace f4m_14179afd0 {
// src: PC_PDB_2019 0x14179afd0

extern "C" unsigned long hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];

struct hkMonitorStreamCommand
{
	const char* m_commandAndMonitor;
	unsigned int m_time0;
	unsigned int m_pad;
};

struct hkMonitorStream
{
	char m_pad0[8];
	hkMonitorStreamCommand* m_cur;
	char m_pad1[8];
	hkMonitorStreamCommand* m_end;
};

static __forceinline void timer_begin(hkMonitorStream* tls, const char* name)
{
	if (tls->m_cur < tls->m_end)
	{
		hkMonitorStreamCommand* cur = tls->m_cur;
		cur->m_commandAndMonitor = name;
		unsigned long long stamp = __rdtsc();
		cur->m_time0 = (unsigned int)stamp;
		tls->m_cur = cur + 1;
	}
}


struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline hkSimdFloat32 getFraction() const
	{
		return m_direction.getComponent<3>();
	}
};

struct hknpCollisionQuery
{
	char m_pad[32];
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
	hkFlags<int, unsigned int> m_flags;
};

class hknpCollisionQueryCollector
{
public:
	char m_pad[0x10];
	hkSimdFloat32 m_earlyOutThreshold;
};

class hknpShape : public hkReferencedObject
{
public:
	virtual int vf4() const { return 0; }
	virtual int vf5() const { return 0; }
	virtual void vf6() const {}
	virtual void* vf7() { return 0; }
	virtual int vf8() const { return 0; }
	virtual const void* vf9(void*, int) const { return 0; }
	virtual void vf10() const {}
	virtual void vf11() const {}
	virtual int vf12() const { return 0; }
	virtual void vf13() const {}
	virtual int vf14() const { return 0; }
	virtual int vf15() const { return 0; }
	virtual float vf16() const { return 0; }
	virtual void vf17() const {}
	virtual int vf18() const { return 0; }
	virtual void* vf19() const { return 0; }
	virtual int vf20() const { return 0; }
	virtual int vf21() const { return 0; }
	virtual void castRayImpl(
		hknpCollisionQueryContext* queryContext,
		hknpRayCastQuery const& query,
		hknpQueryFilterData const& targetShapeFilterData,
		hknpShapeQueryInfo const& targetShapeInfo,
		hknpCollisionQueryCollector* __restrict collector) const = 0;
};

static __forceinline void hknpShapeQueryInterface_setEOT(hkSimdFloat32 const& frac, hkSimdFloat32* eot)
{
	eot->setMin(*eot, frac);
}

class hknpShapeQueryInterface
{
public:
	static void castRay(
		hknpCollisionQueryContext* queryContext,
		hknpRayCastQuery const& query,
		hknpShape const& targetShape,
		hknpQueryFilterData const& targetShapeFilterData,
		hknpShapeQueryInfo const& targetShapeInfo,
		hknpCollisionQueryCollector* collector);
};

void hknpShapeQueryInterface::castRay(
	hknpCollisionQueryContext* queryContext,
	hknpRayCastQuery const& query,
	hknpShape const& targetShape,
	hknpQueryFilterData const& targetShapeFilterData,
	hknpShapeQueryInfo const& targetShapeInfo,
	hknpCollisionQueryCollector* collector)
{
	hknpCollisionQueryCollector* __restrict c = collector;
	hkMonitorStream* _timerStreamPtr56 = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
	timer_begin(_timerStreamPtr56, "TtCastRay");
	hknpShapeQueryInterface_setEOT(query.m_ray.getFraction(), &c->m_earlyOutThreshold);
	targetShape.castRayImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, c);
	timer_begin(_timerStreamPtr56, DAT_142c630d0);
}
}   // namespace f4m_14179afd0
