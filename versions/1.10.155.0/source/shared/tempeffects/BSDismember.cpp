#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "NiExtraData.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include <cstring>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x1402acbf0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402acc00 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402acc00

// @f4 0x1402acc40
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402acc50 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry* registry, Asset* asset);

bool lambda_4b841932_op_call(const void* visitor, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_1402acc50

// @f4 0x1402acc90
// BSDismember::VertexData::~VertexData   bsdismember.cpp:183
namespace f4m_1402acca0 {
// Does nothing (an empty override or callback).
void BSDismember_VertexData_dtor()
{
}
}   // namespace f4m_1402acca0

// @f4 0x1402ad380
// BSDismember::DismemberCSData::ClearBuffers   bsdismember.cpp:646
namespace f4m_1402ad390 {
// Releases the object's render resources through the renderer: one of kind A (+100), one of kind B (+F0) and six
// of kind C.

struct RenderResources
{
	void BSGraphics_Renderer_DecRef(void* a_resource);  // release kind A
	void BSGraphics_Renderer_ClearBufferUAVSRV(void* a_resource);  // release kind B
	void BSGraphics_Renderer_ClearBufferUAVSRV_2(void* a_resource);  // release kind C
};

extern RenderResources BSGraphics_gRenderer;

struct ResourceOwner
{
	void BSDismember_DismemberCSData_ClearBuffers();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	void* resourceB;    // 0F0
	uint64_t unk0F8;    // 0F8
	void* resourceA;    // 100
	void* resourceC0;   // 108
	uint64_t unk110;    // 110
	void* resourceC1;   // 118
	uint64_t unk120;    // 120
	void* resourceC2;   // 128
	void* resourceC3;   // 130
	void* resourceC4;   // 138
	void* resourceC5;   // 140
};

void ResourceOwner::BSDismember_DismemberCSData_ClearBuffers()
{
	BSGraphics_gRenderer.BSGraphics_Renderer_DecRef(resourceA);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV(resourceB);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_2(resourceC0);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_2(resourceC1);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_2(resourceC2);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_2(resourceC3);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_2(resourceC4);
	BSGraphics_gRenderer.BSGraphics_Renderer_ClearBufferUAVSRV_2(resourceC5);
}
}   // namespace f4m_1402ad390

// @f4 0x1402ad430
// BSDismember::DismemberCSData::DeleteBuffers   bsdismember.cpp:658
namespace f4m_1402ad440 {
struct RenderResource;
struct ResourceManager;

extern ResourceManager BSGraphics_gRenderer;

void BSGraphics_Renderer_DecRef_2(ResourceManager* manager, RenderResource* resource);
void BSGraphics_Renderer_DecRef_3(ResourceManager* manager, RenderResource* resource);

// Owner of a set of render resources registered with the global resource manager.
struct ResourceSet
{
    uint8_t pad000[0xf0];
    RenderResource* primary;    // 0xf0
    uint8_t pad0f8[0x10];
    RenderResource* texture0;   // 0x108
    uint8_t pad110[8];
    RenderResource* texture1;   // 0x118
    uint8_t pad120[8];
    RenderResource* texture2;   // 0x128
    RenderResource* texture3;   // 0x130
    RenderResource* texture4;   // 0x138
    RenderResource* texture5;   // 0x140

    void BSDismember_DismemberCSData_DeleteBuffers();
};

// Hands every resource back to the resource manager.
void ResourceSet::BSDismember_DismemberCSData_DeleteBuffers()
{
    BSGraphics_Renderer_DecRef_2(&BSGraphics_gRenderer, primary);
    BSGraphics_Renderer_DecRef_3(&BSGraphics_gRenderer, texture0);
    BSGraphics_Renderer_DecRef_3(&BSGraphics_gRenderer, texture1);
    BSGraphics_Renderer_DecRef_3(&BSGraphics_gRenderer, texture2);
    BSGraphics_Renderer_DecRef_3(&BSGraphics_gRenderer, texture3);
    BSGraphics_Renderer_DecRef_3(&BSGraphics_gRenderer, texture4);
    BSGraphics_Renderer_DecRef_3(&BSGraphics_gRenderer, texture5);
}
}   // namespace f4m_1402ad440

// @f4 0x1402ad4d0
// BSDismembermentLimbExtraData::BSDismembermentLimbExtraData   bsdismember.cpp:696
namespace f4m_1402ad4e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
};

extern char BSDismembermentLimbExtraData_sTag[];
extern void* DAT_142c6b168[];
void NiExtraData_ctor();
void NiExtraData_SetName(Object*, void*);

Object* BSDismembermentLimbExtraData_ctor(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	NiExtraData_ctor();
	apThis->pVtable = DAT_142c6b168;
	apThis->u18 = (unsigned int)auiArg1;
	apThis->u1c = (unsigned int)auiArg2;
	NiExtraData_SetName(apThis, BSDismembermentLimbExtraData_sTag);
	return apThis;
}
}   // namespace f4m_1402ad4e0

// @f4 0x1402ad550
// BSDismembermentExtraData::ClearAndDetachAllObjectsForBodyPart   bsdismember.cpp:678
namespace f4m_1402ad560 {
// addr: 0x1402ad560
// src: public symbol name, PC_PDB_2019 0x1402ad560

class NiAVObject_1402ad560;

class NiRefObject_1402ad560
{
public:
    virtual ~NiRefObject_1402ad560();
    virtual void Delete();

    long DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Delete();
        return count;
    }

    long refCount;
};

class NiAVObject_1402ad560 : public NiRefObject_1402ad560
{
};

template <class T>
class NiPointer_1402ad560
{
public:
    NiPointer_1402ad560() : m_pObject(0) {}
    ~NiPointer_1402ad560()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSTArrayIteratorBase_1402ad560
{
public:
    ~BSTArrayIteratorBase_1402ad560() {}
};

template <class T>
class BSTArrayIterator_1402ad560 : public BSTArrayIteratorBase_1402ad560
{
public:
    explicit BSTArrayIterator_1402ad560(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator_1402ad560(const BSTArrayIterator_1402ad560& arOther) : pEntry(arOther.pEntry) {}

    bool operator!=(const BSTArrayIterator_1402ad560& arOther) const { return pEntry != arOther.pEntry; }
    BSTArrayIterator_1402ad560& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray_1402ad560 : public Allocator, public BSTArrayBase
{
public:
    __forceinline T* beginptr()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(data);
    }

    __forceinline T* endptr()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(data) + size;
    }

    void Release()
    {
        if (!data)
            return;

        if (size)
        {
            T* pItem = static_cast<T*>(data);
            uint64_t uiCount = size;
            do
            {
                pItem->~T();
                ++pItem;
            } while (--uiCount);
        }

        Deallocate();
        size = 0;
    }
};

class NiExtraData_1402ad560
{
public:
    virtual ~NiExtraData_1402ad560();

    uint64_t unk08;
    uint64_t unk10;
};

enum LIMB_ENUM_1402ad560
{
    kLimb_None_1402ad560 = -1
};

class BSDismembermentExtraData_1402ad560 : public NiExtraData_1402ad560
{
public:
    void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(LIMB_ENUM_1402ad560 aeBodyPart);

    BSTArray_1402ad560<NiPointer_1402ad560<NiAVObject_1402ad560>, BSTArrayHeapAllocator> LimbObjectsA[16];
};

extern void* TaskQueueInterface_pInstance;
extern void TaskQueueInterface_QueueNodeDetach(void* pQueue, NiAVObject_1402ad560* pObject);

void BSDismembermentExtraData_1402ad560::BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(LIMB_ENUM_1402ad560 aeBodyPart)
{
    BSTArray_1402ad560<NiPointer_1402ad560<NiAVObject_1402ad560>, BSTArrayHeapAllocator>& rArray = LimbObjectsA[aeBodyPart];

    BSTArrayIterator_1402ad560<NiPointer_1402ad560<NiAVObject_1402ad560> > it(rArray.beginptr());
    BSTArrayIterator_1402ad560<NiPointer_1402ad560<NiAVObject_1402ad560> > itEnd(rArray.endptr());
    for (; it != itEnd; ++it)
    {
        if (*it)
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, *it);
    }

    rArray.Release();
}
}   // namespace f4m_1402ad560

// @f4 0x1402ad620
// DISMEMBERMENT_CREATION_DATA::DISMEMBERMENT_CREATION_DATA   bsdismember.cpp:126
namespace f4m_1402ad630 {
struct BGSObjectInstance;

void BGSObjectInstance_ctor(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);

struct NiMatrix3
{
	__m128 m_pEntry[3];
};

struct NiTransform // src: PDB 1.10.155
{
	NiMatrix3 m_Rotate;
	__m128 m_TranslateAndScale;
};

struct NiObject
{
	void* m_pVTable;
	volatile long m_uiRefCount;
};

struct NiNode : NiObject {};
struct BSShaderTextureSet : NiObject {};

struct BSPointerHandle
{
	unsigned int iBits;
};

struct BGSObjectInstance // src: PDB 1.10.155
{
	void* pObject;
	void* spInstanceData;
};

struct ActorValueInfo;

enum LimbEnum { eLimbNone = 0 };
enum CauseOfDeath { eCauseNone = 0 };

// DISMEMBERMENT_CREATION_DATA // src: PDB 1.10.155
struct DISMEMBERMENT_CREATION_DATA
{
	NiTransform ReferencePose;                              // 00
	BSPointerHandle hActor;                                 // 40
	NiNode* spModelRoot;                                    // 48
	NiNode* spDismemberBone;                                // 50
	BSShaderTextureSet* spDismemberTexSet;                  // 58
	BSShaderTextureSet* spMeatCollarTexSet;                 // 60
	BGSObjectInstance DismemberObject;                      // 68
	const ActorValueInfo* pDismemberLocation;               // 78
	float fCutOffset;                                       // 80
	float fCutRadius;                                       // 84
	float fTessellationFactor;                              // 88
	LimbEnum eLimb;                                         // 8c
	CauseOfDeath eDismemberCause;                           // 90
	unsigned int uiSeg;                                     // 94
	bool bAlreadyDismembered;                               // 98
	bool bBodyBloodSpray;                                   // 99
	bool bSpawnEffects;                                     // 9a
	bool bExplode;                                          // 9b
	bool bBloodyMess;                                       // 9c
	bool bModelSwapDismemberment;                           // 9d
	bool bNoBodyStump;                                      // 9e
	bool bFindFirstValidChildBone;                          // 9f

	// src: PC_PDB_2019 0x1402ad630
	DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& aRhs);
};

DISMEMBERMENT_CREATION_DATA::DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& aRhs)
{
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[0], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[0]));
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[1], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[1]));
	_mm_store_ps((float*)&ReferencePose.m_Rotate.m_pEntry[2], _mm_load_ps((const float*)&aRhs.ReferencePose.m_Rotate.m_pEntry[2]));
	((float*)&ReferencePose.m_TranslateAndScale)[3] = 1.0f;
	_mm_store_ps((float*)&ReferencePose.m_TranslateAndScale, _mm_load_ps((const float*)&aRhs.ReferencePose.m_TranslateAndScale));

	hActor = aRhs.hActor;

	spModelRoot = aRhs.spModelRoot;
	NiNode* pModelRoot = aRhs.spModelRoot;
	if (pModelRoot != nullptr)
		_InterlockedIncrement(&pModelRoot->m_uiRefCount);
	spModelRoot = pModelRoot;

	spDismemberBone = aRhs.spDismemberBone;
	NiNode* pDismemberBone = aRhs.spDismemberBone;
	if (pDismemberBone != nullptr)
		_InterlockedIncrement(&pDismemberBone->m_uiRefCount);
	spDismemberBone = pDismemberBone;

	spDismemberTexSet = aRhs.spDismemberTexSet;
	BSShaderTextureSet* pDismemberTexSet = aRhs.spDismemberTexSet;
	if (pDismemberTexSet != nullptr)
		_InterlockedIncrement(&pDismemberTexSet->m_uiRefCount);
	spDismemberTexSet = pDismemberTexSet;

	spMeatCollarTexSet = aRhs.spMeatCollarTexSet;
	BSShaderTextureSet* pMeatCollarTexSet = aRhs.spMeatCollarTexSet;
	if (pMeatCollarTexSet != nullptr)
		_InterlockedIncrement(&pMeatCollarTexSet->m_uiRefCount);
	spMeatCollarTexSet = pMeatCollarTexSet;

	BGSObjectInstance_ctor(&DismemberObject, &aRhs.DismemberObject);

	pDismemberLocation = aRhs.pDismemberLocation;
	fCutOffset = aRhs.fCutOffset;
	fCutRadius = aRhs.fCutRadius;
	fTessellationFactor = aRhs.fTessellationFactor;
	eLimb = aRhs.eLimb;
	eDismemberCause = aRhs.eDismemberCause;
	uiSeg = aRhs.uiSeg;
	bAlreadyDismembered = aRhs.bAlreadyDismembered;
	bBodyBloodSpray = aRhs.bBodyBloodSpray;
	bSpawnEffects = aRhs.bSpawnEffects;
	bExplode = aRhs.bExplode;
	bBloodyMess = aRhs.bBloodyMess;
	bModelSwapDismemberment = aRhs.bModelSwapDismemberment;
	bNoBodyStump = aRhs.bNoBodyStump;
	bFindFirstValidChildBone = aRhs.bFindFirstValidChildBone;
}
}   // namespace f4m_1402ad630

// @f4 0x1402ad7a0
// DISMEMBERMENT_CREATION_DATA::~DISMEMBERMENT_CREATION_DATA   bsdismember.cpp:154
namespace f4m_1402ad7b0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Ref_1402ad7b0
{
    virtual ~Ref_1402ad7b0();
    virtual void DeleteThis();
    volatile long refs;
};

struct Holder_1402ad7b0
{
    char pad[0x48];
    Ref_1402ad7b0* p48;
    Ref_1402ad7b0* p50;
    Ref_1402ad7b0* p58;
    Ref_1402ad7b0* p60;
    char pad68[8];
    Ref_1402ad7b0* p70;
};

void DISMEMBERMENT_CREATION_DATA_dtor(Holder_1402ad7b0* h)
{
    Ref_1402ad7b0* a = h->p70;
    if (a && AtomicDecrement(&a->refs) == 0)
        delete a;
    Ref_1402ad7b0* b = h->p60;
    if (b && AtomicDecrement(&b->refs) == 0)
        b->DeleteThis();
    Ref_1402ad7b0* c = h->p58;
    if (c && AtomicDecrement(&c->refs) == 0)
        c->DeleteThis();
    Ref_1402ad7b0* d = h->p50;
    if (d && AtomicDecrement(&d->refs) == 0)
        d->DeleteThis();
    Ref_1402ad7b0* e = h->p48;
    if (e && AtomicDecrement(&e->refs) == 0)
        e->DeleteThis();
}
}   // namespace f4m_1402ad7b0

// @f4 0x1402ad830
// DISMEMBERMENT_CREATION_DATA::operator=   bsdismember.cpp:128
namespace f4m_1402ad840 {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    unsigned DecRef() {
        unsigned remaining = _InterlockedDecrement(&refCount);
        if (!remaining) DeleteThis();
        return remaining;
    }
};
template<class T> struct NiPointer {
    T* ptr;
    void operator=(const NiPointer& rhs) {
        T* old = ptr;
        T* next = rhs.ptr;
        if (old != next) {
            if (next) _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old) old->DecRef();
        }
    }
};
struct NiPoint4 {
    float x, y, z, w;
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    void operator=(const NiPoint4& p) { Set(p.x, p.y, p.z, p.w); }
};
struct LimbAttachment {
    void* owner;
    void* attachment;
};
extern LimbAttachment& BGSObjectInstance_op_assign(LimbAttachment*, const LimbAttachment*);
struct LimbRecord {
    NiPoint4 rotation[3];
    float translation[3], scale;
    unsigned handle;
    NiPointer<NiRefObject> objects[4];
    LimbAttachment attachment;
    void* data;
    unsigned parameters[6];
    unsigned char options[8];
};

// src: reasoned from the transform and reference assignments in the limb processing unit
LimbRecord& DISMEMBERMENT_CREATION_DATA_op_assign(LimbRecord& self, const LimbRecord& src) {
    for (unsigned i = 0; i < 3; ++i)
        self.rotation[i] = src.rotation[i];
    for (unsigned i = 0; i < 3; ++i)
        self.translation[i] = src.translation[i];
    self.scale = src.scale;
    self.handle = src.handle;
    NiRefObject* nx0 = src.objects[0].ptr;
    NiRefObject* od0 = self.objects[0].ptr;
    if (od0 != nx0) {
        if (nx0)
            _InterlockedIncrement(&nx0->refCount);
        self.objects[0].ptr = nx0;
        if (od0)
            od0->DecRef();
    }
    self.objects[1] = src.objects[1];
    self.objects[2] = src.objects[2];
    self.objects[3] = src.objects[3];
    BGSObjectInstance_op_assign(&self.attachment, &src.attachment);
    self.data = src.data;
    for (unsigned i = 0; i < 6; ++i)
        self.parameters[i] = src.parameters[i];
    for (unsigned i = 0; i < 8; ++i)
        self.options[i] = src.options[i];
    return self;
}
}   // namespace f4m_1402ad840

// @f4 0x1402ada60
// BGSDismembermentManager::BGSDismembermentManager   bsdismember.cpp:951
namespace f4m_1402ada70 {
// Lock-free state ring holding per-dismemberment work states; this unit only needs its
// footprint and constructor. // src: PDB 1.10.155 BGSDismembermentManager::DismemberStateRing
struct DismemberStateRing {
    unsigned char ringStorage[0x8380];
};

// Pending finalize work per reference. // src: PDB 1.10.155 FinalizeDismembermentData
struct FinalizeDismembermentData;

// One scatter-table entry: reference handle key, finalize work value, chain link.
// src: PDB 1.10.155 BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTScatterTableDefaultKVStorage>
struct FinalizeDismembermentMapEntry {
    unsigned int Key;                        // BSPointerHandle<TESObjectREFR>
    FinalizeDismembermentData* Value;
    FinalizeDismembermentMapEntry* pNext;
};

// Scatter table backing the finalize map; the empty policy bases leave one aligned gap
// before uiSize and another before pTable.
// src: PDB 1.10.155 BSTScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
struct FinalizeDismembermentScatterTable {
    unsigned char gap0[4];                   // empty BSTScatterTableTraits + BSTScatterTableDefaultHashPolicy bases
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    FinalizeDismembermentMapEntry* pTerminator;
    unsigned char gap18[8];                  // empty BSTScatterTableHeapAllocator base
    FinalizeDismembermentMapEntry* pTable;
};

// Hash map from reference handles to pending finalize work.
// src: PDB 1.10.155 BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, FinalizeDismembermentData *, BSTDefaultScatterTable>
struct FinalizeDismembermentMap {
    unsigned char gap0[8];                   // empty BSTHashMapTraits base
    FinalizeDismembermentScatterTable scatterTable;

    void Reset();
};

// Spin lock guarding the finalize map. // src: PDB 1.10.155 BSNonReentrantSpinLock
struct BSNonReentrantSpinLock {
    unsigned int uiLock;
};

// Dismemberment manager singleton; the stateless singleton base leaves the 128-byte
// aligned state ring to start at offset 0x80.
// src: PDB 1.10.155 BGSDismembermentManager : BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
struct BGSDismembermentManager {
    unsigned char gapSingletonBase[0x80];
    DismemberStateRing StateRing;
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    FinalizeDismembermentMap FinalizeDismembermentMap;
};

// Singleton instance slot filled by InitSDM. // src: PDB 1.10.155 BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::QInstancePtr::pinstanceS
extern BGSDismembermentManager* DAT_1458d4bd0;

// Shared sentinel entry an empty scatter table stores as its terminator.
// src: PDB 1.10.155 BSTScatterTableKernel<...>::QTerminatorAddr::deadbeef
extern FinalizeDismembermentMapEntry DAT_1436e01ac;

// Construct the empty state ring. // src: PDB 1.10.155 BGSDismembermentManager::DismemberStateRing::DismemberStateRing
void __fastcall BGSDismembermentManager_DismemberStateRing_ctor(DismemberStateRing* aRing);

// Dismemberment manager singleton; the stateless singleton base leaves the 128-byte
// aligned state ring to start at offset 0x80.
// src: PDB 1.10.155 BGSDismembermentManager : BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
struct BGSDismembermentManager;

// Empty the map for a fresh manager: point the terminator at the shared sentinel and
// clear the bookkeeping fields. // src: PDB 1.10.155 BSTHashMap<...> default constructor
void FinalizeDismembermentMap::Reset()
{
    scatterTable.pTerminator = &DAT_1436e01ac;
    scatterTable.uiSize = 0;
    scatterTable.uiFree = 0;
    scatterTable.uiLastFree = 0;
    scatterTable.pTable = NULL;
}

// Construct the dismemberment manager: register the singleton slot, build the state ring
// and reset the finalize map. // src: PDB 1.10.155 BGSDismembermentManager::BGSDismembermentManager
BGSDismembermentManager* __fastcall BGSDismembermentManager_ctor(BGSDismembermentManager* apManager)
{
    DAT_1458d4bd0 = apManager;
    BGSDismembermentManager_DismemberStateRing_ctor(&apManager->StateRing);
    apManager->FinalizeDismembermentMapLock.uiLock = 0;
    apManager->FinalizeDismembermentMap.Reset();
    return apManager;
}
}   // namespace f4m_1402ada70

// @f4 0x1402adac0
// BGSDismembermentManager::~BGSDismembermentManager   bsdismember.cpp:953
namespace f4m_1402adad0 {
struct Object;

struct Member8410_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8410];
	Member8410_Object k8410;
};

extern unsigned __int64 DAT_1458d4bd0;
unsigned __int64 BSTScatterTableBase_dtor(void*);

void BGSDismembermentManager_dtor(Object* apThis)
{
	unsigned __int64 r0 = BSTScatterTableBase_dtor(&apThis->k8410);
	unsigned __int64 v0 = r0;
	DAT_1458d4bd0 = 0;
}
}   // namespace f4m_1402adad0

// @f4 0x1402adb20
// BGSDismembermentManager::QueueDismemberment   bsdismember.cpp:959
namespace f4m_1402adb30 {
extern void BGSDismembermentManager_DismemberStateRing_TryPush(void*);
struct S { char pad[0x8c]; int32_t val; char pad2[0xd]; uint8_t flag; };
void BGSDismembermentManager_QueueDismemberment(void* a, S* s)
{
    if (s->val > 0xf && s->flag == 0) return;
    BGSDismembermentManager_DismemberStateRing_TryPush((char*)a + 0x80);
}
}   // namespace f4m_1402adb30

// @f4 0x1402adb50
// BGSDismembermentManager::GatherQueuedBodyPartsForDismemberment   bsdismember.cpp:986
namespace f4m_1402adb60 {
struct Entry_1402adb60
{
    char pad00[0x40];
    uint32_t id;                // 0x40
    char pad44[0x8c - 0x44];
    uint32_t value;             // 0x8c
};

struct Out_1402adb60;

class Queue_1402adb60
{
public:
    void BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment(const uint32_t* id, Out_1402adb60* out);

    char pad0000[0x80];
    char lockArea[0x7a00];      // 0x80
    Entry_1402adb60* ring[256];     // 0x7a80
    char pad8280[0x82c0 - 0x8280];
    volatile uint64_t writeIndex;   // 0x82c0
    char pad82c8[0x8340 - 0x82c8];
    uint64_t readIndex;             // 0x8340
    char pad8348[0x8380 - 0x8348];
    int64_t readers;       // 0x8380
};

void BGSDismembermentManager_DismemberStateRing_LockForIteration(char* lockOwner);
uint32_t* BSTObjectArena_Reserve(Out_1402adb60* out);

void Queue_1402adb60::BGSDismembermentManager_GatherQueuedBodyPartsForDismemberment(const uint32_t* id, Out_1402adb60* out)
{
    BGSDismembermentManager_DismemberStateRing_LockForIteration(lockArea);
    for (uint64_t i = readIndex; i != writeIndex; ++i)
    {
        Entry_1402adb60* e = ring[(uint8_t)i];
        if (e->id == *id)
        {
            uint32_t* dst = BSTObjectArena_Reserve(out);
            if (dst)
                *dst = e->value;
        }
    }
    _InterlockedDecrement64((long long*)&readers);
}
}   // namespace f4m_1402adb60

// @f4 0x1402addd0
// BGSDismembermentManager::ProcessQueuedPostDismemberments   bsdismember.cpp:1203
namespace f4m_1402adde0 {
namespace BSGraphics
{
    class StructuredBuffer;

    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x141d14e40
        bool IsBufferWritePending(StructuredBuffer& buffer);
    };
}

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSDismember
{
    // src: PC_PDB_2019. Partial layout of the compute state.
    struct DismemberCSData
    {
        uintptr_t unknown00, unknown08, unknown10, unknown18;
        uintptr_t unknown20, unknown28, unknown30, unknown38;
        uintptr_t unknown40, unknown48, unknown50, unknown58;
        uintptr_t unknown60, unknown68, unknown70, unknown78;
        uintptr_t unknown80, unknown88, unknown90, unknown98;
        uintptr_t unknownA0, unknownA8, unknownB0, unknownB8;
        uintptr_t unknownC0, unknownC8, unknownD0, unknownD8;
        uintptr_t unknownE0, unknownE8, unknownF0, unknownF8;
        BSGraphics::StructuredBuffer* writeBuffer; // src: checked for pending writes
    };

    // src: reports the first outstanding write in a compute state array
    class PendingWriteVisitor
    {
    public:
        explicit PendingWriteVisitor(int& pending) : pending(pending) {}

        bool operator()(DismemberCSData* state) const
        {
            pending = BSGraphics_gRenderer.IsBufferWritePending(*state->writeBuffer);
            return pending != 0;
        }

    private:
        int& pending;
    };
}

// src: PC_PDB_2019. The shared header provides the array's allocator and count.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        return size == 0 ? nullptr : static_cast<T*>(this->data);
    }

    T* end()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(this->data) + size;
    }

    // src: traverses a bounded range and retains the stopping position
    class IteratorRange
    {
    public:
        IteratorRange(T*& first, T* const& last) : current(first), last(last) {}

        template <class Visitor>
        void VisitUntil(const Visitor& visitor)
        {
            for (; current != last; ++current) {
                if (visitor(*current))
                    break;
            }
        }

    private:
        T*& current;
        T* const& last;
    };

    template <class Visitor>
    void VisitUntil(const Visitor& visitor)
    {
        T* current = begin();
        T* last = end();
        IteratorRange(current, last).VisitUntil(visitor);
    }
};

namespace BSTLocklessQueue
{
    // src: PC_PDB_2019. The counters occupy separate cache lines.
    template <class T, unsigned int Capacity, unsigned int SpinCount>
    class PtrMultiProdCons
    {
    public:
        void Add(T* item); // src: PC_PDB_2019 0x1402bdd50

        T* entries[Capacity];
        __declspec(align(128)) volatile unsigned int readClaim;
        __declspec(align(128)) volatile unsigned int readCommit;
        __declspec(align(128)) volatile unsigned int writeClaim;
        __declspec(align(128)) volatile unsigned int writeCommit;
    };
}

template <class T>
class BSTSingletonSDMOpStaticBuffer;
template <class T, template <class> class Policy>
class BSTSingletonSDM
{
    uint8_t unknown00;
};

// src: PC_PDB_2019
class BGSDismembermentManager
    : public BSTSingletonSDM<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ProcessQueuedPostDismemberments();

private:
    // src: PC_PDB_2019. Partial layout of a queued dismemberment.
    class DismemberState
    {
    public:
        ~DismemberState(); // src: PC_PDB_2019 0x1402afa50

        uintptr_t unknown00, unknown08, unknown10, unknown18;
        uintptr_t unknown20, unknown28, unknown30, unknown38;
        uintptr_t unknown40, unknown48, unknown50, unknown58;
        uintptr_t unknown60, unknown68, unknown70, unknown78;
        uintptr_t unknown80, unknown88, unknown90, unknown98;
        BSTArray<BSDismember::DismemberCSData*> computeStates; // src: checked for pending writes
        uintptr_t unknownB8, unknownC0, unknownC8, unknownD0, unknownD8;
    };

    // src: PC_PDB_2019. The slot and counter names describe the queue operations.
    class DismemberStateRing
    {
    public:
        BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> freeStates;
        DismemberState statePool[128];
        DismemberState* queuedStates[256];
        __declspec(align(64)) volatile int64_t reserved;
        __declspec(align(64)) volatile int64_t published;
        __declspec(align(64)) volatile int64_t processed;
        __declspec(align(64)) volatile int64_t consumed;
        __declspec(align(64)) volatile int64_t iterationLock;

        bool TryConsume()
        {
            const bool locked = _InterlockedCompareExchange64(&iterationLock, 0x1000000000000000LL, 0) == 0;
            if (!locked)
                return false;

            uint64_t slot = consumed;
            slot &= 255;
            queuedStates[slot] = nullptr;
            _mm_mfence();
            ++consumed;
            _InterlockedExchange64(&iterationLock, 0);
            return true;
        }
    };

    void ApplyPostDismemberment(DismemberState& state); // src: PC_PDB_2019 0x1402b06b0
    DismemberStateRing StateRing;
};

// src: PC_PDB_2019 0x1402adde0
void BGSDismembermentManager::ProcessQueuedPostDismemberments()
{
    const int64_t processed = StateRing.processed;
    if (StateRing.consumed == processed)
        return;

    int fencePending = 0;
    uint64_t slot = StateRing.consumed;
    slot &= 255;
    DismemberState* state = StateRing.queuedStates[slot];
    state->computeStates.VisitUntil(BSDismember::PendingWriteVisitor(fencePending));

    if (fencePending)
        return;

    DismemberStateRing& ring = StateRing;
    if (ring.TryConsume()) {
        ApplyPostDismemberment(*state);
        state->~DismemberState();
        ring.freeStates.Add(state);
    }
}
}   // namespace f4m_1402adde0

// @f4 0x1402af290
// BGSDismembermentManager::RemoveStumpAndMeatCuff   bsdismember.cpp:3257
namespace f4m_1402af2a0 {
struct Object;
struct Arg;
struct Target;

// Captures by reference.  src: reasoned name
struct Pack {
    uint32_t* value;
    Arg* arg;
};

void BSVisit_TraverseScenegraphGeometries(Target* target, Pack* pack);

// Runs the worker on the target with the argument and value.
void BGSDismembermentManager_RemoveStumpAndMeatCuff(Object* object, Arg* arg, Target* target, uint32_t value)
{
    Pack pack = { &value, arg };
    BSVisit_TraverseScenegraphGeometries(target, &pack);
}
}   // namespace f4m_1402af2a0

// @f4 0x1402af9d0
// BGSDismembermentManager::DismemberState::DismemberState   bsdismember.cpp:820
namespace f4m_1402af9e0 {
// Constructor of an alias-area data block (next to the BGSRefCollectionAlias code): runs the base part's constructor
// (DISMEMBERMENT_CREATION_DATA_ctor), constructs two BSTArrays and clears the two pointers after them. Class name unknown.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase()

template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct AliasDataBase1402ad630;
AliasDataBase1402ad630* DISMEMBERMENT_CREATION_DATA_ctor(AliasDataBase1402ad630* base) throw();

struct AliasDataBase1402ad630
{
    AliasDataBase1402ad630() { DISMEMBERMENT_CREATION_DATA_ctor(this); }

    char unk00[0xa0];
};

struct AliasData1402af9e0 : AliasDataBase1402ad630
{
    AliasData1402af9e0();

    HeapArray<void*> first;     // a0
    HeapArray<void*> second;    // b8
    void* unkd0;                // d0
    void* unkd8;                // d8
};

AliasData1402af9e0::AliasData1402af9e0() : unkd0(0), unkd8(0)
{
}
}   // namespace f4m_1402af9e0

// @f4 0x1402afad0
// BGSDismembermentManager::DismemberStateRing::DismemberStateRing   bsdismember.cpp:830
namespace f4m_1402afae0 {
namespace BSTLocklessQueue {
template <class T, int Capacity, int Mode>
class PtrMultiProdCons {
  __declspec(align(64)) T *QueueA[Capacity];
  volatile unsigned uiQueueStart;
  char startIsolation[124];
  volatile unsigned uiQueueFetched;
  char fetchedIsolation[124];
  volatile unsigned uiQueueEnd;
  char endIsolation[124];
  volatile unsigned uiQueueAlloced;
  char allocationIsolation[124];

public:
  PtrMultiProdCons() {
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
  }
};
}

template <class T> struct BSTAtomicValue {
  T value;
  BSTAtomicValue() : value(0) {}
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add(void *self, void *apElement);

class BGSDismembermentManager {
public:
  class DismemberState {
  public:
    unsigned char stateData[0xe0];
  };

  struct DismemberStateRing {
    BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> Free;
    DismemberState BufferA[128];
    DismemberState *PendingA[256];
    __declspec(align(64)) BSTAtomicValue<unsigned __int64> Claimed;
    __declspec(align(64)) volatile unsigned __int64 Committed;
    __declspec(align(64)) unsigned __int64 ProcessCursor;
    __declspec(align(64)) volatile unsigned __int64 PostProcessCursor;
    __declspec(align(128)) BSTAtomicValue<unsigned __int64> ConsumptionBarrier;

    DismemberStateRing();
  };
};

// src: PC_PDB_2019 0x1402afae0
BGSDismembermentManager::DismemberStateRing::DismemberStateRing() : Committed(0), ProcessCursor(0), PostProcessCursor(0) {
  DismemberState *pBegin = BufferA;
  DismemberState *pEnd = pBegin + 128;
  for (DismemberState *pState = pBegin; pState != pEnd; ++pState)
    BSTLocklessQueue_PtrMultiProdCons_Add(&Free, pState);
  DismemberState **ppBegin = PendingA;
  DismemberState **ppEnd = ppBegin + 256;
  for (DismemberState **ppPending = ppBegin; ppPending != ppEnd; ++ppPending)
    *ppPending = 0;
}
}   // namespace f4m_1402afae0

// @f4 0x1402afe80
// BGSDismembermentManager::DismemberStateRing::DeallocateState   bsdismember.cpp:894
namespace f4m_1402afe90 {
void BGSDismembermentManager_DismemberState_dtor(void*, void*);
void BSTLocklessQueue_PtrMultiProdCons_Add(void*, void*);

void BGSDismembermentManager_DismemberStateRing_DeallocateState(void* apArg1, void* apArg2)
{
    BGSDismembermentManager_DismemberState_dtor(apArg2, apArg2);
    BSTLocklessQueue_PtrMultiProdCons_Add(apArg1, apArg2);
}
}   // namespace f4m_1402afe90

// @f4 0x1402afec0
// BGSDismembermentManager::DismemberStateRing::LockForIteration   bsdismember.cpp:936
namespace f4m_1402afed0 {
// addr: 0x1402afed0
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
struct Manager_1402afed0 { uint8_t pad[0x8300]; volatile int64_t lock; };
// src: reasoned lock acquire with backoff
void BGSDismembermentManager_DismemberStateRing_LockForIteration(Manager_1402afed0* self)
{
    const uint64_t mask = 0xefffffffffffffffULL;
    uint32_t spins = 0;
    uint64_t exp = self->lock & mask;
    uint64_t old = _InterlockedCompareExchange64(&self->lock, exp + 1, exp);
    while (old != exp) {
        uint32_t ms;
        if (spins < 10000) { ++spins; ms = 0; }
        else ms = 1;
        Sleep(ms);
        exp = old & mask;
        old = _InterlockedCompareExchange64(&self->lock, exp + 1, exp);
    }
}
}   // namespace f4m_1402afed0

// @f4 0x1402aff60
// BGSDismembermentManager::CollectShapes   bsdismember.cpp:1624
namespace f4m_1402aff70 {
// Runs the visit BSVisit_TraverseScenegraphAVObjects over the source's container with a context made of the arguments, then reports
// whether the result collected anything.

struct VisitResult
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t count;  // 10
};

struct VisitSource
{
	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint64_t unk18;     // 18
	uint64_t unk20;     // 20
	uint64_t unk28;     // 28
	uint64_t unk30;     // 30
	uint64_t unk38;     // 38
	uint64_t unk40;     // 40
	void* container;    // 48
};

struct VisitContext
{
	uint32_t* filter;      // 00
	VisitSource* source;   // 08
	void* data;            // 10
	VisitResult* result;   // 18
};

void BSVisit_TraverseScenegraphAVObjects(void* a_container, VisitContext* a_context);

struct VisitRunner
{
	bool BGSDismembermentManager_CollectShapes(VisitSource* a_source, void* a_data, VisitResult* a_result, uint32_t a_filter);
};

bool VisitRunner::BGSDismembermentManager_CollectShapes(VisitSource* a_source, void* a_data, VisitResult* a_result, uint32_t a_filter)
{
	VisitContext context = { &a_filter, a_source, a_data, a_result };
	BSVisit_TraverseScenegraphAVObjects(a_source->container, &context);
	return a_result->count ? true : false;
}
}   // namespace f4m_1402aff70

// @f4 0x1402affb0
// BGSDismembermentManager::FindValidOffset   bsdismember.cpp:1689
namespace f4m_1402affc0 {
// Shared float constant read at the start of the function.
extern float DAT_142c48d68;

// Callee taking a context pointer, a parameter record and a value.
void BSTArray_ForEach(void* context, void* record, uint64_t value);

// Forwards the value and the extra argument to BSTArray_ForEach through a record of references
// and returns the flag the callee sets.
bool BGSDismembermentManager_FindValidOffset(void* unused, void* ref, uint64_t value, void* context, uint64_t extra)
{
    float scale = DAT_142c48d68;
    bool done = false;

    uint64_t args[5] = {
        value,
        (uint64_t)&ref,
        extra,
        (uint64_t)&scale,
        (uint64_t)&done,
    };

    BSTArray_ForEach(context, args, value);
    return done;
}
}   // namespace f4m_1402affc0

// @f4 0x1402b0020
// BGSDismembermentManager::FindDismemberBone   bsdismember.cpp:1720
namespace f4m_1402b0030 {
class BSSubIndexTriShape;class NiTransform;struct DISMEMBERMENT_CREATION_DATA;
template<class T>class NiPointer {public:T* pointer;};
struct BoneVisitor_1402b0030 {DISMEMBERMENT_CREATION_DATA const* input;NiTransform* transform;bool* found;};
extern int lambda_566f5ad3_op_call(BoneVisitor_1402b0030*,NiPointer<BSSubIndexTriShape> const*);
template<class T,class A>class BSTArray:public A,public BSTArrayBase {public:
    T const* begin() const { T const* r=0; if(size) r=static_cast<T const*>(data); return r; }
    T const* end() const { T const* r=0; if(size) r=static_cast<T const*>(data)+size; return r; }
};
class BGSDismembermentManager {bool FindDismemberBone(DISMEMBERMENT_CREATION_DATA const&,BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator> const&,NiTransform&);};
// src: PC_PDB_2019 0x1402b0030
bool BGSDismembermentManager::FindDismemberBone(DISMEMBERMENT_CREATION_DATA const& arInput,BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator> const& arShapeArray,NiTransform& boneTransform)
{
    bool bfoundbone=false;
    BoneVisitor_1402b0030 visitor={&arInput,&boneTransform,&bfoundbone};
    NiPointer<BSSubIndexTriShape> const* first=arShapeArray.begin(); NiPointer<BSSubIndexTriShape> const* last=arShapeArray.end();
    if(first!=last){for(;first!=last;++first){if(lambda_566f5ad3_op_call(&visitor,first)!=1)break;} return bfoundbone;}
    return false;
}
}   // namespace f4m_1402b0030

// @f4 0x1402b00a0
// BGSDismembermentManager::FillConstantBuffer   bsdismember.cpp:1770
namespace f4m_1402b00b0 {
struct NiPoint4 {
  union {
    __m128 v;
    struct {
      float x, y, z, w;
    };
  };
};

namespace BSDismember {
struct DismemberCSData {
  char pad0[0x20];
  NiPoint4 Rotate[3];
  char pad50[0xd0 - 0x50];
  unsigned int uiData0;
  unsigned int uiData1;
  unsigned __int64 uiBits0;
  unsigned __int64 uiBits1;
  char padE8[0x110 - 0xe8];
  unsigned int uiData2;
  char pad114[0x1d0 - 0x114];
  NiPoint4 Vec0;
  NiPoint4 Vec1;
};
struct ComputeSegmentData {
  unsigned int a, b, c, d;
};
}

class BGSDismembermentManager {
  void FillConstantBuffer(const BSDismember::DismemberCSData &arDismemberData,
                          BSDismember::ComputeSegmentData *const apComputeSegmentData,
                          const unsigned int &numSegments,
                          const unsigned int &aConstantBufferSizeMax,
                          unsigned char *apConstantBuffer);
};

template <class T> static inline void AddToBuffer(unsigned char *apBuffer, unsigned int &auiOffset, const T &aValue) {
  *reinterpret_cast<T *>(apBuffer + auiOffset) = aValue;
  auiOffset += sizeof(T);
}

static inline void AlignBuffer(unsigned int &auiOffset) { auiOffset = (auiOffset + 15) & ~15u; }

// src: PC_PDB_2019 0x1402b00b0
void BGSDismembermentManager::FillConstantBuffer(const BSDismember::DismemberCSData &arDismemberData,
                                                 BSDismember::ComputeSegmentData *const apComputeSegmentData,
                                                 const unsigned int &numSegments,
                                                 const unsigned int &aConstantBufferSizeMax,
                                                 unsigned char *apConstantBuffer) {
  unsigned int uiOffset = 0;
  const unsigned int ui0 = (unsigned int)((arDismemberData.uiBits0 >> 14) & 0x3c);
  const unsigned int ui1 = (unsigned int)((arDismemberData.uiBits0 >> 18) & 0x3c);
  const unsigned int ui2 = (unsigned int)((arDismemberData.uiBits0 >> 6) & 0x3c);
  const unsigned int ui3 = (unsigned int)((arDismemberData.uiBits0 >> 10) & 0x3c);
  const unsigned int ui4 = (unsigned int)((arDismemberData.uiBits0 >> 22) & 0x3c);
  const unsigned int ui5 = (unsigned int)((arDismemberData.uiBits0 >> 26) & 0x3c);
  const unsigned int ui6 = (unsigned int)((arDismemberData.uiBits1 >> 34) & 0x3c);
  const unsigned int uiD0 = arDismemberData.uiData0;
  NiPoint4 tmp;
  tmp.x = arDismemberData.Rotate[0].x;
  tmp.y = arDismemberData.Rotate[1].x;
  (&tmp.z)[0] = arDismemberData.Rotate[2].x;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  tmp.x = arDismemberData.Rotate[0].y;
  tmp.y = arDismemberData.Rotate[1].y;
  tmp.z = arDismemberData.Rotate[2].y;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  tmp.x = arDismemberData.Rotate[0].z;
  tmp.y = arDismemberData.Rotate[1].z;
  tmp.z = arDismemberData.Rotate[2].z;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.Vec0.v);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.Vec1.v);
  AddToBuffer(apConstantBuffer, uiOffset, uiD0);
  AddToBuffer(apConstantBuffer, uiOffset, ui0);
  AddToBuffer(apConstantBuffer, uiOffset, ui1);
  AddToBuffer(apConstantBuffer, uiOffset, ui2);
  AddToBuffer(apConstantBuffer, uiOffset, ui3);
  AddToBuffer(apConstantBuffer, uiOffset, ui4);
  AddToBuffer(apConstantBuffer, uiOffset, ui5);
  AddToBuffer(apConstantBuffer, uiOffset, ui6);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.uiData1);
  AlignBuffer(uiOffset);
  AddToBuffer(apConstantBuffer, uiOffset, 1u);
  AddToBuffer(apConstantBuffer, uiOffset, numSegments);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.uiData2);
  AlignBuffer(uiOffset);
  for (unsigned int i = 0; i < 12; ++i) {
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].a);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].b);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].c);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].d);
  }
}
}   // namespace f4m_1402b00b0

// @f4 0x1402b0490
// BGSDismembermentManager::ApplyDismemberment   bsdismember.cpp:1284
namespace f4m_1402b04a0 {
struct Node_1402b04a0;
struct Object2_1402b04a0;
struct Manager_1402b04a0;
struct Data_1402b04a0;

extern uint64_t FixedStrings_strLimbNodeName;

struct Handle_1402b04a0
{
    void* unk00;                     
};

struct Data_1402b04a0
{
    uint8_t unk00[0x40];             
    Handle_1402b04a0 handle;    
    uint8_t unk48[0x44];             
    uint32_t replacementFlag;        
    uint8_t unk90[0x0d];             
    uint8_t hasFaceFlag;             
};

struct RefBase_1402b04a0
{
    virtual void unk00_1402b04a0() {}
    virtual void unk08() {}

    long handleRefs;                 
};

struct Object2_1402b04a0
{
    virtual void v000_1402b04a0() = 0; virtual void v001_1402b04a0() = 0; virtual void v002_1402b04a0() = 0; virtual void v003_1402b04a0() = 0; virtual void v004_1402b04a0() = 0; virtual void v005_1402b04a0() = 0; virtual void v006_1402b04a0() = 0; virtual void v007_1402b04a0() = 0; virtual void v008_1402b04a0() = 0; virtual void v009_1402b04a0() = 0;
    virtual void v010_1402b04a0() = 0; virtual void v011_1402b04a0() = 0; virtual void v012_1402b04a0() = 0; virtual void v013_1402b04a0() = 0; virtual void v014_1402b04a0() = 0; virtual void v015_1402b04a0() = 0; virtual void v016_1402b04a0() = 0; virtual void v017_1402b04a0() = 0; virtual void v018_1402b04a0() = 0; virtual void v019_1402b04a0() = 0;
    virtual void v020_1402b04a0() = 0; virtual void v021_1402b04a0() = 0; virtual void v022_1402b04a0() = 0; virtual void v023_1402b04a0() = 0; virtual void v024_1402b04a0() = 0; virtual void v025_1402b04a0() = 0; virtual void v026_1402b04a0() = 0; virtual void v027_1402b04a0() = 0; virtual void v028_1402b04a0() = 0; virtual void v029_1402b04a0() = 0;
    virtual void v030_1402b04a0() = 0; virtual void v031_1402b04a0() = 0; virtual void v032_1402b04a0() = 0; virtual void v033_1402b04a0() = 0; virtual void v034_1402b04a0() = 0; virtual void v035_1402b04a0() = 0; virtual void v036_1402b04a0() = 0; virtual void v037_1402b04a0() = 0; virtual void v038_1402b04a0() = 0; virtual void v039_1402b04a0() = 0;
    virtual void v040_1402b04a0() = 0; virtual void v041_1402b04a0() = 0; virtual void v042_1402b04a0() = 0; virtual void v043_1402b04a0() = 0; virtual void v044_1402b04a0() = 0; virtual void v045_1402b04a0() = 0; virtual void v046_1402b04a0() = 0; virtual void v047_1402b04a0() = 0; virtual void v048_1402b04a0() = 0; virtual void v049_1402b04a0() = 0;
    virtual void v050_1402b04a0() = 0; virtual void v051_1402b04a0() = 0; virtual void v052_1402b04a0() = 0; virtual void v053_1402b04a0() = 0; virtual void v054_1402b04a0() = 0; virtual void v055_1402b04a0() = 0; virtual void v056_1402b04a0() = 0; virtual void v057_1402b04a0() = 0; virtual void v058_1402b04a0() = 0; virtual void v059_1402b04a0() = 0;
    virtual void v060_1402b04a0() = 0; virtual void v061_1402b04a0() = 0; virtual void v062_1402b04a0() = 0; virtual void v063_1402b04a0() = 0; virtual void v064_1402b04a0() = 0; virtual void v065_1402b04a0() = 0; virtual void v066_1402b04a0() = 0; virtual void v067_1402b04a0() = 0; virtual void v068_1402b04a0() = 0; virtual void v069_1402b04a0() = 0;
    virtual void v070_1402b04a0() = 0; virtual void v071_1402b04a0() = 0; virtual void v072_1402b04a0() = 0; virtual void v073_1402b04a0() = 0; virtual void v074_1402b04a0() = 0; virtual void v075_1402b04a0() = 0; virtual void v076_1402b04a0() = 0; virtual void v077_1402b04a0() = 0; virtual void v078_1402b04a0() = 0; virtual void v079_1402b04a0() = 0;
    virtual void v080_1402b04a0() = 0; virtual void v081_1402b04a0() = 0; virtual void v082_1402b04a0() = 0; virtual void v083_1402b04a0() = 0; virtual void v084_1402b04a0() = 0; virtual void v085_1402b04a0() = 0; virtual void v086_1402b04a0() = 0; virtual void v087_1402b04a0() = 0; virtual void v088_1402b04a0() = 0; virtual void v089_1402b04a0() = 0;
    virtual void v090_1402b04a0() = 0; virtual void v091_1402b04a0() = 0; virtual void v092_1402b04a0() = 0; virtual void v093_1402b04a0() = 0; virtual void v094_1402b04a0() = 0; virtual void v095_1402b04a0() = 0; virtual void v096_1402b04a0() = 0; virtual void v097_1402b04a0() = 0; virtual void v098_1402b04a0() = 0; virtual void v099_1402b04a0() = 0;
    virtual void v100_1402b04a0() = 0; virtual void v101_1402b04a0() = 0; virtual void v102_1402b04a0() = 0; virtual void v103_1402b04a0() = 0; virtual void v104_1402b04a0() = 0; virtual void v105_1402b04a0() = 0; virtual void v106_1402b04a0() = 0; virtual void v107_1402b04a0() = 0; virtual void v108_1402b04a0() = 0; virtual void v109_1402b04a0() = 0;
    virtual void v110_1402b04a0() = 0; virtual void v111_1402b04a0() = 0; virtual void v112_1402b04a0() = 0; virtual void v113_1402b04a0() = 0; virtual void v114_1402b04a0() = 0; virtual void v115_1402b04a0() = 0; virtual void v116_1402b04a0() = 0; virtual void v117_1402b04a0() = 0; virtual void v118_1402b04a0() = 0; virtual void v119_1402b04a0() = 0;
    virtual void v120_1402b04a0() = 0; virtual void v121_1402b04a0() = 0; virtual void v122_1402b04a0() = 0; virtual void v123_1402b04a0() = 0; virtual void v124_1402b04a0() = 0; virtual void v125_1402b04a0() = 0; virtual void v126_1402b04a0() = 0; virtual void v127_1402b04a0() = 0; virtual void v128_1402b04a0() = 0; virtual void v129_1402b04a0() = 0;
    virtual void v130_1402b04a0() = 0; virtual void v131_1402b04a0() = 0; virtual void v132_1402b04a0() = 0; virtual void v133_1402b04a0() = 0; virtual void v134_1402b04a0() = 0; virtual void v135_1402b04a0() = 0; virtual void v136_1402b04a0() = 0; virtual void v137_1402b04a0() = 0; virtual void v138_1402b04a0() = 0;
    virtual Node_1402b04a0* getRoot_1402b04a0(void* arg) = 0;

    uint8_t unk08[0x12];             
    uint8_t formType;                
    uint8_t unk1b[0x05];             
    RefBase_1402b04a0 refBase;       
};

struct Node_1402b04a0
{
    virtual void unk00_1402b04a0() = 0;
    virtual void unk08() = 0;
    virtual void unk10_1402b04a0() = 0;
    virtual void unk18_1402b04a0() = 0;
    virtual Node_1402b04a0* getChild_1402b04a0() = 0;

    long refCount;                   
};

struct NodePointer_1402b04a0
{
    Node_1402b04a0* node;            

    NodePointer_1402b04a0() {}
    void release()
    {
        Node_1402b04a0* held = node;
        if (held)
        {
            long remaining = _InterlockedDecrement(&held->refCount);
            if (remaining == 0)
                held->unk08();
        }
    }
    void assign(Node_1402b04a0* next)
    {
        Node_1402b04a0* previous = node;
        if (previous != next)
        {
            if (next)
                _InterlockedIncrement(&next->refCount);
            (&node)[0] = next;
            if (previous)
            {
                long remaining = _InterlockedDecrement(&previous->refCount);
                if (remaining == 0)
                    previous->unk08();
            }
        }
    }
};

struct Context_1402b04a0
{
    NodePointer_1402b04a0* previous; 
    Data_1402b04a0* data;            
};

bool BSPointerHandleManagerInterface_GetSmartPointer(Handle_1402b04a0* handle, Object2_1402b04a0** out);
Node_1402b04a0* BSUtilities_GetObjectByName(Node_1402b04a0* root, const uint64_t* name, bool first, bool second);
void NiNode_ForEachChild(Node_1402b04a0* node, Context_1402b04a0* context);
void TESObjectREFR_FixDisplayedHeadParts(Object2_1402b04a0* actor, void* faceNode, bool first, bool second);
NodePointer_1402b04a0* BGSDismembermentManager_DoModelSwapDismemberment(Manager_1402b04a0* self, NodePointer_1402b04a0* out, Data_1402b04a0* data);
bool BGSDismembermentManager_DoCut(Manager_1402b04a0* self, Data_1402b04a0* data, NodePointer_1402b04a0* previous);
void BGSDismembermentManager_HandleLimbReplacement(Manager_1402b04a0* self, Data_1402b04a0* data, NodePointer_1402b04a0* current, NodePointer_1402b04a0* previous);
void BGSDismembermentManager_FinalizeDismemberment(Manager_1402b04a0* self, Data_1402b04a0* data, NodePointer_1402b04a0* current, NodePointer_1402b04a0* previous);
void BSFadeNode_AtomicUpdateGeomArray(Node_1402b04a0* node, bool update);

// src: PC_PDB_2019 0x1402b04a0
void BGSDismembermentManager_ApplyDismemberment(Manager_1402b04a0* self, Data_1402b04a0* data)
{
    NodePointer_1402b04a0 splimbReplacement;
    NodePointer_1402b04a0 sppreviousLimbReplacement;
    Object2_1402b04a0* actor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&data->handle, &actor);
    if (!actor)
        return;

    Object2_1402b04a0* subject = actor->formType == 0x41 ? actor : 0;
    Node_1402b04a0* root = subject->getRoot_1402b04a0(0);
    if (root)
    {
        (&splimbReplacement.node)[0] = 0;
        (&sppreviousLimbReplacement.node)[0] = 0;

        Node_1402b04a0* face = BSUtilities_GetObjectByName(root, &FixedStrings_strLimbNodeName, true, true);
        if (face)
        {
            Node_1402b04a0* child = face->getChild_1402b04a0();
            if (child)
            {
                Context_1402b04a0 context;
                (&context.data)[0] = data;
                (&context.previous)[0] = &sppreviousLimbReplacement;
                NiNode_ForEachChild(child, &context);
            }
        }

        if (data->hasFaceFlag)
        {
            if (data->replacementFlag == 1)
                TESObjectREFR_FixDisplayedHeadParts(subject, 0, false, true);
            NodePointer_1402b04a0 temp;
            NodePointer_1402b04a0* result = BGSDismembermentManager_DoModelSwapDismemberment(self, &temp, data);
            splimbReplacement.assign(result->node);
            temp.release();
        }
        else
        {
            BGSDismembermentManager_DoCut(self, data, &sppreviousLimbReplacement);
        }

        BGSDismembermentManager_HandleLimbReplacement(self, data, &splimbReplacement, &sppreviousLimbReplacement);
        BGSDismembermentManager_FinalizeDismemberment(self, data, &splimbReplacement, &sppreviousLimbReplacement);
        BSFadeNode_AtomicUpdateGeomArray(root, false);
        sppreviousLimbReplacement.release();
        splimbReplacement.release();
    }

    RefBase_1402b04a0* base = &actor->refBase;
    long remaining = _InterlockedDecrement(&base->handleRefs);
    if ((remaining & 0x3ff) == 0)
        base->unk08();
}
}   // namespace f4m_1402b04a0

// @f4 0x1402b0b20
// BGSDismembermentManager::MergePreviousSeveredLimbs   bsdismember.cpp:1425
namespace f4m_1402b0b30 {
class NiObject;
extern void BSTScatterTableBase_dtor_2(void *table);
extern void BSTScatterTableBase_dtor_3(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_3(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_2(this);
}

extern const unsigned char DAT_1436d8ca8[];
extern const unsigned char DAT_1436d8cac[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(DAT_1436d8ca8), m_kProcessMap(DAT_1436d8cac),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

template <class T> class NiPointer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  NiObject *Clone(NiCloningProcess &);
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LinkObject(NiStream &);
  virtual void unresolved_vfunc_28();
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
};
class NiObjectNET : public NiObject {
public:
  char namedObjectState[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *pParent;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  NiNode(unsigned int);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
};
class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct BoneMapNode {
  void *entries[6];
  BoneMapNode *children[7];
  unsigned count;
  unsigned char arenaTail[20];
};
class BoneMap;
extern void BSTBTreePolicy_dtor(BoneMap *);
class BoneMap : public BSTObjectArenaScrapAlloc {
public:
  BoneMapNode *root;
  void *extra;
  BoneMap() : root(0), extra(0) {
    BoneMapNode *node = static_cast<BoneMapNode *>(Allocate(128));
    node->count = 0;
    node->children[0] = 0;
    root = node;
  }
  ~BoneMap() { BSTBTreePolicy_dtor(this); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
struct DISMEMBERMENT_CREATION_DATA {
  struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
  } ReferencePose;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  NiNode *spModelRoot, *spDismemberBone;
  void *spDismemberTexSet, *spMeatCollarTexSet;
  unsigned char DismemberObject[16];
  void *pDismemberLocation;
  float fCutOffset, fCutRadius, fTessellationFactor;
  int eLimb, eDismemberCause;
  unsigned uiSeg;
  bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
};
struct ActorSceneMethods {
  void *precedingMethods[139];
  NiNode *(*Get3D)(Actor *, bool);
};

extern BSFixedString FixedStrings_strLimbNodeName;
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void FixRootBoneCollision(NiPointer<NiNode> &);
extern void bhkUtilFunctions_MoveCollisionToNewObject(NiAVObject *, NiAVObject *);
extern void NiAVObject_DetachFromScenegraph(NiAVObject *);
extern void AIProcess_StoreDismemberedLimbNode(AIProcess *, int, NiNode *);
namespace BSDismember {
struct FindRootFunctor {
  BoneMap &rMap;
  NiNode *pRoot;
  unsigned RootCount;
  bool Find(NiNode *p) { return DoFind(p); }

private:
  bool DoFind(NiNode *);
};
struct CloneBoneFunctor {
  BoneMap &rMap;
  const DISMEMBERMENT_CREATION_DATA &rInput;
  NiCloningProcess &rProc;
  NiNode *pRoot;
  NiNode *pHitBone;
  bool bStopCloning, bFoundHavok;
  CloneBoneFunctor(BoneMap &map, const DISMEMBERMENT_CREATION_DATA &input,
                   NiCloningProcess &proc, NiNode *root)
      : rMap(map), rInput(input), rProc(proc), pRoot(root), pHitBone(0),
        bStopCloning(false), bFoundHavok(false) {}
  NiNode *Clone() { return DoClone(rInput.spModelRoot, false, false); }

private:
  NiNode *DoClone(NiNode *, bool, bool);
};
} // namespace BSDismember
struct CollectBones {
  BoneMap &map;
};
struct MergeBones {
  NiNode *&phitbone;
  NiPointer<NiNode> &root;
};
extern void BSVisit_TraverseScenegraphGeometries_2(NiNode *, const CollectBones &);
extern void BSVisit_TraverseScenegraphGeometries_3(NiNode *, const CollectBones &);
extern void BSVisit_TraverseScenegraphGeometries_4(NiNode *, const MergeBones &);
extern void BSVisit_TraverseScenegraphGeometries_5(NiNode *, const MergeBones &);
class BGSDismembermentManager {
  void MergePreviousSeveredLimbs(const DISMEMBERMENT_CREATION_DATA &,
                                 NiPointer<NiNode> &, NiPointer<NiNode> &,
                                 Actor *) throw();
};
// src: PC_PDB_2019 0x1402b0b30
void BGSDismembermentManager::MergePreviousSeveredLimbs(
    const DISMEMBERMENT_CREATION_DATA &arInput, NiPointer<NiNode> &aspLimb,
    NiPointer<NiNode> &aspPrevLimb, Actor *apActor) throw() {
  BoneMap boneMap;
  CollectBones previous = {boneMap};
  BSVisit_TraverseScenegraphGeometries_2(aspPrevLimb.m_pObject, previous);
  CollectBones current = {boneMap};
  BSVisit_TraverseScenegraphGeometries_3(aspLimb.m_pObject, current);
  NiCloningProcess cproc(1.0f);
  cproc.m_eCopyType = 1;
  BSDismember::FindRootFunctor fr = {boneMap, 0, 0};
  if (arInput.spModelRoot)
    fr.Find(arInput.spModelRoot);
  BSDismember::CloneBoneFunctor cb(boneMap, arInput, cproc, fr.pRoot);
  NiPointer<NiNode> sprootBoneParent(cb.Clone());
  NiNode *phitbone = cb.pHitBone;
  MergeBones previousBones = {phitbone, sprootBoneParent};
  BSVisit_TraverseScenegraphGeometries_4(aspPrevLimb.m_pObject, previousBones);
  MergeBones currentBones = {phitbone, sprootBoneParent};
  BSVisit_TraverseScenegraphGeometries_5(aspLimb.m_pObject, currentBones);
  FixRootBoneCollision(sprootBoneParent);
  NiNode *model = apActor ? (*reinterpret_cast<ActorSceneMethods **>(apActor))
                                ->Get3D(apActor, false)
                          : 0;
  NiNode *attach =
      static_cast<NiNode *>(BSUtilities_GetObjectByName(model, FixedStrings_strLimbNodeName, true, true));
  NiAVObject *detached = aspLimb.m_pObject;
  while (detached->pParent && detached->pParent != attach)
    detached = detached->pParent;
  bhkUtilFunctions_MoveCollisionToNewObject(detached, sprootBoneParent.m_pObject);
  NiAVObject_DetachFromScenegraph(detached);
  attach->AttachChild(sprootBoneParent.m_pObject, true);
  if (apActor && apActor->pCurrentProcess)
    AIProcess_StoreDismemberedLimbNode(apActor->pCurrentProcess, arInput.eLimb,
                  sprootBoneParent.m_pObject);
}
}   // namespace f4m_1402b0b30

// @f4 0x1402b0db0
// BGSDismembermentManager::DoModelSwapDismemberment   bsdismember.cpp:1538
namespace f4m_1402b0dc0 {
class NiObject;
extern void BSTScatterTableBase_dtor_2(void *table);
extern void BSTScatterTableBase_dtor_3(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_3(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_2(this);
}

extern const unsigned char DAT_1436d8ca8[];
extern const unsigned char DAT_1436d8cac[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(DAT_1436d8ca8), m_kProcessMap(DAT_1436d8cac),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

template <class T> class NiPointer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  NiObject *Clone(NiCloningProcess &);
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LinkObject(NiStream &);
  virtual void unresolved_vfunc_28();
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
};
class NiObjectNET : public NiObject {
public:
  char namedObjectState[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *pParent;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  NiNode(unsigned int);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
};
class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct CollisionTreeNode {
  NiPointer<bhkNPCollisionObject> *entries[6];
  CollisionTreeNode *children[7];
  unsigned count;
  unsigned char arenaTail[20];
};
class CollisionSet;
extern void BSTBTreePolicy_dtor_2(CollisionSet *);
class CollisionSet : public BSTObjectArenaScrapAlloc {
public:
  CollisionTreeNode *root;
  void *extra;
  CollisionSet() : root(0), extra(0) {
    CollisionTreeNode *node = static_cast<CollisionTreeNode *>(Allocate(128));
    node->count = 0;
    node->children[0] = 0;
    root = node;
  }
  ~CollisionSet() { BSTBTreePolicy_dtor_2(this); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  void Set(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
struct DISMEMBERMENT_CREATION_DATA {
  struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
  } ReferencePose;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  NiNode *spModelRoot, *spDismemberBone;
  void *spDismemberTexSet, *spMeatCollarTexSet;
  unsigned char DismemberObject[16];
  void *pDismemberLocation;
  float fCutOffset, fCutRadius, fTessellationFactor;
  int eLimb, eDismemberCause;
  unsigned uiSeg;
  bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
};
struct ActorSceneMethods {
  void *precedingMethods[139];
  NiNode *(*Get3D)(Actor *, bool);
};
class BGSBodyPart;
class BGSBodyPartData;
struct BodyPartVisitor {
  const DISMEMBERMENT_CREATION_DATA &input;
  Actor *&actor;
  BGSBodyPart *&bodyPart;
};
struct CollisionVisitor {
  CollisionSet &collisionObjects;
};
class HandleManager;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
  static bool GetSmartPointer(const Handle &aHandle, NiPointer<T> &out) {
    unsigned bits = aHandle.iBits;
    if (bits) {
      unsigned index = bits & 0x1fffff;
      unsigned age = bits & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.pObject));
      if (!(entry.iHandleEntryBits & 0x4000000) ||
          (entry.iHandleEntryBits & 0x3e00000) != age ||
          (out.m_pObject->m_uiRefCount >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.m_pObject != 0;
  }
};
extern BGSBodyPartData *Actor_GetBodyPartData(const Actor *);
extern BGSBodyPart *BGSBodyPartData_GetBodyPart(const BGSBodyPartData *, int);
extern void NiNode_ForEachChild_2(NiNode *, BodyPartVisitor &);
extern void BSVisit_TraverseScenegraphNPCollision(NiNode *, CollisionVisitor &);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void NiObjectNET_SetName(NiObjectNET *, BSFixedString &);
extern BSFixedString FixedStrings_strLimbNodeName;
class BGSDismembermentManager {
  // Q14: the cloning operation has no exception cleanup.
  NiPointer<NiNode>
  DoModelSwapDismemberment(const DISMEMBERMENT_CREATION_DATA &arInput) throw();
};

// src: PC_PDB_2019 0x1402b0dc0
NiPointer<NiNode> BGSDismembermentManager::DoModelSwapDismemberment(
    const DISMEMBERMENT_CREATION_DATA &arInput) throw() {
  CollisionSet cacheColObjSet;
  NiCloningProcess cloningProcess(1.0f);
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> actorHandle;
  actorHandle.iBits = arInput.hActor.iBits;
  NiPointer<TESObjectREFR> spactorhandle;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(actorHandle,
                                                     spactorhandle);
  Actor *pactor = spactorhandle.m_pObject->cFormType == 65
                      ? static_cast<Actor *>(spactorhandle.m_pObject)
                      : 0;
  NiNode *root =
      (*reinterpret_cast<ActorSceneMethods **>(pactor))->Get3D(pactor, false);
  BGSBodyPartData *parts = Actor_GetBodyPartData(pactor);
  BGSBodyPart *pbodyPart = parts ? BGSBodyPartData_GetBodyPart(parts, arInput.eLimb) : 0;
  if (!arInput.bExplode) {
    BodyPartVisitor visitor = {arInput, pactor, pbodyPart};
    NiNode_ForEachChild_2(root, visitor);
  }
  NiPointer<NiNode> copy(
      arInput.spDismemberBone->Clone(cloningProcess)->IsNode());
  CollisionVisitor visitor = {cacheColObjSet};
  BSVisit_TraverseScenegraphNPCollision(copy.m_pObject, visitor);
  NiAVObject *existing = BSUtilities_GetObjectByName(root, FixedStrings_strLimbNodeName, true, true);
  if (!existing || !existing->IsNode()) {
    void *storage = MemoryManager::Instance().Allocate(320, 16, true);
    NiNode *node = storage ? new (storage) NiNode(0) : 0;
    NiObjectNET_SetName(node, FixedStrings_strLimbNodeName);
    root->AttachChild(node, true);
  }
  return copy;
}
}   // namespace f4m_1402b0dc0

// @f4 0x1402b1bc0
// <lambda_d1aa72aabffdc859a181715d857eec83>::operator()   aiprocess.h:1380
namespace f4m_1402b1bd0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d1aa72aa_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1402b1bd0

// @f4 0x1402b1bf0
// <lambda_8c41bdda75324fe63f2fe12abbdfbe18>::operator()   aiprocess.h:1395
namespace f4m_1402b1c00 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_8c41bdda_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1402b1c00

// @f4 0x1402b1c10
// BSDismember::AttachSkinPart   bsdismember.cpp:227
namespace f4m_1402b1c20 {
class NiRTTI;
class NiCloningProcess;

extern void BSTScatterTableBase_dtor_2(void *self) throw();
extern void BSTScatterTableBase_dtor_3(void *self) throw();
extern char DAT_1436d8ca8;
extern char DAT_1436d8cac;
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
extern const NiPoint3 NiPoint3_UNIT_ALL;
struct CloneMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  CloneMap() throw() : size(0), free(0), good(0), sentinel(&DAT_1436d8ca8), entries(0) {}
  ~CloneMap() throw() { BSTScatterTableBase_dtor_3(this); }
};
struct ProcessedMap {
  unsigned pad0;
  unsigned size;
  unsigned free;
  unsigned good;
  void *sentinel;
  void *allocator;
  void *entries;
  ProcessedMap() throw()
      : size(0), free(0), good(0), sentinel(&DAT_1436d8cac), entries(0) {}
  ~ProcessedMap() throw() { BSTScatterTableBase_dtor_2(this); }
};
class NiCloningProcess {
public:
  void *pad;
  CloneMap cloneMap;
  void *pad2;
  ProcessedMap processMap;
  unsigned copyType;
  unsigned char appendChar;
  NiPoint3 scale;
  NiCloningProcess() throw() : copyType(NiObjectNET_ms_eCopyType), appendChar(NiObjectNET_ms_cAppendCharacter) {
    scale.x = NiPoint3_UNIT_ALL.x;
    scale.y = NiPoint3_UNIT_ALL.y;
    scale.z = NiPoint3_UNIT_ALL.z;
  }
};

class NiAVObject;
class NiNode;
class BSGeometry;
namespace BSSkin {
class Instance {
public:
  char pad00[0x10];
  NiAVObject **bones;   // 0x10
  unsigned boneCapacity;
  unsigned pad1c;
  unsigned boneCount;   // 0x20
  char pad24[0x48 - 0x24];
  NiNode *pRootParent;   // 0x48
  Instance *MakeClone(NiCloningProcess &arProcess) throw();
};
} // namespace BSSkin

class NiNode {
public:
  struct Methods {
    void *base[58];
    void (*attachChild)(NiNode *, BSGeometry *, bool);
  } *methods;
  void AttachChild(BSGeometry *apChild, bool abFirstAvail) throw() {
    methods->attachChild(this, apChild, abFirstAvail);
  }
};

class BSGeometry {
public:
  char pad00[0x140];
  BSSkin::Instance *spSkinInstance;   // 0x140
  void SetSkinInstance(BSSkin::Instance *apSkinInstance) throw();
};

struct AttachBone {
  NiNode *&apRoot;
  BSSkin::Instance *&pskin;
  unsigned &m;
};
extern int lambda_95892aa1_op_call(const AttachBone &arVisit, NiAVObject *const &apBone) throw();

namespace BSDismember {
// src: PC_PDB_2019 0x1402b1c20
void AttachSkinPart(BSGeometry *apGeom, NiNode *apRoot) {
  BSSkin::Instance *pskin = apGeom->spSkinInstance;
  if (pskin) {
    NiCloningProcess proc;
    pskin = pskin->MakeClone(proc);
    apGeom->SetSkinInstance(pskin);
    unsigned m = 0;
    const AttachBone visit = {apRoot, pskin, m};
    NiAVObject **begin = pskin->boneCount == 0 ? 0 : pskin->bones;
    NiAVObject **end = pskin->boneCount == 0 ? 0 : pskin->bones + pskin->boneCount;
    for (; begin != end; ++begin) {
      if (lambda_95892aa1_op_call(visit, *begin) != 1)
        break;
    }
    pskin->pRootParent = apRoot;
    apRoot->AttachChild(apGeom, true);
  }
}
}
}   // namespace f4m_1402b1c20

// @f4 0x1402b1d90
// <lambda_95892aa1f251306fd801b713dd475f20>::operator()   bsdismember.cpp:244
namespace f4m_1402b1da0 {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // +0x08
};

struct GeometryBase : NiRefObject {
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
};

struct RenderProperty {
    uint64_t unk00;
};

extern RenderProperty NiTransform_IDENTITY;

struct SegmentLookup;
struct Geometry;

struct Segment {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RenderProperty property;  // +0x40
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Geometry* replacement;    // +0x88
    uint64_t unk90;
    uint64_t unk98;
};

struct Geometry : GeometryBase, RenderProperty {
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    Segment* segments;  // +0x148

    bool BSFlattenedBoneTree_GetBoneByName(const void* key, SegmentLookup& lookup);
};

struct SegmentLookup {
    Geometry* geometry;  // +0x00
    int32_t segment;     // +0x08

    SegmentLookup() : geometry(0), segment(-1) {}
    void Release()
    {
        Geometry* current = geometry;
        if (current) {
            long remaining = _InterlockedDecrement(&current->refCount);
            if (remaining == 0)
                current->DeleteThis();
        }
    }

    RenderProperty* GetProperty() const
    {
        RenderProperty* property = &NiTransform_IDENTITY;
        if (geometry) {
            if (segment >= 0) {
                Segment& entry = geometry->segments[segment];
                if (entry.replacement)
                    property = entry.replacement;
                else
                    property = &entry.property;
            } else {
                property = geometry;
            }
        }
        return property;
    }
};

struct GeometryItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t key;  // +0x10
};

struct GeometryTable {
    uint64_t unk00;
    uint64_t unk08;
    Geometry** geometries;        // +0x10
    uint64_t unk18;
    uint64_t unk20;
    RenderProperty** properties;  // +0x28

    void Set(uint32_t index, Geometry* geometry)
    {
        geometries[index] = geometry;
        properties[index] = geometry;
    }
};

struct CollectGeometryVisitor {
    Geometry** geometry;     // +0x00
    GeometryTable** table;   // +0x08
    uint32_t* index;         // +0x10

    uint32_t lambda_95892aa1_op_call(GeometryItem* const& item);
};

uint32_t CollectGeometryVisitor::lambda_95892aa1_op_call(GeometryItem* const& item)
{
    GeometryItem* current = item;
    SegmentLookup lookup;
    if (current) {
        if ((*geometry)->BSFlattenedBoneTree_GetBoneByName(&current->key, lookup)) {
            if (lookup.segment < 0) {
                (*table)->Set(*index, lookup.geometry);
            } else {
                (*table)->Set(*index, 0);
                (*table)->properties[*index] = lookup.GetProperty();
            }
        } else {
            (*table)->Set(*index, *geometry);
        }
    } else {
        (*table)->Set(*index, *geometry);
    }
    ++*index;
    lookup.Release();
    return 1;
}
}   // namespace f4m_1402b1da0

// @f4 0x1402b1ee0
// BSDismember::AttachSkinPart   bsdismember.cpp:290
namespace f4m_1402b1ef0 {
// src: PC_PDB_2019 0x1402b1ef0
// Private layouts: the shared headers do not define these game types yet.
struct NiObject;
class NiNode;

void BSTScatterTableBase_dtor_2(void* table) throw();
void BSTScatterTableBase_dtor_3(void* table) throw();

extern uint32_t NiObjectNET_ms_eCopyType;
extern float NiPoint3_UNIT_ALL;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern uint8_t NiObjectNET_ms_cAppendCharacter;
extern char DAT_1436d8ca8;
extern char DAT_1436d8cac;

struct ScatterTableBool {
	uint32_t pad;
	uint32_t size;
	uint32_t freeCount;
	uint32_t freeIdx;
	void* sentinel;
	void* spare;
	void* entries;

	ScatterTableBool() : size(0), freeCount(0), freeIdx(0), sentinel(&DAT_1436d8cac), entries(0) {}
};

struct ScatterTableObject {
	uint32_t pad;
	uint32_t size;
	uint32_t freeCount;
	uint32_t freeIdx;
	void* sentinel;
	void* spare;
	void* entries;

	ScatterTableObject() : size(0), freeCount(0), freeIdx(0), sentinel(&DAT_1436d8ca8), entries(0) {}
};

class NiCloningProcess {
public:
	uint64_t unused;
	ScatterTableObject cloneMap;
	uint64_t unused2;
	ScatterTableBool processMap;
	uint32_t copyType;
	uint8_t characterMode;
	float scale[3];

	NiCloningProcess()
		: copyType(NiObjectNET_ms_eCopyType), characterMode(NiObjectNET_ms_cAppendCharacter) {
		scale[0] = NiPoint3_UNIT_ALL;
		scale[1] = DAT_1438487d4;
		scale[2] = DAT_1438487d8;
	}
};

class NiAVObject;

struct NiTObjectArray {
	void* vtable;
	NiAVObject** data;
	uint16_t capacity;
	uint16_t size;
	uint16_t firstEmpty;
	uint16_t growBy;
};

class BSGeometry;

class NiAVObject {
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual BSGeometry* GetAsBSGeometry() throw();
	uint64_t field08;
	uint64_t field10;
	uint64_t field18;
	uint64_t field20;
	uint64_t field28;
	uint64_t field30;
	uint64_t field38;
	uint64_t field40;
	uint64_t field48;
	uint64_t field50;
	uint64_t field58;
	uint64_t field60;
	uint64_t field68;
	uint64_t field70;
	uint64_t field78;
	uint64_t field80;
	uint64_t field88;
	uint64_t field90;
	uint64_t field98;
	uint64_t fielda0;
	uint64_t fielda8;
	uint64_t fieldb0;
	uint64_t fieldb8;
	uint64_t fieldc0;
	uint64_t fieldc8;
	uint64_t fieldd0;
	uint64_t fieldd8;
	uint64_t fielde0;
	uint64_t fielde8;
	uint64_t fieldf0;
	uint64_t fieldf8;
	uint64_t field100;
	uint64_t field108;
	uint64_t field110;
	uint64_t field118;
};

class NiNode : public NiAVObject {
public:
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void AttachChild(NiAVObject* child, bool firstAvail) throw();
	NiTObjectArray children;
};

struct BoneArray {
	NiAVObject** data;
	uint32_t capacity;
	uint32_t pad;
	uint32_t size;
	uint32_t pad2;

	NiAVObject** begin() { return data; }
	NiAVObject** end() { return data + size; }
};

class BSSkin {
public:
	class Instance;
};

class BSSkin::Instance {
public:
	uint64_t field00;
	uint64_t field08;
	BoneArray bones;
	uint64_t field28;
	uint64_t field30;
	uint64_t field38;
	uint64_t field40;
	NiNode* rootParent;

	BSSkin::Instance* MakeClone(NiCloningProcess& process) throw();
};

class BSGeometry : public NiAVObject {
public:
	uint64_t geomField120;
	uint64_t geomField128;
	uint64_t geomField130;
	uint64_t geomField138;
	BSSkin::Instance* skinInstance;

	void SetSkinInstance(BSSkin::Instance* skin) throw();
};

int lambda_95892aa1_op_call(void* closure, NiAVObject** bone) throw();

struct AttachClosure {
	NiNode** parent;
	BSSkin::Instance** skin;
	int* counter;
};

inline NiAVObject** FindFirstFailure(NiAVObject** first, NiAVObject** last, AttachClosure& closure) {
	for (; first != last; ++first) {
		if (lambda_95892aa1_op_call(&closure, first) != 1)
			break;
	}
	return first;
}

// src: PC_PDB_2019 0x1402b1ef0
void AttachSkinPart(NiNode* apSource, NiNode* apParent) {
	for (unsigned int i = 0; i < apSource->children.size; i++) {
		NiAVObject* child = apSource->children.data[i];
		if (!child)
			continue;
		BSGeometry* geom = child->GetAsBSGeometry();
		if (!geom)
			continue;
		BSSkin::Instance* skin = geom->skinInstance;
		NiNode* parent = apParent;
		if (!skin)
			continue;
		NiCloningProcess process;
		skin = skin->MakeClone(process);
		geom->SetSkinInstance(skin);
		int counter = 0;
		AttachClosure closure = { &parent, &skin, &counter };
		NiAVObject** first = 0;
		NiAVObject** last;
		if (skin->bones.size)
			first = skin->bones.begin();
		if (!skin->bones.size)
			last = 0;
		else
			last = skin->bones.end();
		FindFirstFailure(first, last, closure);
		skin->rootParent = parent;
		parent->AttachChild(geom, true);
		BSTScatterTableBase_dtor_2(&process.processMap);
		BSTScatterTableBase_dtor_3(&process.cloneMap);
	}
}
}   // namespace f4m_1402b1ef0

// @f4 0x1402b2260
// BSDismember::Dismember   bsdismember.cpp:337
namespace f4m_1402b2270 {
struct ByteOptionCapture {
  void *context;
  uint8_t *option;
  void *key;
};
extern void BSVisit_TraverseScenegraphGeometries_6(void *owner, ByteOptionCapture *capture);
// src: reasoned callback dispatch capturing a byte option by reference.
void VisitWithByteOption(void *owner, void *context, void *key, uint8_t option) {
  if (owner) {
    ByteOptionCapture capture = {context, &option, key};
    BSVisit_TraverseScenegraphGeometries_6(owner, &capture);
  }
}
}   // namespace f4m_1402b2270

// @f4 0x1402b22c0
// <lambda_d67a0c70e8ba6781a77f578688013da6>::operator()   bsdismember.cpp:341
namespace f4m_1402b22d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x138];
    Object3* m138; // +0x138
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSLightingShaderProperty_ms_RTTI[];
extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];
extern unsigned char BSShaderMaterialExtraData_TagS[];
void* NiObjectNET_GetOrCreateExtraData(void*, void*, void*);
void* NiObjectNET_GetOrCreateExtraData_2(void*, void*, void*);
void* BSDismember_BSShaderDismembermentExtraData_AddHitData(void*, void*);

int lambda_d67a0c70_op_call(Object* apArg1, Object2* apArg2)
{
    __int64 tmp;
    StackObj20 tmp2;
    void* result = NiObjectNET_GetOrCreateExtraData_2(apArg2, BSDismember_BSShaderDismembermentExtraData_sTag, &tmp);
    BSDismember_BSShaderDismembermentExtraData_AddHitData(result, apArg1->m0);
    void* value6 = apArg2->m138;
    if (apArg2->m138 != 0)
    {
        void* value3 = apArg2->m138;
        void* result3 = apArg2->m138->vf2();
        if (result3 == BSLightingShaderProperty_ms_RTTI)
        {
            tmp2.m0 = apArg1->m8;
            tmp2.m8 = apArg1->m10;
            NiObjectNET_GetOrCreateExtraData(value3, BSShaderMaterialExtraData_TagS, &tmp2);
        }
        value6 = value3;
    }
    return 0;
}
}   // namespace f4m_1402b22d0

// @f4 0x1402b2370
// <lambda_d9a627090533b6b215a545fe594d913f>::operator()   bsdismember.cpp:350
namespace f4m_1402b2380 {
struct FUN_1402b2380_Material;

struct FUN_1402b2380_ExtraData {
    void** vtable;
    uint8_t base[0x10];
    FUN_1402b2380_Material* material;
};

struct FUN_1402b2380_Source {
    uint8_t flag;
};

struct FUN_1402b2380_Owner {
    FUN_1402b2380_Source* source;
    uint8_t* data;
};

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
FUN_1402b2380_Material* BSLightingShaderMaterialDismemberment_ctor(void* memory);
void BSLightingShaderMaterialBase_LoadTextureSet(FUN_1402b2380_Material* material, int first, void* value, int second);
FUN_1402b2380_ExtraData* NiExtraData_ctor(void* memory);
void NiExtraData_SetName(FUN_1402b2380_ExtraData* extra, void* name);

extern void* DAT_142c6afd8[];
extern void* BSShaderMaterialExtraData_TagS;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Builds a shader material from the owner's data and wraps it in a material extra-data object.
FUN_1402b2380_ExtraData* lambda_d9a62709_op_call(FUN_1402b2380_Owner* owner)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xc8, 0, 0);
    FUN_1402b2380_Material* material = memory ? BSLightingShaderMaterialDismemberment_ctor(memory) : 0;
    uint8_t* data = owner->data;
    if (owner->source->flag) {
        data += 0x60;
    } else {
        data += 0x58;
    }
    BSLightingShaderMaterialBase_LoadTextureSet(material, 0, *(void**)data, 0);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_1402b2380_ExtraData* extra = (FUN_1402b2380_ExtraData*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    if (extra) {
        NiExtraData_ctor(extra);
        extra->vtable = DAT_142c6afd8;
        extra->material = material;
        NiExtraData_SetName(extra, &BSShaderMaterialExtraData_TagS);
        return extra;
    }
    return 0;
}
}   // namespace f4m_1402b2380

// @f4 0x1402b2490
// <lambda_ba8e1b116edc8d46e41cf1772067fdd2>::operator()   bsdismember.cpp:401
namespace f4m_1402b24a0 {
extern "C" bool BSDismember_FindRootFunctor_DoFind(void* a, void* b);

struct Vtbl_1402b24a0 {
    uint8_t unk00[0x20];
    void* (__fastcall* fn20)(void* self);
};

struct Obj_1402b24a0 {
    Vtbl_1402b24a0* vtable;
};

struct Holder_1402b24a0 {
    void* ptr;
    int* counter;
};

extern "C" int lambda_ba8e1b11_op_call(Holder_1402b24a0* self, Obj_1402b24a0* obj)
{
    void* result = obj->vtable->fn20(obj);
    if (result != nullptr) {
        if (BSDismember_FindRootFunctor_DoFind(self->ptr, result)) {
            ++*self->counter;
        }
    }
    return 1;
}
}   // namespace f4m_1402b24a0

// @f4 0x1402b25c0
// `anonymous namespace'::RemoveCollisionFromChildren   bsdismember.cpp:739
namespace f4m_1402b25d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class NiNode;
class NiCollisionObject;
class NiExtraData;
class NiTimeController;
class TESObjectREFR;
class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkIWorldStepListener;

// src: RTTI
class hknpBSWorld
{
public:
    void hknpBSWorld_markForWrite();
    void hknpBSWorld_unmarkForWrite();
    void hknpBSWorld_unmarkForRead();
};

// src: RTTI and modding community
// src: modding community
class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

// src: modding community
class NiMatrix3
{
public:
    __declspec(align(16)) NiPoint3 m_kRow0;
    __declspec(align(16)) NiPoint3 m_kRow1;
    __declspec(align(16)) NiPoint3 m_kRow2;
};

// src: modding community
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: modding community
class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: RTTI and modding community
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer&);
    ~NiPointer();

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

private:
    T* m_pObject;
};

// src: modding community
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uiFlags;
    TESObjectREFR* m_pUserData;
    float m_fFadeAmount;
    uint32_t m_uiLastUpdatedFrameCounter;
};

// src: RTTI and modding community
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    // src: reasoned name for checked slot access
    bool TryGetAt(unsigned int index, const T*& slot) const
    {
        if (index < m_usSize)
        {
            slot = &m_pBase[index];
            return true;
        }
        return false;
    }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// src: PC_PDB_2019 0x1402b25d0
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: modding community
class BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t lockValue;
};

// src: PC_PDB_2019 0x1402b25d0
class bhkWorld : public NiObject
{
public:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    struct
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

// src: reasoned from the collision traversal and its enable flag
struct CollisionEnabledVisitor
{
    bool enabled;
};

void BSVisit_TraverseScenegraphNPCollision_2(NiAVObject* root, const CollisionEnabledVisitor& visitor) throw();

// src: PC_PDB_2019 0x141d8bcd0
namespace bhkUtilFunctions
{
bool RemovePhysicsSubSystemFromWorld(NiAVObject& object);
}

// src: modding community
namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO = 0,
};
}

// Set when the current thread can skip marking the physics world.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// src: PC_PDB_2019 0x140064d40
class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        READ,
        WRITE,
        ALREADY_MARKED,
    };

    bhkAutoWorldMark(const bhkWorld* world, MarkType markType) : m_world(nullptr), m_markType(markType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            m_world = world ? world->spWorldNP.val() : nullptr;
            if (world && m_world)
            {
                m_world->hknpBSWorld_markForWrite();
            }
        }
        else
        {
            m_markType = ALREADY_MARKED;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (hknpBSWorld* world = m_world)
        {
            if (m_markType == READ)
                world->hknpBSWorld_unmarkForRead();
            else
                world->hknpBSWorld_unmarkForWrite();
        }
    }

private:
    hknpBSWorld* m_world;
    MarkType m_markType;
};

namespace
{
// src: PC_PDB_2019 0x1402b25d0
bool RemoveCollisionFromChildren_1402b25d0(const bhkWorld* apWorld, NiNode& arParent, BGSBodyPartDefs::LIMB_ENUM aeLimb)
{
    bool removed = false;
    if (aeLimb != BGSBodyPartDefs::LIMB_TORSO)
    {
        const auto& children = arParent.m_kChildren;
        const NiPointer<NiAVObject>* slot;
        for (unsigned int index = 0; children.TryGetAt(index, slot); ++index)
        {
            const NiPointer<NiAVObject>& child = *slot;
            if (child && child->m_spCollisionObject)
            {
                bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(*child);
                removed = true;
            }
        }

        bhkAutoWorldMark mark(apWorld, bhkAutoWorldMark::WRITE);
        BSVisit_TraverseScenegraphNPCollision_2(&arParent, CollisionEnabledVisitor());
    }
    return removed;
}
}
}   // namespace f4m_1402b25d0

// @f4 0x1402b26c0
// <lambda_ccbfbb41d28ef79f0ca1f00730cf8188>::operator()   bsdismember.cpp:747
namespace f4m_1402b26d0 {
extern "C" {
    void bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(void* param);
}

struct TargetObject {
    void* vtable;
    uint8_t unk_field_08[248];
    uint64_t unk_field_100;
};

struct FlaggedObject {
    void* vtable;
    uint8_t unk_field_08[8];
    uint8_t flag_10;
};

int32_t lambda_ccbfbb41_op_call(FlaggedObject* self, TargetObject* target) {
    if (target->unk_field_100 != 0) {
        bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(target);
        uint8_t* vtable_ptr = (uint8_t*)self->vtable;
        vtable_ptr[0] = 1;
    }
    return 1;
}
}   // namespace f4m_1402b26d0

// @f4 0x1402b2700
// <lambda_96b1420aa18b3190d18505acb7f0680e>::operator()   bsdismember.cpp:762
namespace f4m_1402b2710 {
uint64_t bhkNPCollisionObject_HasInstance(uint64_t);
uint64_t bhkNPCollisionObject_GetCollisionFilterInfo(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback1402b2710_39)(uint64_t, uint32_t);

uint32_t lambda_96b1420a_op_call(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    if (!(arg2 == 0)) {
        const uint64_t callResult171 = bhkNPCollisionObject_HasInstance(arg2);
        if (!(static_cast<uint8_t>(callResult171) == 0)) {
            bhkNPCollisionObject_GetCollisionFilterInfo(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
            const uint32_t value391 = outputValue1;
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg2);
            outputValue1 = (value391 | (1u << 14));
            (*reinterpret_cast<const MemberCallback1402b2710_39*>(value431 + 0x180))(arg2, (value391 | (1u << 14)));
        }
    }
    return 0;
}
}   // namespace f4m_1402b2710

// @f4 0x1402b2750
// <lambda_96b1420aa18b3190d18505acb7f0680e>::<helper_func_cdecl>   bsdismember.cpp:770
namespace f4m_1402b2760 {
struct TargetObject;

struct TargetVTable {
    char pad[0x180];
    void (*applyFlags)(TargetObject* obj, uint32_t flags);
};

struct TargetObject {
    TargetVTable* vtable;
};

extern "C" bool bhkNPCollisionObject_HasInstance(TargetObject* obj);
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(TargetObject* obj, uint32_t* out);

int lambda_96b1420a(TargetObject* obj) {
    if (!obj) return 0;
    if (!bhkNPCollisionObject_HasInstance(obj)) return 0;
    uint32_t flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(obj, &flags);
    flags |= (1u << 14);
    obj->vtable->applyFlags(obj, flags);
    return 0;
}
}   // namespace f4m_1402b2760

// @f4 0x1402b2c40
// <lambda_452de65a62ce5b93e78b4dd5f0b60022>::operator()   bsdismember.cpp:1026
namespace f4m_1402b2c50 {
namespace BSVisit
{
// src: PC_PDB_2019 (BSVisit::BSVisitControl)
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1
};
}

// fBS2HkScaleSC: the game-to-Havok length scale (the shared map names it only by address)
extern const float fBS2HkScaleSC_f;

// src: PC_PDB_2019 (bhkNPCollisionObject; the two setters used here)
class bhkNPCollisionObject
{
public:
    bool SetTransform(const hkTransformf& arTransform);
    bool SetVelocity(const hkVector4f& arLinVel, const hkVector4f& arAngVel);
};

// src: reasoned layout (one dismembered piece's saved state, 0x38 bytes: position, rotation as w x y z, velocities)
struct DismemberPieceState
{
    float fPosition[3];        // 0x00
    float fRotationW;          // 0x0c
    float fRotation[3];        // 0x10
    float fLinVel[3];          // 0x1c
    float fAngVel[3];          // 0x28
    unsigned short usPad34;    // 0x34
    bool bHasVelocity;         // 0x36
};

// src: reasoned layout (the object arena's blocks of 16 entries, then the next block)
struct DismemberPieceBlock
{
    DismemberPieceState kEntries[16];
    DismemberPieceState* pNext;
};

struct DismemberPieceIterator
{
    DismemberPieceState* pCurrent;
    DismemberPieceBlock* pBlock;

    DismemberPieceIterator& operator++()
    {
        ++pCurrent;
        if (pCurrent >= pBlock->kEntries + 16) {
            DismemberPieceState* pNext = pBlock->pNext;
            pBlock = reinterpret_cast<DismemberPieceBlock*>(pNext);
            if (pNext)
                pCurrent = pNext;
        }
        return *this;
    }
};

struct DismemberPieceArena
{
    uint64_t uiPad00;
    uint64_t uiPad08;
    DismemberPieceBlock* pBlock;   // 0x10
    uint64_t uiPad18;
    DismemberPieceState* pEnd;     // 0x20

    DismemberPieceState* end() const
    {
        DismemberPieceState* pResult = pEnd;
        if (pBlock && pResult >= pBlock->kEntries + 16) {
            DismemberPieceState* pNext = pBlock->pNext;
            if (pNext)
                pResult = pNext;
        }
        return pResult;
    }
};

// The functor BSDismember hands each piece's collision object to (captures by reference).
// src: PC_PDB_2019 (<lambda_452de65a62ce5b93e78b4dd5f0b60022>)
struct lambda_452de65a62ce5b93e78b4dd5f0b60022
{
    DismemberPieceIterator* pIter;
    bool* pbSet;
    DismemberPieceArena* pArena;

    // The lambda's operator(); its name cannot be spelled.
    BSVisit::BSVisitControl lambda_452de65a_op_call(bhkNPCollisionObject* apColObj) const;
};

// src: PC_PDB_2019 0x1402b2c50
BSVisit::BSVisitControl lambda_452de65a62ce5b93e78b4dd5f0b60022::lambda_452de65a_op_call(bhkNPCollisionObject* apColObj) const
{
    const DismemberPieceState* pState = pIter->pCurrent;
    hkQuaternionf bodyRot;
    bodyRot.m_vec(0) = pState->fRotation[0];
    bodyRot.m_vec(1) = pState->fRotation[1];
    bodyRot.m_vec(2) = pState->fRotation[2];
    bodyRot.m_vec(3) = pState->fRotationW;
    bodyRot.normalize();

    pState = pIter->pCurrent;
    hkVector4f bodyPos;
    bodyPos(0) = fBS2HkScaleSC_f * pState->fPosition[0];
    bodyPos(1) = fBS2HkScaleSC_f * pState->fPosition[1];
    bodyPos(2) = fBS2HkScaleSC_f * pState->fPosition[2];
    bodyPos(3) = 0.0f;
    hkTransformf transf;
    transf.setTranslation(bodyPos);
    transf.setRotation(bodyRot);
    apColObj->SetTransform(transf);

    hkVector4f linVel = hkVector4f::getZero();
    hkVector4f angVel = hkVector4f::getZero();
    pState = pIter->pCurrent;
    if (pState->bHasVelocity) {
        linVel(0) = fBS2HkScaleSC_f * pState->fLinVel[0];
        linVel(1) = fBS2HkScaleSC_f * pState->fLinVel[1];
        linVel(2) = fBS2HkScaleSC_f * pState->fLinVel[2];
        linVel(3) = 0.0f;
        pState = pIter->pCurrent;
        angVel(0) = fBS2HkScaleSC_f * pState->fAngVel[0];
        angVel(1) = fBS2HkScaleSC_f * pState->fAngVel[1];
        angVel(2) = fBS2HkScaleSC_f * pState->fAngVel[2];
        angVel(3) = 0.0f;
    }
    apColObj->SetVelocity(linVel, angVel);

    *pbSet = true;
    ++*pIter;
    // Stop once every piece has had its state applied.
    return pIter->pCurrent == pArena->end() ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace f4m_1402b2c50

// @f4 0x1402b2e30
// `anonymous namespace'::FinalizeDismembermentForActor   bsdismember.cpp:1065
namespace f4m_1402b2e40 {
// src: reasoned from the reference bookkeeping at 0x20/0x28 shared with the other reference helpers.
struct HandleRefObject
{
    virtual void unk000();
    virtual void DeleteThis();

    long refCount;             // 0x08
};

// src: reasoned; the reference object the handle lookup returns.
struct Reference
{
    char unk00[0x20];
    HandleRefObject handleRef; // 0x20
};

// src: reasoned; one entry of the visited list, its visit virtual is at vtable +0x168.
struct Visited
{
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void Visit(void* argument);   // 0x168
};

// src: reasoned; 16 visited entries per block, the next block follows them.
struct VisitedBlock
{
    Visited* entries[16];      // 0x00
    VisitedBlock* next;        // 0x80
};

// src: reasoned; a block chain with a running cursor and the number of entries left to visit.
struct VisitedList
{
    VisitedBlock* firstBlock;  // 0x00
    char unk08[0x20];
    Visited** cursor;          // 0x28
    uint32_t count;            // 0x30
};

// src: reasoned; the list of references to notify, its count at 0x30.
struct ReferenceList
{
    void* unk00;               // 0x00
    char unk08[0x08];
    void* unk10;               // 0x10
    char unk18[0x08];
    void* unk20;               // 0x20
    void* unk28;               // 0x28
    uint32_t count;            // 0x30
};

// src: reasoned; the object that owns both lists.
struct VisitOwner
{
    char unk00[0x38];
    VisitedList visited;       // 0x38
    ReferenceList references;  // 0x70
};

void BSTObjectArena_ForEach(VisitedList* list, uint32_t** handle);
void ApplyCachedHavokPhysicsLoadData(Reference* reference, ReferenceList* list);
bool BSPointerHandleManagerInterface_GetSmartPointer_2(uint32_t* handle, Reference** reference);

void FinalizeDismembermentForActor_f(uint32_t* handle, VisitOwner* owner)
{
    if (owner == 0)
        return;

    uint32_t* visitHandle = handle;
    BSTObjectArena_ForEach(reinterpret_cast<VisitedList*>(owner), &visitHandle);

    VisitedBlock* block = owner->visited.firstBlock;
    uint32_t remaining = owner->visited.count;
    Visited** cursor = owner->visited.cursor;
    Visited** blockEnd = block->entries + 16;
    while (remaining != 0) {
        Visited* visited = *cursor;
        remaining--;
        visited->Visit(0);
        cursor++;
        if (cursor >= blockEnd) {
            block = block->next;
            if (block != 0) {
                cursor = block->entries;
                blockEnd = block->entries + 16;
            }
        }
    }

    if (owner->references.count != 0) {
        Reference* reference = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_2(handle, &reference);
        Reference* found = reference;
        if (found != 0) {
            ApplyCachedHavokPhysicsLoadData(found, &owner->references);
            HandleRefObject* object = &found->handleRef;
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace f4m_1402b2e40

// @f4 0x1402b2f50
// <lambda_e8687ea8cf1870d02bbbe097213a77b9>::operator()   bsdismember.cpp:1069
namespace f4m_1402b2f60 {
class TESObjectREFR;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    unsigned int m_handle;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    H m_handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

struct DetachObj
{
    void* m_pSceneGraph;   // 0x00
    bool m_bFlag;          // 0x08
};

class Lambda
{
public:
    unsigned int* m_pHandle;   // 0x00
    int operator()(DetachObj& aDetachObj) const;
};

extern "C" void BSVisit_TraverseScenegraphGeometries_7(void* sceneGraph, void* lambda);
extern "C" void TaskQueueInterface_QueueBiped3DDetach(void* queue, const RefHandle* handle, void* obj, bool flag);
extern "C" void* TaskQueueInterface_pInstance;

int Lambda::operator()(DetachObj& aDetachObj) const
{
    {
        bool flag;
        memset(&flag, 0, sizeof(flag));
        BSVisit_TraverseScenegraphGeometries_7(aDetachObj.m_pSceneGraph, &flag);
    }
    {
        RefHandle handle;
        handle.m_handle.m_handle = *m_pHandle;
        TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &handle, aDetachObj.m_pSceneGraph, aDetachObj.m_bFlag);
    }
    return 1;
}
}   // namespace f4m_1402b2f60

// @f4 0x1402b2fb0
// <lambda_ba99fd581342572609ac87eba2d1b184>::operator()   bsdismember.cpp:1091
namespace f4m_1402b2fc0 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned int);
};



unsigned int lambda_ba99fd58_op_call(void*, Arg1* apArg1)
{
	apArg1->V45(0);
	return 1;
}
}   // namespace f4m_1402b2fc0

// @f4 0x1402b2fe0
// <lambda_ba99fd581342572609ac87eba2d1b184>::<helper_func_cdecl>   bsdismember.cpp:1094
namespace f4m_1402b2ff0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned int);
};



unsigned int lambda_ba99fd58(Object* apThis)
{
	apThis->V45(0);
	return 1;
}
}   // namespace f4m_1402b2ff0

// @f4 0x1402b3010
// <lambda_a2c6cc6ddfa0aef14a4c85d9d3bee481>::operator()   bsdismember.cpp:1072
namespace f4m_1402b3020 {
void* NiObjectNET_GetExtraData(void* object, const void* typeInfo);
void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(void* owner, uint32_t index);
extern uint8_t BSDismembermentExtraData_sTag;

int lambda_a2c6cc6d_op_call(void* unused, void* object)
{
    void* owner = 0;
    if (object != 0) {
        owner = NiObjectNET_GetExtraData(object, &BSDismembermentExtraData_sTag);
        if (owner != 0) {
            for (uint32_t i = 0; i < 16; i++) {
                BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(owner, i);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1402b3020

// @f4 0x1402b3080
// <lambda_a2c6cc6ddfa0aef14a4c85d9d3bee481>::<helper_func_cdecl>   bsdismember.cpp:1072
namespace f4m_1402b3090 {
struct ExtraKey;
extern ExtraKey BSDismembermentExtraData_sTag;

struct ExtraBlock;
ExtraBlock* NiObjectNET_GetExtraData(void* object, const ExtraKey* key);
void BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(ExtraBlock* block, uint32_t slot);

// Resets all 16 slots of the object's extra block, if it has one.
uint32_t lambda_a2c6cc6d(void* object) {
    if (object) {
        ExtraBlock* block = NiObjectNET_GetExtraData(object, &BSDismembermentExtraData_sTag);
        if (block) {
            for (uint32_t i = 0; i < 16; ++i) {
                BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(block, i);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1402b3090

// @f4 0x1402b3110
// <lambda_2c9595df1ee964b8f64a2b8f6e62b306>::operator()   bsdismember.cpp:1185
namespace f4m_1402b3120 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Object_1402b3120;
void FinalizeDismembermentForActor_f(uint32_t* key, Object_1402b3120* object);
void FinalizeDismembermentData_dtor(Object_1402b3120* object);

struct Object_1402b3120
{
    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }
};

int lambda_2c9595df_op_call(void* unused, uint32_t* key, Object_1402b3120* object)
{
    uint32_t copy = *key;
    FinalizeDismembermentForActor_f(&copy, object);
    if (object)
    {
        FinalizeDismembermentData_dtor(object);
        Object_1402b3120::operator delete(object);
    }
    return true;
}
}   // namespace f4m_1402b3120

// @f4 0x1402b3190
// <lambda_c90618e4b80914671ef5f5fa35f54d2d>::operator()   bsdismember.cpp:1210
namespace f4m_1402b31a0 {
uint64_t BSGraphics_Renderer_IsBufferWritePending(uint64_t, uint64_t);

extern unsigned char BSGraphics_gRenderer[];

bool lambda_c90618e4_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
    const uint64_t callResult1 = BSGraphics_Renderer_IsBufferWritePending(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value3) = static_cast<uint32_t>(static_cast<uint8_t>(callResult1));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5);
    return value6 == 0;
}
}   // namespace f4m_1402b31a0

// @f4 0x1402b31f0
// <lambda_ec2ceb6391c7248898396184d2381c55>::operator()   bsdismember.cpp:1308
namespace f4m_1402b3200 {
extern "C" void* NiObjectNET_GetExtraData(void* self, void* key);
extern "C" void* BSDismembermentLimbExtraData_sTag;

struct Cls_1402b3200 {
    void** unk00;
    uint8_t* unk08;
};

struct Inner_1402b3200 {
    uint8_t unk00[0x8c];
    uint32_t unk8c;
};

struct Found_1402b3200 {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

struct RefCounted_1402b3200 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_ec2ceb63_op_call(Cls_1402b3200* self, void* obj)
{
    void* found = NiObjectNET_GetExtraData(obj, &BSDismembermentLimbExtraData_sTag);
    if (found != nullptr) {
        Inner_1402b3200* inner = reinterpret_cast<Inner_1402b3200*>(self->unk08);
        if (reinterpret_cast<Found_1402b3200*>(found)->unk18 == inner->unk8c) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            void* newPtr = reinterpret_cast<void*(*)(void*)>(vtbl[4])(obj);
            void** slot = self->unk00;
            void* oldPtr = *slot;
            if (oldPtr != newPtr) {
                if (newPtr != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted_1402b3200*>(newPtr)->refCount);
                }
                *slot = newPtr;
                if (oldPtr != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1402b3200*>(oldPtr)->refCount) == 0) {
                        void** vtbl2 = *reinterpret_cast<void***>(oldPtr);
                        reinterpret_cast<void(*)(void*)>(vtbl2[1])(oldPtr);
                    }
                }
            }
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1402b3200

// @f4 0x1402b3280
// <lambda_1d4dc5389db127d55c6295df1cafb2e5>::operator()   bsdismember.cpp:1401
namespace f4m_1402b3290 {
extern "C" void BSDismember_DismemberCSData_ClearBuffers(void* self);
extern "C" void BSDismember_DismemberCSData_DeleteBuffers(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1402b3290 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1402b3290 {
    uint8_t unk00[0x1f0];
    void* unk_1f0;
};

extern "C" int lambda_1d4dc538_op_call(void* self, Cls_1402b3290* obj)
{
    BSDismember_DismemberCSData_ClearBuffers(obj);
    BSDismember_DismemberCSData_DeleteBuffers(obj);

    void* p = obj->unk_1f0;
    if (p != nullptr) {
        obj->unk_1f0 = nullptr;
        RefCounted_1402b3290* rc = reinterpret_cast<RefCounted_1402b3290*>(reinterpret_cast<uint8_t*>(p) + 0x0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(p);
        }
    }

    void* q = obj->unk_1f0;
    if (q != nullptr) {
        RefCounted_1402b3290* rc = reinterpret_cast<RefCounted_1402b3290*>(reinterpret_cast<uint8_t*>(q) + 0x0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(q);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(q);
        }
    }

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
    return 1;
}
}   // namespace f4m_1402b3290

// @f4 0x1402b3350
// <lambda_c4d368fb115d43ec64084b4c0a1b94d3>::operator()   bsdismember.cpp:1432
namespace f4m_1402b3360 {
// addr: 0x1402b3360
// src: reasoned; PC_PDB_2019 0x1402b3360 (lambda operator() in BSDismember, param apGeoemtry)
struct Item_1402b3360;
struct Inner_1402b3360
{
    void* cap;
};
extern "C" int lambda_b5afb8ab_op_call(Inner_1402b3360* self, Item_1402b3360** apItem);
struct ItemArray_1402b3360
{
    uint8_t pad[0x10];
    Item_1402b3360** data;
    uint8_t pad2[8];
    uint32_t count;
};
struct Geometry_1402b3360
{
    uint8_t pad[0x140];
    ItemArray_1402b3360* skin;
};
struct Outer_1402b3360
{
    void* cap;
};
int lambda_c4d368fb_op_call(Outer_1402b3360* self, Geometry_1402b3360* apGeoemtry)
{
    ItemArray_1402b3360* skin = apGeoemtry->skin;
    if (skin) {
        Inner_1402b3360 fn = { self->cap };
        Item_1402b3360** it = skin->count == 0 ? 0 : skin->data;
        Item_1402b3360** e = skin->count == 0 ? 0 : skin->data + skin->count;
        for (; it != e; ++it) {
            if (lambda_b5afb8ab_op_call(&fn, it) != 1)
                break;
        }
    }
    return 0;
}
}   // namespace f4m_1402b3360

// @f4 0x1402b33e0
// <lambda_ecf340ccc69c197d70231ecf8f46f706>::operator()   bsdismember.cpp:1449
namespace f4m_1402b33f0 {
// addr: 0x1402b3360
// src: reasoned; PC_PDB_2019 0x1402b3360 (lambda operator() in BSDismember, param apGeoemtry)
struct Item_1402b3360;
struct Inner_1402b3360
{
    void* cap;
};
extern "C" int lambda_da660c44_op_call(Inner_1402b3360* self, Item_1402b3360** apItem);
struct ItemArray_1402b3360
{
    uint8_t pad[0x10];
    Item_1402b3360** data;
    uint8_t pad2[8];
    uint32_t count;
};
struct Geometry_1402b3360
{
    uint8_t pad[0x140];
    ItemArray_1402b3360* skin;
};
struct Outer_1402b3360
{
    void* cap;
};
int lambda_ecf340cc_op_call(Outer_1402b3360* self, Geometry_1402b3360* apGeoemtry)
{
    ItemArray_1402b3360* skin = apGeoemtry->skin;
    if (skin) {
        Inner_1402b3360 fn = { self->cap };
        Item_1402b3360** it = skin->count == 0 ? 0 : skin->data;
        Item_1402b3360** e = skin->count == 0 ? 0 : skin->data + skin->count;
        for (; it != e; ++it) {
            if (lambda_da660c44_op_call(&fn, it) != 1)
                break;
        }
    }
    return 0;
}
}   // namespace f4m_1402b33f0

// @f4 0x1402b3480
// <lambda_d62e5c9d84baf54e733222dd13df1e07>::operator()   bsdismember.cpp:1486
namespace f4m_1402b3490 {
struct SceneObject;
struct SceneAttachment;
struct AttachmentEntry;
struct AttachmentValue;
struct ObjectUpdate;

struct AttachmentList
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    AttachmentEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

struct FixedString
{
    const char* text;
};

extern FixedString BSDismember_BSShaderDismembermentExtraData_sTag;

AttachmentList* NiObjectNET_GetExtraData(SceneObject* object, const FixedString& name);
void BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(AttachmentList* list, uint32_t index, AttachmentValue* value);
void BSDismember_AttachSkinPart(SceneObject* object, ObjectUpdate* update);

struct ObjectAttachmentVisitor
{
    AttachmentValue* const* value;
    ObjectUpdate* const* update;

    uint32_t lambda_d62e5c9d_op_call(SceneObject* object) const;
};

uint32_t ObjectAttachmentVisitor::lambda_d62e5c9d_op_call(SceneObject* object) const
{
    AttachmentList* attachments = NiObjectNET_GetExtraData(object, BSDismember_BSShaderDismembermentExtraData_sTag);
    if (attachments && attachments->count > 0)
    {
        BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(attachments, 0, *value);
    }

    BSDismember_AttachSkinPart(object, *update);
    return 0;
}
}   // namespace f4m_1402b3490

// @f4 0x1402b3500
// <lambda_4d6011aee5b7270193f9271f4ea4517b>::operator()   bsdismember.cpp:1498
namespace f4m_1402b3510 {
// One geometry of a dismemberment pass together with the skin part it belongs to.
// src: reasoned
struct DismemberGeometryPair {
    void* geometry;  // 0
    void* skinPart;  // 8
};

// BSDismember::BSShaderDismembermentExtraData: the hit blades of a severed shape.
// src: PDB 1.10.155
struct BSShaderDismembermentExtraData : NiExtraData {
    void* kHitData;             // 0x18, heap block
    uint32_t kHitDataCapacity;  // 0x20
    uint32_t pad24;             // 0x24
    uint32_t kHitDataSize;      // 0x28
    bool bSeveredLimb;          // 0x2C
};

extern const unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];

void* NiObjectNET_GetExtraData(void* object, const void* tag);
void BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(void* extraData, uint32_t index, void* bone);
void BSDismember_AttachSkinPart(void* geometry, void* skinPart);

int lambda_4d6011ae_op_call(DismemberGeometryPair* pair, void* shape)
{
    BSShaderDismembermentExtraData* extraData =
        (BSShaderDismembermentExtraData*)NiObjectNET_GetExtraData(shape, BSDismember_BSShaderDismembermentExtraData_sTag);
    if (extraData != nullptr && extraData->kHitDataSize > 0)
        BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(extraData, 0, *(void**)pair->geometry);
    BSDismember_AttachSkinPart(shape, *(void**)pair->skinPart);
    return 0;
}
}   // namespace f4m_1402b3510

// @f4 0x1402b3570
// <lambda_b5afb8abed292ee8533b4ddfcf1572ff>::operator()   bsdismember.cpp:1437
namespace f4m_1402b3580 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
};

struct Object2
{
    Object4* m0;
    int lambda_b5afb8ab_op_call(Object* apArg2);
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    int32_t m8;
    int mc;
    void* m10;
    Object5* m18;
};

struct Object5
{
    uint8_t pad0[0x30];
    void* __restrict m30;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object7
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
    uint8_t pad40[0x28];
    int m68;
};

struct StackObj90
{
    int m0;
};

struct StackObj50
{
    void* m0;
    int m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTBTreePolicy_InsertEntry(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
void BSFixedString_ctor(void*, void*);
void BSFixedString_ctor_2(void*, void*);
void BSFixedString_dtor(void*);

int Object2::lambda_b5afb8ab_op_call(Object* apArg2)
{
    Object3* value = apArg2->m0;
    if (0 != value)
    {
        int tmp = 0;
        char tmp3;
        StackObj40 tmp2;
        StackObj90 tmp4;
        StackObj50 tmp5;
        Object4* value2 = this->m0;
        unsigned char* value3 = 0x10 + (unsigned char*)value;
        if (value2->m10 == 0)
        {
            Object6* value6;
            if (value2->m18 != nullptr)
            {
                void* value4;
                value4 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value6 = (Object6*)value4;
            }
            else
            {
                void* __restrict result = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value6 = (Object6*)result;
            }
            (&value6->m68)[0] = 0;
            (&value2->m10)[0] = value6;
            (&value6->m30)[0] = 0;
        }
        BSFixedString_ctor(&tmp2, 0);
        void* value8;
        value8 = value2->m10;
        tmp5.m0 = &tmp3;
        (&tmp2.m8)[0] = 0;
        tmp4.m0 = 0;
        tmp5.m8 = 1;
        BSTBTreePolicy_InsertEntry(value2, value8, &tmp4, &tmp2, value3, &tmp, &tmp5, 0x1);
        if (0 != (&tmp4.m0)[0])
        {
            Object7* value14;
            if (value2->m18 != 0)
            {
                void* value10 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value14 = (Object7*)value10;
            }
            else
            {
                void* result4 = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value14 = (Object7*)result4;
            }
            (&value14->m68)[0] = 1;
            (&value14->m30)[0] = value8;
            BSFixedString_ctor_2(value14, &tmp2);
            (&value14->m38)[0] = tmp2.m8;
            (&value2->m10)[0] = value14;
        }
        auto t1 = tmp5.m8;
        (&value2->m8)[0] += ((t1));
        BSFixedString_dtor(&tmp2);
    }
    return 1u;
}
}   // namespace f4m_1402b3580

// @f4 0x1402b36e0
// <lambda_da660c441a4d75679c0a5b2f1448d46c>::operator()   bsdismember.cpp:1454
namespace f4m_1402b36f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
};

struct Object2
{
    Object4* m0;
    int lambda_da660c44_op_call(Object* apArg2);
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x8];
    int32_t m8;
    int mc;
    void* m10;
    Object5* m18;
};

struct Object5
{
    uint8_t pad0[0x30];
    void* __restrict m30;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object7
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
    uint8_t pad40[0x28];
    int m68;
};

struct StackObj90
{
    int m0;
};

struct StackObj50
{
    void* m0;
    int m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTBTreePolicy_InsertEntry(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
void BSFixedString_ctor(void*, void*);
void BSFixedString_ctor_2(void*, void*);
void BSFixedString_dtor(void*);

int Object2::lambda_da660c44_op_call(Object* apArg2)
{
    Object3* value = apArg2->m0;
    if (0 != value)
    {
        int tmp = 0;
        char tmp3;
        StackObj40 tmp2;
        StackObj90 tmp4;
        StackObj50 tmp5;
        Object4* value2 = this->m0;
        unsigned char* value3 = 0x10 + (unsigned char*)value;
        if (value2->m10 == 0)
        {
            Object6* value6;
            if (value2->m18 != nullptr)
            {
                void* value4;
                value4 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value6 = (Object6*)value4;
            }
            else
            {
                void* __restrict result = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value6 = (Object6*)result;
            }
            (&value6->m68)[0] = 0;
            (&value2->m10)[0] = value6;
            (&value6->m30)[0] = 0;
        }
        BSFixedString_ctor(&tmp2, 0);
        void* value8;
        value8 = value2->m10;
        tmp5.m0 = &tmp3;
        (&tmp2.m8)[0] = 0;
        tmp4.m0 = 0;
        tmp5.m8 = 1;
        BSTBTreePolicy_InsertEntry(value2, value8, &tmp4, &tmp2, value3, &tmp, &tmp5, 0x1);
        if (0 != (&tmp4.m0)[0])
        {
            Object7* value14;
            if (value2->m18 != 0)
            {
                void* value10 = value2->m18;
                (&value2->m18)[0] = (Object5*)value2->m18->m30;
                value14 = (Object7*)value10;
            }
            else
            {
                void* result4 = BSTObjectArenaScrapAlloc_Allocate(value2, 0x80);
                (&value2->mc)[0] += 6;
                value14 = (Object7*)result4;
            }
            (&value14->m68)[0] = 1;
            (&value14->m30)[0] = value8;
            BSFixedString_ctor_2(value14, &tmp2);
            (&value14->m38)[0] = tmp2.m8;
            (&value2->m10)[0] = value14;
        }
        auto t1 = tmp5.m8;
        (&value2->m8)[0] += ((t1));
        BSFixedString_dtor(&tmp2);
    }
    return 1u;
}
}   // namespace f4m_1402b36f0

// @f4 0x1402b3860
// <lambda_1047db3c21be5c664b63f20e9170f61d>::operator()   bsdismember.cpp:1552
namespace f4m_1402b3870 {
extern unsigned char BSFlattenedBoneTree_ms_RTTI[];
void BSVisit_TraverseScenegraphGeometries_8(__int64, __int64);
unsigned char Actor_IsSkinnedToLimb(__int64, __int64, int);

struct FilterFlag
{
    uint8_t value;
};

int lambda_1047db3c_op_call(__int64 arg1, __int64 arg2)
{
    __int64 vtable;
    __int64 target;
    __int64 self;
    __int64 objVtable;
    __int64 obj;
    __int64 virtualResult;
    __int64 tagAddress;
    __int64 field10;
    __int64 targetCopy;
    __int64 limbNode;
    __int64 field8;
    unsigned int limbIndex;
    __int64 actor;
    unsigned char skinned;
    __int64 flagAddress;
    __int64 targetForCall;
    FilterFlag flag;
    unsigned int result;

    vtable = *(__int64*)arg1;
    target = arg2;
    self = arg1;
    if (arg2 != *(__int64*)((char*)vtable + 80)) {
        if (arg2 != 0) {
            objVtable = *(__int64*)arg2;
            obj = arg2;
            virtualResult = ((__int64 (*)(__int64))(*(__int64*)((char*)objVtable + 16)))(obj);
            tagAddress = (__int64)BSFlattenedBoneTree_ms_RTTI;
            if (virtualResult == tagAddress) goto done;
        }
        field10 = *(__int64*)((char*)self + 16);
        targetCopy = target;
        limbNode = *(__int64*)field10;
        field8 = *(__int64*)((char*)self + 8);
        limbIndex = *(unsigned char*)((char*)limbNode + 288);
        actor = *(__int64*)field8;
        skinned = (unsigned char)Actor_IsSkinnedToLimb(actor, targetCopy, (int)limbIndex);
        if (skinned != 0) {
            flagAddress = (__int64)&flag;
            targetForCall = target;
            flag = FilterFlag();
            BSVisit_TraverseScenegraphGeometries_8(targetForCall, flagAddress);
        }
    }
done:
    result = 1;
    return (int)result;
}
}   // namespace f4m_1402b3870

// @f4 0x1402b38f0
// <lambda_0f436a40056a8ce3e0d38e8a551aa87c>::operator()   bsdismember.cpp:1580
namespace f4m_1402b3900 {
struct Frame {
    __int64 pad0[3]; // +0x0
    volatile int count; // +0x18
};
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

void BSTBTreePolicy_InsertEntry_2(__int64, __int64, __int64, __int64, __int64, __int64, __int64, unsigned char);
__int64 BSTObjectArenaScrapAlloc_Allocate(__int64, int);

int lambda_0f436a40_op_call(__int64 a0, __int64 a1)
{
    Frame lframe;
    __int64 v_lh3;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    int v_lh1;
    __int64 v1045;
    __int64 v1046;
    unsigned int v1047;
    __int64 v1048;
    __int64 v1053;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    unsigned int v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1081;
    __int64 v1082;
    unsigned int v1096;
    char v_lh0;
    __int64 t2;
    int t4;
    __int64 t22;
    int t24;
    __int64 t26;
    int t28;
    __int64 t32;
    int t34;
    v_lh3 = (__int64)((__int64)(a1));
    if ((__int64)(a1) != (__int64)0) {
        t2 = (__int64)((__int64)&*(int*)((char*)((__int64)(a1)) + 8));
        t4 = (int)_InterlockedIncrement((long*)(t2));
    }
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1005 = (unsigned int)((unsigned int)0);
    if ((__int64)*(__int64*)((char*)(v1004) + 16) == v1005) {
        v1006 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        if (v1006 != (__int64)0) {
            v1007 = (__int64)(*(__int64*)((char*)(v1006) + 48));
            *(__int64*)((char*)(v1004) + 24) = (__int64)(v1007);
        } else {
            v1008 = (unsigned int)((int)128);
            v1009 = (__int64)(v1004);
            v1014 = (__int64)BSTObjectArenaScrapAlloc_Allocate((__int64)(v1009), (int)((int)(v1008)));
            *(int*)((char*)(v1004) + 12) += (int)6;
            v1006 = (__int64)(v1014);
        }
        *(int*)((char*)(v1006) + 104) = (int)((unsigned int)(v1005));
        *(__int64*)((char*)(v1004) + 16) = (__int64)(v1006);
        *(__int64*)((char*)(v1006) + 48) = (__int64)(v1005);
    }
    v1023 = (__int64)(*(__int64*)((char*)(v1004) + 16));
    v1024 = (__int64)((__int64)&v_lh0);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1024);
    v1025 = (__int64)((__int64)&lframe + (__int64)16);
    v1026 = (__int64)((__int64)&lframe);
    v1027 = (__int64)((__int64)&v_lh3);
    v1028 = (__int64)((__int64)&v_lh1);
    v1029 = (__int64)((__int64)&v_lh3);
    v1030 = (__int64)(v1023);
    v1031 = (__int64)(v1004);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1005);
    v_lh1 = (int)((unsigned int)(v1005));
    *(int*)((char*)((__int64)&lframe) + 24) = (int)((int)1);
    BSTBTreePolicy_InsertEntry_2((__int64)(v1031), (__int64)(v1030), (__int64)(v1028), (__int64)(v1026), (__int64)(v1029), (__int64)(v1027), (__int64)(v1025), (unsigned char)((unsigned char)(v1005)));
    if (v_lh1 != (int)((unsigned int)(v1005))) {
        v1045 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        if (v1045 != (__int64)0) {
            v1046 = (__int64)(*(__int64*)((char*)(v1045) + 48));
            *(__int64*)((char*)(v1004) + 24) = (__int64)(v1046);
        } else {
            v1047 = (unsigned int)((int)128);
            v1048 = (__int64)(v1004);
            v1053 = (__int64)BSTObjectArenaScrapAlloc_Allocate((__int64)(v1048), (int)((int)(v1047)));
            *(int*)((char*)(v1004) + 12) += (int)6;
            v1045 = (__int64)(v1053);
        }
        *(int*)((char*)(v1045) + 104) = (int)((int)1);
        *(__int64*)((char*)(v1045) + 48) = (__int64)(v1023);
        v1062 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        *(__int64*)((char*)(v1045)) = (__int64)(v1062);
        v1063 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        if (v1063 != (__int64)0) {
            t22 = (__int64)((__int64)&*(int*)((char*)(v1063) + 8));
            t24 = (int)_InterlockedIncrement((long*)(t22));
        }
        *(__int64*)((char*)(v1045)) = (__int64)(v1063);
        v1064 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
        *(__int64*)((char*)(v1045) + 56) = (__int64)(v1064);
        *(__int64*)((char*)(v1004) + 16) = (__int64)(v1045);
    }
    v1065 = (unsigned int)(lframe.count);
    v1066 = (((__int64*)&lframe)[0]);
    *(int*)((char*)(v1004) + 8) += (int)(v1065);
    if (v1066 != (__int64)0) {
        t26 = (__int64)((__int64)&*(int*)((char*)(v1066) + 8));
        t28 = (int)_InterlockedDecrement((long*)(t26));
        if (t28 == (int)0) {
            v1067 = (__int64)(*(__int64*)((char*)(v1066)));
            ((vc0*)(v1066))->s1();
        }
    }
    v1081 = (__int64)(v_lh3);
    if (v1081 != (__int64)0) {
        t32 = (__int64)((__int64)&*(int*)((char*)(v1081) + 8));
        t34 = (int)_InterlockedDecrement((long*)(t32));
        if (t34 == (int)0) {
            v1082 = (__int64)(*(__int64*)((char*)(v1081)));
            ((vc1*)(v1081))->s1();
        }
    }
    v1096 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1096));
}
}   // namespace f4m_1402b3900

// @f4 0x1402b3a60
// <lambda_e74b430e2a980466f22f9ed28213d61e>::operator()   bsdismember.cpp:1560
namespace f4m_1402b3a70 {
struct Context;
struct Part;
void BSSkin_Instance_MakeBonesReal(Part* part);

// An object with an optional part at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Part* part;
};

// Handles the owner's part, if any; continues with 0.
int lambda_e74b430e_op_call(Context* context, Owner* owner)
{
    if (owner->part)
        BSSkin_Instance_MakeBonesReal(owner->part);
    return 0;
}
}   // namespace f4m_1402b3a70

// @f4 0x1402b3a90
// <lambda_e74b430e2a980466f22f9ed28213d61e>::<helper_func_cdecl>   bsdismember.cpp:1560
namespace f4m_1402b3aa0 {
struct Part;
void BSSkin_Instance_MakeBonesReal(Part* part);

// An object with an optional part at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Part* part;

    int lambda_e74b430e();
};

// Handles the part, if any.
int Owner::lambda_e74b430e()
{
    if (part)
        BSSkin_Instance_MakeBonesReal(part);
    return 0;
}
}   // namespace f4m_1402b3aa0

// @f4 0x1402b4080
// <lambda_9eb2dc373e933b6800e94422b7ffb609>::operator()   bsdismember.cpp:1932
namespace f4m_1402b4090 {
struct Object_1402b4090;
struct Object2_1402b4090;
struct Object3_1402b4090;
struct Object4_1402b4090;
struct Object5_1402b4090;
struct Object6_1402b4090;
struct Object7_1402b4090;
struct Object8_1402b4090;

struct Object_1402b4090
{
    Object2_1402b4090* m0;
    uint8_t pad8[0x8];
    Object3_1402b4090* m10;
    void* m18;
    void* m20;
};

struct Object2_1402b4090
{
    unsigned char m0;
};

struct Object3_1402b4090
{
    uint8_t pad0[0x40];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > m40;
    uint8_t pad44[0xc];
    Object5_1402b4090* m50;
};

struct Object4_1402b4090
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5_1402b4090
{
    virtual void unk0();
    virtual void* unk8();
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

struct StackObj28_1402b4090
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

extern float DAT_142c48d68;
extern "C" void* BSPointerHandleManagerInterface_GetSmartPointer_3(void*, void*);
extern "C" void* BSDismember_GetReferencePoseForBone(void*, void*, void*);
extern "C" void* BSTArray_ForEach(void*, void*);

int lambda_9eb2dc37_op_call(Object_1402b4090* apArg1, Object4_1402b4090* apArg2)
{
    StackObj28_1402b4090 tmp;
    void* tmp2;
    float tmp3;
    unsigned char tmp4;
    tmp.m0 = apArg1->m10;
    tmp3 = DAT_142c48d68;
    tmp.m8 = &tmp2;
    void* value = apArg1->m18;
    tmp.m10 = apArg1->m20;
    tmp2 = apArg2;
    tmp.m18 = &tmp3;
    tmp.m20 = &tmp4;
    tmp4 = 0;
    BSTArray_ForEach(value, &tmp);
    apArg1->m0->m0 = tmp4;
    if (apArg1->m0->m0 != 0)
    {
        if ((void*)apArg1->m10->m50 != (void*)apArg2)
        {
            Object3_1402b4090* value6 = apArg1->m10;
            Object5_1402b4090* value7 = apArg1->m10->m50;
            if (apArg2 != 0)
            {
                void* value4 = apArg1->m10;
                void* value5 = apArg1->m10->m50;
                _InterlockedIncrement((long*)&apArg2->m8);
                value6 = (Object3_1402b4090*)value4;
                value7 = (Object5_1402b4090*)value5;
            }
            value6->m50 = (Object5_1402b4090*)apArg2;
            if (value7 != 0)
            {
                if (_InterlockedDecrement((long*)&value7->m8) == 0)
                {
                    value7->unk8();
                }
            }
        }
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorHandle = apArg1->m10->m40;
        NiPointer<TESObjectREFR> spactorhandle;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorHandle, spactorhandle);
        BSDismember_GetReferencePoseForBone((spactorhandle->cFormType == 0x41 ? (void*)spactorhandle.m_pObject : 0), &apArg1->m10->m50->m10, apArg1->m10);
        BSHandleRefObject* sub = static_cast<BSHandleRefObject*>(spactorhandle.m_pObject);
        sub->DecRefCount();
        return 1;
    }
    return 0;
}
}   // namespace f4m_1402b4090

// @f4 0x1402b4a10
// <lambda_18a1f8d4d256041965d8e9c1b59ee9eb>::operator()   bsdismember.cpp:2209
namespace f4m_1402b4a20 {
extern "C" unsigned char BSGraphics_gRenderer[];

extern "C" void BSGraphics_Renderer_ReadBackStructuredBuffer(void* __restrict a, void* b, void* c, uint32_t d, uint32_t e);
extern "C" void BSDismember_DismemberCSData_ClearBuffers(void* __restrict p);
extern "C" uint32_t BSGeometrySegmentData_GetSubSegmentCount(void* p, uint32_t a);
extern "C" void BSGeometrySegmentData_DisableSegment(void* p, uint32_t a, uint32_t b, bool c);

int lambda_18a1f8d4_op_call(uint64_t* __restrict a1, intptr_t a2)
{
    int ret_p2;
    uint32_t n;
    BSGraphics_Renderer_ReadBackStructuredBuffer(BSGraphics_gRenderer, *(void**)(a2 + 0x100), (void*)(0x60 + a2), 0x70, 1u);
    *(uint32_t*)(a2 + 0xf8) = *(uint32_t*)(a2 + 0xc0);
    BSDismember_DismemberCSData_ClearBuffers((void*)a2);
    int32_t v = *(uint32_t*)(0x9c + a2);
    if (v != 255)
        *(uint32_t*)*a1 = v;
    void* p = *(void**)(a2 + 0x1f0);
    void* geom;
    geom = ((void* (*)(void*))(*(void***)p)[0x1d8 / 8])(p);

    auto t1 = *(1 + a1);
    n = BSGeometrySegmentData_GetSubSegmentCount(geom, *(uint32_t*)(t1 + 0x94));
    if (n != 0) {
        uint32_t i = 0;
        uint32_t mask = 1;
        for (; i < n; ++i) {
            if (*(uint32_t*)(a2 + 0x98) & mask)
                BSGeometrySegmentData_DisableSegment(geom, *(uint32_t*)(*(a1 + 1u) + 0x94), i, false);
            mask = (mask << 1) | (mask >> 31);
        }
    } else if (*(uint32_t*)(a2 + 0x98) > 0) {
        BSGeometrySegmentData_DisableSegment(geom, *(uint32_t*)(*(1 + a1) + 0x94), 0xff, false);
    }
    return 1;
}
}   // namespace f4m_1402b4a20

// @f4 0x1402b6f10
// <lambda_ee2718ad795c90cc0ed7d11e871a187a>::operator()   bsdismember.cpp:2713
namespace f4m_1402b6f20 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  void set(float a, float b, float c) {
    x = a;
    y = b;
    z = c;
  }
  void assign(const Point &p) { set(p.x, p.y, p.z); }
};

struct Row {
  float x, y, z, w;
  void assign(const Row &r) {
    x = r.x;
    y = r.y;
    z = r.z;
    w = r.w;
  }
};
struct __declspec(align(16)) Transform {
  Row rotation[3];
  Point translate;
  float scale;
  Transform() : scale(1.0f) {}
  void assign(const Transform &t) {
    rotation[0].assign(t.rotation[0]);
    rotation[1].assign(t.rotation[1]);
    rotation[2].assign(t.rotation[2]);
    translate.assign(t.translate);
    scale = t.scale;
  }
};

struct ShaderProperty {
  char propertyState[0x30];
  unsigned __int64 flags;
};
struct Geometry;
struct GeometryMethods {
  void *baseMethods[45];
  void (*setState)(Geometry *, unsigned);
  void *geometryMethods[13];
  void *(*getData)(Geometry *);
};
struct Geometry {
  GeometryMethods *methods;
  char sceneState[0x130];
  ShaderProperty *shader;
};
struct AlignedPoint {
  float x, y, z, w;
  operator Point() const { return Point(x, y, z); }
};
struct Entry {
  Geometry *geometry;
  Transform first, second;
  AlignedPoint start, end;
  bool active;
};
struct SceneState {
  char sceneData[0x8440];
  Point start;
  float unused;
  Point end;
};
struct Settings {
  char data[0x84];
  float nearValue, farValue;
};
struct Context {
  Point *location;
  SceneState *scene;
  Point *dimensions;
  Settings *settings;
  void **material;
  void **destination;
};
struct Instance {
  Transform first, second;
  Point start, location, end, sceneStart, sceneEnd;
  void *material;
  float radius, nearValue, farValue;
  bool enabled;
};
struct Visitor {
  Instance *instance;
  bool *active;
  Settings *settings;
};
extern void BSVisit_TraverseScenegraphGeometries_6(Geometry *, Visitor *);
extern void BSGeometrySegmentData_EnableAllSegments(void *);
extern void BSDismember_AttachSkinPart(Geometry *, void *);
int lambda_ee2718ad_op_call(Context *context, Entry *entry) {
  Geometry *geometry = entry->geometry;
  unsigned __int64 flags = geometry->shader->flags;
  if ((flags & (1ULL << 47)) > 0 || (flags & (1ULL << 40)) > 0) {
    Instance instance;
    instance.start = entry->start;
    instance.location =
        Point(context->location->x, context->location->y, context->location->z);
    instance.end = Point(entry->end.x, entry->end.y, entry->end.z);
    instance.sceneStart =
        Point(context->scene->start.x, context->scene->start.y,
              context->scene->start.z);
    instance.sceneEnd = Point(context->scene->end.x, context->scene->end.y,
                              context->scene->end.z);
    instance.radius = (context->dimensions->y + context->dimensions->z) * 0.5f;
    instance.nearValue = context->settings->nearValue;
    instance.material = *context->material;
    instance.farValue = context->settings->farValue;
    instance.first.assign(entry->first);
    instance.second.assign(entry->second);
    instance.enabled = true;
    bool active = entry->active;
    if (entry->geometry) {
      Visitor visitor = {&instance, &active, context->settings};
      BSVisit_TraverseScenegraphGeometries_6(entry->geometry, &visitor);
    }
  }
  entry->geometry->methods->setState(entry->geometry, 0);
  BSGeometrySegmentData_EnableAllSegments(entry->geometry->methods->getData(entry->geometry));
  BSDismember_AttachSkinPart(entry->geometry, *context->destination);
  return 1;
}
}   // namespace f4m_1402b6f20

// @f4 0x1402b7370
// <lambda_5a24c1c7dd26af2f66e57343f115392e>::operator()   bsdismember.cpp:2773
namespace f4m_1402b7380 {
// lambda_5a24c1c7_op_call: 351 bytes.
// src: PC_PDB_2019 0x1402b7380
// Original source file: Shared/TempEffects/BSDismember.cpp
// A collision-object filter: rejects effects of the wrong kind or with a different
// geometry match, clears the flag on a flagged link, and disables the segments
// that the geometry segment data reports as enabled.

struct Form_1402b7380
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual Form_1402b7380* getLinked();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void setFlag(bool enable);
    virtual void unk170();
    virtual int getKind();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual Form_1402b7380* getTarget();

    uint8_t unk08Pad[0x38];
    Form_1402b7380* match;
    Form_1402b7380* link;
    uint8_t unk50Pad[0xB8];
    uint8_t flag;
};

struct Source_1402b7380
{
    uint8_t unk00[0x94];
    int32_t id;
};

struct Context_1402b7380
{
    Form_1402b7380** form;
    Source_1402b7380* source;
    uint32_t* skipIndex;
};

struct Ref_1402b7380
{
    Form_1402b7380* object;
};

uint32_t BSGeometrySegmentData_GetSubSegmentCount(void* target, int32_t id);
bool BSGeometrySegmentData_GetSegmentEnabled(void* target, int32_t id, uint32_t index);
void BSGeometrySegmentData_DisableSegment(void* target, int32_t id, uint32_t index, uint32_t flags);
void BSGeometrySegmentData_UpdateDrawData(void* target);

int lambda_5a24c1c7_op_call(Context_1402b7380* context, Ref_1402b7380* ref)
{
    if (ref->object->getKind() != 3)
        return 1;

    if (ref->object->match != *context->form)
        return 1;

    Form_1402b7380* node = ref->object->link;
    if (node->flag & 1)
    {
        (*context->form)->setFlag(true);
        return 1;
    }

    if (Form_1402b7380* child = node->getLinked())
    {
        void* first = child->getTarget();
        void* second = (*context->form)->getTarget();
        uint32_t count = BSGeometrySegmentData_GetSubSegmentCount(first, context->source->id);

        if (count != 0)
        {
            for (uint32_t i = 0; i < count; ++i)
            {
                if (*context->skipIndex == i || !BSGeometrySegmentData_GetSegmentEnabled(first, context->source->id, i))
                    BSGeometrySegmentData_DisableSegment(second, context->source->id, i, 0);
            }
        }
        else
        {
            if (!BSGeometrySegmentData_GetSegmentEnabled(first, context->source->id, 0xff))
                BSGeometrySegmentData_DisableSegment(second, context->source->id, 0xff, 0);
        }

        BSGeometrySegmentData_UpdateDrawData(second);
    }
    return 1;
}
}   // namespace f4m_1402b7380

// @f4 0x1402b74f0
// <lambda_9a7bc4a35043f3aeb7d8932be76fc204>::operator()   bsdismember.cpp:3016
namespace f4m_1402b7500 {
struct Vector3f // src: reasoned
{
    float x;
    float y;
    float z;
};

struct TransformBlock // src: reasoned
{
    uint32_t flags;
    Vector3f vec;

    void CopyFrom( const TransformBlock& rhs )
    {
        float    z = rhs.vec.z;
        float    y = rhs.vec.y;
        float    x = rhs.vec.x;
        uint32_t f = rhs.flags;
        flags      = f;
        vec.x      = x;
        vec.y      = y;
        vec.z      = z;
    }
};

struct SourceData // src: reasoned
{
    uint64_t       header[6];   // 0x00..0x2F
    TransformBlock block30;     // 0x30..0x3F
    TransformBlock block40;     // 0x40..0x4F
    uint32_t       value50;     // 0x50
    Vector3f       vec54;       // 0x54..0x5F
    uint32_t       word60;      // 0x60
    uint32_t       word64;      // 0x64
    uint32_t       word68;      // 0x68
    uint32_t       word6C;      // 0x6C
    uint64_t       extra[18];   // 0x70..0xFF
    void*          guardPtr100; // 0x100
};

struct TargetVftable // src: reasoned
{
    void*       slots[46];
    SourceData* ( *GetData )( void* self, void* outArg );
};

struct TargetObj // src: reasoned
{
    TargetVftable* vftable;
};

struct TargetContainer // src: reasoned
{
    TargetObj* obj;
};

struct TargetHolder // src: reasoned
{
    TargetContainer* container;
};

uint32_t CopySourceData( TargetHolder* holder, SourceData* dst ) // src: reasoned
{
    if ( dst->guardPtr100 == nullptr )
    {
        SourceData* src = holder->container->obj->vftable->GetData(
            holder->container->obj, &dst->header[2] );
        if ( src != nullptr )
        {
            dst->block30.CopyFrom( src->block30 );
            dst->block40.CopyFrom( src->block40 );
            uint32_t v50 = src->value50;
            float    x54 = src->vec54.x;
            float    y58 = src->vec54.y;
            float    z5c = src->vec54.z;
            dst->value50 = v50;
            dst->vec54.x = x54;
            dst->vec54.y = y58;
            dst->vec54.z = z5c;
            dst->word60  = src->word60;
            dst->word64  = src->word64;
            dst->word68  = src->word68;
            dst->word6C  = src->word6C;
        }
    }
    return 0;
}
}   // namespace f4m_1402b7500

// @f4 0x1402b75c0
// <lambda_ff08384228dd0cc010a0f640ff5d3bc0>::operator()   bsdismember.cpp:3057
namespace f4m_1402b75d0 {
extern "C" void* FixedStrings_strLimbNodeName;
extern "C" void BSGeometrySegmentData_DisableAllSegments(void* self);

extern "C" int lambda_ff083842_op_call(void* self, void* obj)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10) == FixedStrings_strLimbNodeName) {
        return 2;
    }
    void** vtable = *reinterpret_cast<void***>(obj);
    void* r = reinterpret_cast<void*(*)(void*)>(vtable[0x40 / 8])(obj);
    if (r != nullptr) {
        void** vt2 = *reinterpret_cast<void***>(r);
        void* r2 = reinterpret_cast<void*(*)(void*)>(vt2[0x1d8 / 8])(r);
        if (r2 != nullptr) {
            BSGeometrySegmentData_DisableAllSegments(r2);
        }
    }
    return 0;
}
}   // namespace f4m_1402b75d0

// @f4 0x1402b7610
// <lambda_ff08384228dd0cc010a0f640ff5d3bc0>::<helper_func_cdecl>   bsdismember.cpp:3074
namespace f4m_1402b7620 {
// lambda_ff083842: returns 2 when the object's name is the special name; otherwise refreshes the
// geometry of its 3D (slot 8, then slot 59) and returns 0.

struct GeometryData;

void BSGeometrySegmentData_DisableAllSegments(GeometryData* a_geometry);

class Loaded3D
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual GeometryData* GetGeometry();
};

extern void* FixedStrings_strLimbNodeName;

class NamedObject3D
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual Loaded3D* Get3D();

    unsigned int lambda_ff083842();

    unsigned char pad08[0x8];
    void* name;
};

unsigned int NamedObject3D::lambda_ff083842()
{
    if (name == FixedStrings_strLimbNodeName) {
        return 2;
    }
    Loaded3D* loaded = Get3D();
    if (loaded) {
        GeometryData* geometry = loaded->GetGeometry();
        if (geometry) {
            BSGeometrySegmentData_DisableAllSegments(geometry);
        }
    }
    return 0;
}
}   // namespace f4m_1402b7620

// @f4 0x1402b7680
// <lambda_39606f33752cbc1e94d82c1074e3a318>::operator()   bsdismember.cpp:3086
namespace f4m_1402b7690 {
uint64_t bhkNPCollisionObject_AccessBody(uint64_t);

uint32_t lambda_39606f33_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult1 = bhkNPCollisionObject_AccessBody(arg2);
        if (!(callResult1 == 0)) {
            const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x44);
            if (!((value2 & 0x1f00) != 0x100)) {
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint16_t value4 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x46);
                *reinterpret_cast<uint32_t*>(value3) = static_cast<uint32_t>(value4);
                *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x40) | 0x10000000);
                return 0;
            }
            *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x40) | 0x10000000);
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1402b7690

// @f4 0x1402b76e0
// <lambda_8108fa60d972c1546897f129aad43f35>::operator()   bsdismember.cpp:3100
namespace f4m_1402b76f0 {
extern "C" void* bhkNPCollisionObject_AccessBody(void* self);

struct FUN_1402b76f0_Struct {
    uint32_t* unk00;
};

extern "C" int32_t lambda_8108fa60_op_call(FUN_1402b76f0_Struct* self, void* param)
{
    if (param != nullptr) {
        void* result = bhkNPCollisionObject_AccessBody(param);
        if (result != nullptr) {
            uint32_t* ptr = self->unk00;
            uint16_t value = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(result) + 0x46);
            if (value != *ptr) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x40) &= 0xEFFFFFFF;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1402b76f0

// @f4 0x1402b7740
// <lambda_10018551551fa7af56a4dfb04ae0c037>::operator()   bsdismember.cpp:3259
namespace f4m_1402b7750 {
struct Candidate {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
    uint32_t kind;
};

struct Filter {
    uint32_t* wanted;
    uint32_t* source;
};

extern void* BSDismembermentLimbExtraData_sTag;
extern void* TaskQueueInterface_pInstance;
Candidate* NiObjectNET_GetExtraData(void* object, void* type);
void TaskQueueInterface_QueueBiped3DDetach(void* manager, uint32_t* id, void* object, uint32_t flag);

int32_t lambda_10018551_op_call(Filter* self, void* object)
{
    if (object) {
        Candidate* c = NiObjectNET_GetExtraData(object, &BSDismembermentLimbExtraData_sTag);
        if (c) {
            uint32_t wanted = *self->wanted;
            if (c->id == wanted || wanted == (uint32_t)-1) {
                switch (c->kind) {
                case 1:
                case 3: {
                    uint32_t id = *self->source;
                    TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &id, object, 0);
                    break;
                }
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1402b7750

// @f4 0x1402b7820
// <lambda_4d194935c4d751b9fb7621fe0371d65d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402b7830 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4d194935_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402b7830

// @f4 0x1402b78a0
// <lambda_10cd3c530f3449046572f16eb96b2e69>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402b78b0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_10cd3c53_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402b78b0

// @f4 0x1402b7930
// <lambda_92956685964f634045cfd9b4419c9dfe>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402b7940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_92956685_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402b7940

// @f4 0x1402b7980
// <lambda_92956685964f634045cfd9b4419c9dfe>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402b7990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_92956685(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402b7990

// @f4 0x1402b7a00
// <lambda_8bb543cd2a651eb11817a992bdde77e8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402b7a10 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_8bb543cd_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402b7a10

// @f4 0x1402b7a20
// <lambda_8bb543cd2a651eb11817a992bdde77e8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402b7a30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8bb543cd(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402b7a30

// @f4 0x1402b7ad0
// <lambda_8aad626237a8490a1b9cf6891e9a893f>::operator()   aiprocess.h:1441
namespace f4m_1402b7ae0 {
class TESForm;
class FormEntryArray;

struct FormEntry1402b7ae0 {
    TESForm* form;
};

struct FormTypeCollector1402b7ae0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1402b7ae0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1402b7ae0(FormTypeCollector1402b7ae0* collector, const FormEntry1402b7ae0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1402b7ae0

// @f4 0x1402b7b10
// <lambda_d97c90397bb9b2233bb656952d9b50bd>::operator()   aiprocess.h:1453
namespace f4m_1402b7b20 {
void BSTArray_Add_2(void* apArg1);

int lambda_d97c9039_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1402b7b20

// @f4 0x1402b7b30
// <lambda_fef31736fd0079ba2887beabe31d8ba2>::operator()   niobjectnet.h:127
namespace f4m_1402b7b40 {
class MemoryManager;
namespace BSDismember {
class BSShaderDismembermentExtraData;
}

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismember::BSShaderDismembermentExtraData* BSDismember_BSShaderDismembermentExtraData_ctor(void* storage, unsigned flags);

// src: RTTI identifies the constructed type.
BSDismember::BSShaderDismembermentExtraData* lambda_fef31736_op_call()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSDismember_BSShaderDismembermentExtraData_ctor(storage, 0);
    }
    return nullptr;
}
}   // namespace f4m_1402b7b40

// @f4 0x1402b7b90
// <lambda_fef31736fd0079ba2887beabe31d8ba2>::<helper_func_cdecl>   niobjectnet.h:127
namespace f4m_1402b7ba0 {
class MemoryManager;
namespace BSDismember {
class BSShaderDismembermentExtraData;
}

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismember::BSShaderDismembermentExtraData* BSDismember_BSShaderDismembermentExtraData_ctor(void* storage, unsigned flags);

// src: RTTI identifies the constructed type.
BSDismember::BSShaderDismembermentExtraData* lambda_fef31736()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSDismember_BSShaderDismembermentExtraData_ctor(storage, 0);
    }
    return nullptr;
}
}   // namespace f4m_1402b7ba0

// @f4 0x1402b7c00
// <lambda_d2df51ce9537fbecbbfdb845f8fa2967>::operator()   niobjectnet.h:127
namespace f4m_1402b7c10 {
class MemoryManager;
class BSDismembermentExtraData;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismembermentExtraData* BSDismembermentExtraData_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSDismembermentExtraData* lambda_d2df51ce_op_call()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x198;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSDismembermentExtraData_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402b7c10

// @f4 0x1402b7c60
// <lambda_d2df51ce9537fbecbbfdb845f8fa2967>::<helper_func_cdecl>   niobjectnet.h:127
namespace f4m_1402b7c70 {
class MemoryManager;
class BSDismembermentExtraData;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismembermentExtraData* BSDismembermentExtraData_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSDismembermentExtraData* lambda_d2df51ce()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x198;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSDismembermentExtraData_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402b7c70

// @f4 0x1402b7cf0
// <lambda_3859da8f08eac5ffa9a6257dc0ae6b84>::operator()   aiprocess.h:1441
namespace f4m_1402b7d00 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_3859da8f_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1402b7d00

// @f4 0x1402b7d40
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::Add<BSSubIndexTriShape *>   bstarray.inl:629
namespace f4m_1402b7d50 {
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
unsigned int BSTArray_Add_3(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1402b7d50

// @f4 0x1402b7db0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::Add<NiAVObject *>   bstobjectarena.h:195
namespace f4m_1402b7dc0 {
extern "C" void* BSTObjectArena_Reserve_2(void* self);

struct Cls_1402b7dc0 {
    uint8_t unk00[0x30];
    uint32_t count;
};

struct RefCounted_1402b7dc0 {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add(Cls_1402b7dc0* self, RefCounted_1402b7dc0* item)
{
    RefCounted_1402b7dc0** slot = static_cast<RefCounted_1402b7dc0**>(BSTObjectArena_Reserve_2(self));
    if (slot != nullptr) {
        *slot = item;
        if (item != nullptr) {
            _InterlockedIncrement(&item->refCount);
        }
    }
    return self->count - 1;
}
}   // namespace f4m_1402b7dc0

// @f4 0x1402b7e00
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<NiPoin   bstbtree.h:359
namespace f4m_1402b7e10 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 8) = 0;
}
}   // namespace f4m_1402b7e10

// @f4 0x1402b7e60
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScr   bstbtree.h:359
namespace f4m_1402b7e70 {
extern void BSTBTreePolicy_ClearNode_2(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_2(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_2(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1402b7e70

// @f4 0x1402b7ed0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<NiPointer<   bstbtree.h:1145
namespace f4m_1402b7ee0 {

// src: PC_PDB_2019 0x1402b7ee0

struct Node;
struct NoOpFunctor {};

struct Pool {
    uint8_t pad0[0x0C];
    uint32_t used_bytes_0x0c;
    uint8_t pad10[0x08];
    Node* free_head_0x18;

    void BSTBTreePolicy_ClearNode(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
};

struct Node {
    NiRefObject* entries_0x00[6];
    Node* children_0x30[7];
    uint32_t count_0x68;
};

void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Node* node);

void Pool::BSTBTreePolicy_ClearNode(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory) {
    Node* node = *appNode;
    if (node != nullptr) {
        unsigned int count = node->count_0x68;
        if (count != 0) {
            Node** cursor = node->children_0x30;
            long long offset = (long long)(char*)node - (long long)(char*)cursor;
            do {
                BSTBTreePolicy_ClearNode(cursor, arFunctor, abFreeMemory);
                NiRefObject* object = *(NiRefObject**)((char*)cursor + offset);
                if (object != nullptr) {
                    object->DecRefCount();
                }
                ++cursor;
            } while (--count != 0);
            BSTBTreePolicy_ClearNode(cursor, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, node);
            used_bytes_0x0c -= 6;
            *appNode = nullptr;
            return;
        }
        node->children_0x30[0] = free_head_0x18;
        node->count_0x68 = 0;
        free_head_0x18 = node;
        *appNode = nullptr;
        return;
    }
    *appNode = nullptr;
}
}   // namespace f4m_1402b7ee0

// @f4 0x1402b7fd0
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAl   bstbtree.h:1145
namespace f4m_1402b7fe0 {
// BSTBTreePolicy_ClearNode_2: empties a subtree of a block-based map: for a node with keys, every child subtree is emptied first
// (each key's string destroyed after its child), then the last child; the node is then given back
// (BSTObjectArenaScrapAlloc_Deallocate, counting 6 units less) or, when not releasing, put on the spare chain; the link to it is cleared.
// The map and its nodes are private stand-ins in own words (a spare node's first child link holds the next spare);
// BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    const void* data;
};

struct MapNode
{
    BSFixedString keys[6];
    MapNode* children[7];
    uint32_t count;
    uint8_t unknown06c[0x4];
};

struct BlockMap
{
    void BSTBTreePolicy_ClearNode_2(MapNode*& link, uint32_t* scratch, bool release);
    void BSTObjectArenaScrapAlloc_Deallocate(MapNode* node);   // gives a node back

    uint8_t unknown000[0xc];
    int32_t units;
    MapNode* root;
    MapNode* spare;
};

void BlockMap::BSTBTreePolicy_ClearNode_2(MapNode*& link, uint32_t* scratch, bool release)
{
    MapNode* node = link;
    if (node)
    {
        uint32_t count = node->count;
        if (count)
        {
            MapNode** child = node->children;
            BSFixedString* key = node->keys;
            do
            {
                BSTBTreePolicy_ClearNode_2(*child, scratch, release);
                key->~BSFixedString();
                ++child;
                ++key;
            } while (--count);
            BSTBTreePolicy_ClearNode_2(*child, scratch, release);
        }
        if (release)
        {
            BSTObjectArenaScrapAlloc_Deallocate(node);
            units -= 6;
        }
        else
        {
            node->children[0] = spare;
            node->count = 0;
            spare = node;
        }
    }
    link = 0;
}
}   // namespace f4m_1402b7fe0

// @f4 0x1402b80c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:606
namespace f4m_1402b80d0 {
struct ScatterTableEntry1402b80d0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1402b80d0* next;
};

struct ScatterTable1402b80d0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1402b80d0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1402b80d0(ScatterTable1402b80d0* table, ScatterTableEntry1402b80d0* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1402b80d0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1402b80d0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1402b80d0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402b80d0

// @f4 0x1402b81f0
// BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<BSDismember::SeveredLimbData const &>   bstarray.inl:1352
namespace f4m_1402b8200 {
class NiAVObject {
public:
    virtual ~NiAVObject();
    volatile long refCount;
};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

namespace BSDismember {
struct SeveredLimbData {
    NiPointer<NiAVObject> limb;
    NiTransform localTransform, worldTransform;
    NiPoint4 linearVelocity, angularVelocity;
    unsigned char flags;
};
}

template <int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator : public BSTArrayHeapAllocator {};
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};
typedef BSDismember::SeveredLimbData Limb;
template <> template <>
// src: PC_PDB_2019 0x1402b8200
void BSTArray<Limb, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const Limb&>(
    unsigned aiStartIndex, unsigned aiCount, const Limb& aP0)
{
    Limb *next = static_cast<Limb*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Limb(aP0);
}
}   // namespace f4m_1402b8200

// @f4 0x1402b82d0
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::ConstructItems<BSSubIndexTriShape *>   bstarray.inl:1352
namespace f4m_1402b82e0 {
struct Ref { void* v; long ref; };
struct C { Ref** arr; };
void BSTArray_ConstructItems(C* self, uint32_t idx, uint32_t n, Ref* p)
{
    Ref** slot = self->arr + idx;
    if (!n) return;
    uint64_t cnt = n;
    for (; cnt; --cnt) {
        if (slot) {
            *slot = p;
            if (p) _InterlockedIncrement(&p->ref);
        }
        ++slot;
    }
}
}   // namespace f4m_1402b82e0

// @f4 0x1402b8300
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaScrapAlloc,32>::CopyTo<BSTObjectArenaHeapAlloc,16>   bstobjectarena.h:299
namespace f4m_1402b8310 {
// src: PC_PDB_2019 0x1402b8310

struct HavokBodySaveLoad {
    uint64_t data[7];
};

struct BSTObjectArenaHeapAlloc {};

struct BSTObjectArenaScrapAlloc {
    void* pScrapHeap;
};

template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    struct const_iterator {
        char* pPos;
        Page* pPage;

        const_iterator(char* pos, Page* page) : pPos(pos), pPage(page) {}

        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }

        const_iterator& operator++() {
            char* endBuf = pPage->cBuffer + BufferSizeC;
            pPos += sizeof(T);
            if (pPos >= endBuf) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }

        bool operator!=(const const_iterator& o) const { return pPos != o.pPos; }
    };

    const_iterator begin() const {
        return (pCurrHeadPos == pCurrAddPos)
            ? end()
            : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    const_iterator end() const {
        char* pos = pCurrAddPos;
        if (pCurr) {
            char* endBuf = pCurr->cBuffer + BufferSizeC;
            if (pos >= endBuf && pCurr->pNext) {
                pos = pCurr->pNext->cBuffer;
            }
        }
        return const_iterator(pos, 0);
    }

    __forceinline void FreeHeadPage() {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        pHead->pNext = pAvail;
        pAvail = pHead;
        pHead = next;
    }

    __forceinline void PopFront() {
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage();
        }
        --Size;
    }

    __forceinline void Clear() {
        while (Size != 0) {
            PopFront();
        }
        while (pHead != 0) {
            FreeHeadPage();
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

    uint32_t Add(const T& arItem);

    template <class DestAllocT, uint32_t DestPageCount>
    void CopyTo(BSTObjectArena<T, DestAllocT, DestPageCount>& arDestObjectArena) const;
};

template <>
template <>
void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::CopyTo<
    BSTObjectArenaHeapAlloc,
    16>(
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>& arDestObjectArena) const {
    arDestObjectArena.Clear();
    for (const HavokBodySaveLoad& item : *this) {
        arDestObjectArena.Add(item);
    }
}
}   // namespace f4m_1402b8310

// @f4 0x1402b8480
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>::ForEach<<lambda_086fc42dfd32dab8aae499d4f14f3ac5> >   bstobjectarena.h:401
namespace f4m_1402b8490 {
struct Bound
{
    uint32_t limit;
};

struct Block
{
    uint32_t values[0x20];
    Block* next;
};

struct Object
{
    uint8_t unknown000[8];
    Block* block;
    uint8_t unknown010[0x20];
    uint32_t* current;
    uint32_t count;
};

uint32_t BSTObjectArena_ForEach_2(Object* object, Bound* bounds[2])
{
    Block* block = object->block;
    uint32_t remaining = object->count;
    uint32_t* current = object->current;
    uint32_t* end = block->values + 0x20;

    while (remaining != 0)
    {
        Bound* lower = bounds[0];
        uint32_t value = *current;
        --remaining;
        if (lower->limit == (uint32_t)-1 || value < lower->limit)
            lower->limit = value;

        Bound* upper = bounds[1];
        if (upper->limit == (uint32_t)-1 || value > upper->limit)
            upper->limit = value;

        ++current;
        if (current >= end)
        {
            block = block->next;
            if (block != NULL)
            {
                current = block->values;
                end = block->values + 0x20;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402b8490

// @f4 0x1402b8500
// BSTArray<BSDismember::DismemberCSData *,BSTArrayHeapAllocator>::ForEach<<lambda_18a1f8d4d256041965d8e9c1b59ee9eb> >   bstarray.h:700
namespace f4m_1402b8510 {
struct Item;
struct Context;

uint32_t lambda_18a1f8d4_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_2(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_18a1f8d4_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402b8510

// @f4 0x1402b8570
// BSTArray<BSDismember::DismemberCSData *,BSTArrayHeapAllocator>::ForEach<<lambda_1d4dc5389db127d55c6295df1cafb2e5> >   bstarray.h:700
namespace f4m_1402b8580 {
// Element type of the pointer array and the context handed to the per-element
// worker; both are opaque here.
struct Element;
struct Context;

// Per-element worker: processes one element, returns 1 to continue the scan.
int lambda_1d4dc538_op_call(Context* context, Element* element);

// Pointer array: block at +0x00, element count at +0x10.
struct ElementArray {
    Element** data;   // +0x00
    void* allocator;  // +0x08
    uint32_t size;    // +0x10

    bool empty() const { return size == 0; }
    Element** begin() const { return empty() ? 0 : data; }
    Element** end() const { return empty() ? 0 : data + size; }
};

// Calls lambda_1d4dc538_op_call on every element until one returns something other
// than 1, and returns that value; an empty array or an all-1 array yields 1.
int BSTArray_ForEach_3(ElementArray* self, Context* context)
{
    Element** it = self->begin();
    Element** end = self->end();
    int result = 1;
    while (it != end && (result = lambda_1d4dc538_op_call(context, *it)) == 1) {
        ++it;
    }
    return result;
}
}   // namespace f4m_1402b8580

// @f4 0x1402b86b0
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::ForEach<<lambda_566f5ad3e4acd72cd9afdb81582f37d4> >   bstarray.h:712
namespace f4m_1402b86c0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_566f5ad3_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_4(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_566f5ad3_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402b86c0

// @f4 0x1402b8720
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<<lambda_5a24c1c7dd26af2f66e57343f115392e> >   bstarray.h:712
namespace f4m_1402b8730 {
struct SceneEntry;
struct SceneVisitor;

enum VisitResult { Stop, Continue };

struct SceneEntries
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    SceneEntry* const* GetIterator(uint32_t index) const
    {
        SceneEntry* const* iterator = nullptr;
        if (size != 0)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

VisitResult lambda_5a24c1c7_op_call(SceneVisitor* visitor, SceneEntry* const* entry);

VisitResult BSTArray_ForEach_5(const SceneEntries* collection, SceneVisitor* visitor)
{
    VisitResult result = Continue;
    SceneEntry* const* begin = collection->GetIterator(0);
    SceneEntry* const* end = collection->GetIterator(collection->size);
    for (SceneEntry* const* entry = begin; entry != end; ++entry)
    {
        result = lambda_5a24c1c7_op_call(visitor, entry);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1402b8730

// @f4 0x1402b8ae0
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::ForEach<<lambda_da660c441a4d75679c0a5b2f1448d46c> >   bstarray.h:712
namespace f4m_1402b8af0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_b9bbc979_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_6(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_b9bbc979_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402b8af0

// @f4 0x1402b8d40
// BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>::ForEach<<lambda_ee2718ad795c90cc0ed7d11e871a187a> >   bstarray.h:700
namespace f4m_1402b8d50 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

struct NiMatrix3 {  // src: PDB 1.10.155
    float m_pEntry[3][4];
};

struct NiTransform {  // src: PDB 1.10.155
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// One severed limb the manager spawned for a cut.  src: PDB 1.10.155
struct SeveredLimbData {
    void* spLimb;  // NiPointer<BSSubIndexTriShape>
    void* padOwner;
    __declspec(align(16)) NiTransform kSharedBoneXForm;
    NiTransform kOriginOffset;
    NiPoint3 f3CutPos;
    NiPoint3 f3CutDir;
    bool bMeatCollar;
    char padEnd[23];
};

// BSTArray<SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>  src: PDB 1.10.155
class SeveredLimbArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SeveredLimbData* begin() const
    {
        SeveredLimbData* p = nullptr;
        if (size != 0) {
            p = static_cast<SeveredLimbData*>(data);
        }
        return p;
    }

    SeveredLimbData* end() const
    {
        SeveredLimbData* p = nullptr;
        if (size != 0) {
            p = static_cast<SeveredLimbData*>(data) + size;
        }
        return p;
    }
};

// The cut lambda the caller visits the limbs with.  src: PDB 1.10.155
struct CutVisitor {
};

BSContainer::ForEachResult lambda_ee2718ad_op_call(CutVisitor* visitor, SeveredLimbData* limb);

// BSTArray<SeveredLimbData, ...>::ForEach<cut lambda>  src: PDB 1.10.155
BSContainer::ForEachResult BSTArray_ForEach_7(SeveredLimbArray* limbs, CutVisitor* visitor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SeveredLimbData*it = limbs->begin(), *itEnd = limbs->end(); it != itEnd; ++it) {
        result = lambda_ee2718ad_op_call(visitor, it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1402b8d50

// @f4 0x1402b8df0
// NiNode::ForEachChild<<lambda_1047db3c21be5c664b63f20e9170f61d> >   ninode.inl:64
namespace f4m_1402b8e00 {
class NiRTTI;
class BSDismemberSkinInstance;

extern const NiRTTI BSFlattenedBoneTree_ms_RTTI;   // the RTTI the visit skips (no map name)

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unresolved_vfunc_1();
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> > at NiNode +0x120)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class Actor
{
public:
    bool IsSkinnedToLimb(NiAVObject* apObject, unsigned char aucLimb);
};

class BSDismember
{
public:
    char cPad00[0x50];
    NiAVObject* pSkipObject;   // 0x50
};

struct DismemberLimbData
{
    char cPad000[0x120];
    unsigned char ucLimb;   // 0x120
};

// The closure of the geometry visit's lambda (<lambda_e74b430e2a980466f22f9ed28213d61e>; it captures nothing).
struct lambda_e74b430e2a980466f22f9ed28213d61e
{
};
void BSVisit_TraverseScenegraphGeometries_8(NiAVObject* apObject, const lambda_e74b430e2a980466f22f9ed28213d61e& aFunctor);   // BSVisit::TraverseScenegraphGeometries<lambda_e74b...> (no map name)

// The closure of the BSDismember.cpp lambda this visit runs (captures this, the actor and the limb data by reference).
struct lambda_1047db3c21be5c664b63f20e9170f61d
{
    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if (apChild != pThis->pSkipObject && apChild->GetRTTI() != &BSFlattenedBoneTree_ms_RTTI)
        {
            const unsigned char ucLimb = rpLimbData->ucLimb;
            if (rpActor->IsSkinnedToLimb(apChild, ucLimb))
                BSVisit_TraverseScenegraphGeometries_8(apChild, lambda_e74b430e2a980466f22f9ed28213d61e());
        }
        return BSContainer::kContinue;
    }

    BSDismember* pThis;
    Actor*& rpActor;
    DismemberLimbData*& rpLimbData;
};

class NiNode : public NiAVObject
{
public:
    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;

    char cPad008[0x118];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

template <class F>
BSContainer::ForEachResult NiNode::ForEachChild(const F& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.GetSize())
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x1402b8e00
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_1047db3c21be5c664b63f20e9170f61d>(
    const lambda_1047db3c21be5c664b63f20e9170f61d& aFunctor) const;
}   // namespace f4m_1402b8e00

// @f4 0x1402b8ea0
// NiNode::ForEachChild<<lambda_ba8e1b116edc8d46e41cf1772067fdd2> >   ninode.inl:64
namespace f4m_1402b8f20 {
class NiNode;

namespace BSDismember
{
    class FindRootFunctor
    {
    public:
        bool BSDismember_FindRootFunctor_DoFind(NiNode* node);
    };
}

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

struct NiChildArray
{
    const void* const* vtable;  // 00
    NiAVObject** base;          // 08
    uint16_t maxSize;           // 10
    uint16_t size;              // 12
    uint16_t freeIndex;         // 14
    uint16_t growBy;            // 16
};

struct CountRootsFunctor
{
    BSDismember::FindRootFunctor* finder;  // 00
    int* count;                            // 08

    void operator()(NiAVObject* child)
    {
        NiNode* node = child->IsNode();
        if (node && finder->BSDismember_FindRootFunctor_DoFind(node))
            ++*count;
    }
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk08[0x118];
    NiChildArray children;  // 120

    int NiNode_ForEachChild_3(CountRootsFunctor& functor);
};

// Visits every child node with the functor.
int NiNode::NiNode_ForEachChild_3(CountRootsFunctor& functor)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= children.size)
            done = true;
        else
        {
            NiAVObject* child = children.base[i];
            if (child)
                functor(child);
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_1402b8f20

// @f4 0x1402b8f20
// NiNode::ForEachChild<<lambda_cca81bb2faf6195e0aeb7312a7cff533> >   ninode.inl:64
namespace f4m_1402b8fa0 {
class NiNode;

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

// The vtables of the scrap allocator's array functor and of its base.
extern const char DAT_142c49db8;   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'
extern const char DAT_142c496c8;   // BSTArrayBase::IAllocatorFunctor::`vftable'

// The scrap allocator's array functor as its two words. The shared header's functor has no destructor, so the
// base vtable reset the functor's destruction leaves behind is written out here.
struct ScrapAllocatorFunctor {
    const void* pVtable;
    BSScrapArrayAllocator* pAllocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem) {
        ScrapAllocatorFunctor functor;
        functor.pVtable = &DAT_142c49db8;
        functor.pAllocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiCapacity, sizeof(T));
        functor.pVtable = &DAT_142c496c8;
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(pData) + uiIndex;
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual NiNode* IsNode();
    virtual NiNode* IsNode() const;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    uint16_t GetSize() const { return m_usSize; }
    const T& GetAt(uint32_t i) const { return m_pBase[i]; }
};

class NiNode;

namespace BSDismember {
    class CloneBoneFunctor {
        NiNode* DoClone(NiNode* apNode, bool abFlagA, bool abFlagB);
        friend struct CloneChildren;
    };

    // The lambda of CloneBoneFunctor that clones each child node into the result array.
    struct CloneChildren {
        CloneBoneFunctor* pThis;
        bool* pFlagA;
        bool* pFlagB;
        bool* pFlagC;
        BSScrapArray<NiNode*>* pClones;

        BSContainer::ForEachResult operator()(NiNode* apChild) const {
            NiNode* pClone = pThis->DoClone(apChild, *pFlagB | *pFlagA, *pFlagC);
            if (pClone) {
                pClones->Add(pClone);
            }
            return BSContainer::kContinue;
        }
    };
}

class NiNode : public NiAVObject {
public:
    // ForEachChild<lambda>, instantiated for the clone lambda (the lambda's name cannot be written).
    BSContainer::ForEachResult NiNode_ForEachChild_4(const BSDismember::CloneChildren& aFunctor) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x1402b8fa0
// NiNode::ForEachChild<<lambda_cca81bb2faf6195e0aeb7312a7cff533> >
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_4(const BSDismember::CloneChildren& aFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    uint32_t i = 0;
    do {
        if (i >= m_kChildren.GetSize()) break;
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild) {
            NiNode* pNode = pChild->IsNode();
            if (pNode) {
                eResult = aFunctor(pNode);
            }
        }
        ++i;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}
}   // namespace f4m_1402b8fa0

// @f4 0x1402b9030
// NiNode::ForEachChild<<lambda_ccbfbb41d28ef79f0ca1f00730cf8188> >   ninode.inl:64
namespace f4m_1402b8eb0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_ba8e1b116edc8d46e41cf1772067fdd2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_5(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

namespace bhkUtilFunctions {
// bhkUtilFunctions::RemovePhysicsSubSystemFromWorld  // src: modding community (Buffout 4 PDB)
void bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(NiAVObject& object);
}

// _lambda_ba8e1b116edc8d46e41cf1772067fdd2_: takes the physics of each child out of the world (its type has no name in
// C++).
struct RemovePhysicsBa8e1b11 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        if (child->collisionObject.get()) {
            bhkUtilFunctions::bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(*child);
            removed = true;
        }
        return BSContainer::kContinue;
    }

    bool& removed;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_5<RemovePhysicsBa8e1b11>(RemovePhysicsBa8e1b11& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace f4m_1402b8eb0

// @f4 0x1402b90a0
// NiNode::ForEachChild<<lambda_ec2ceb6391c7248898396184d2381c55> >   ninode.inl:64
namespace f4m_1402b90b0 {
class BSFixedString;
class NiNode;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiExtraData : public NiRefObject
{
public:
    char cUnk10[0x8];
    unsigned int uiUnk18;  // 0x18
};

class NiObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;   // slot 2
    virtual NiNode* IsNode();        // slot 4 (overloads are laid out in reverse)
    virtual const NiNode* IsNode() const;  // slot 3
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET
{
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;                  // 0x08
    unsigned short m_usMaxSize;  // 0x10
    unsigned short m_usSize;     // 0x12
    unsigned short m_usESize;    // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

extern const BSFixedString BSDismembermentLimbExtraData_sTag;

struct DismemberTarget
{
    char cUnk00[0x8c];
    unsigned int uiUnk8C;  // 0x8C
};

// The BSDismember.cpp lambda: finds the child node tagged with the request's id.
struct lambda_ec2ceb6391c7248898396184d2381c55
{
    NiPointer<NiNode>& rspNode;           // 0x00 (captured by reference)
    const DismemberTarget* pRequest;  // 0x08
};

class NiNode : public NiAVObject
{
public:
    char cUnk10[0x120 - 0x10];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 0x120

    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;
};

// src: PC_PDB_2019 0x1402b90b0
template <>
BSContainer::ForEachResult NiNode::ForEachChild<lambda_ec2ceb6391c7248898396184d2381c55>(const lambda_ec2ceb6391c7248898396184d2381c55& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; eResult == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
    {
        NiAVObject* pChild = m_kChildren.m_pBase[i].m_pObject;
        if (pChild)
        {
            NiExtraData* pExtra = pChild->GetExtraData(BSDismembermentLimbExtraData_sTag);
            if (pExtra && pExtra->uiUnk18 == aFunctor.pRequest->uiUnk8C)
            {
                aFunctor.rspNode = pChild->IsNode();
                eResult = BSContainer::Stop;
            }
            else
                eResult = BSContainer::Continue;
        }
    }
    return eResult;
}
}   // namespace f4m_1402b90b0

// @f4 0x1402b9170
// ProcessLists::ForEachGlobalEffect<<lambda_5a24c1c7dd26af2f66e57343f115392e> >   processlists.h:504
namespace f4m_1402b9180 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_ForEach_5(void* sub, void* arg);
}

struct _1402b9180_AutoLock {
    BSSpinLock* lock;
    _1402b9180_AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~_1402b9180_AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct _LockedUpdater_1402b9180 {
    uint8_t pad00[0xf8];
    uint8_t sub[0x18];
    BSSpinLock lock;

    void UpdateMember_1402b9180(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTArray_ForEach_5.
// src: reasoned name
void _LockedUpdater_1402b9180::UpdateMember_1402b9180(void* arg) {
    _1402b9180_AutoLock guard(&lock);
    BSTArray_ForEach_5(sub, arg);
}
}   // namespace f4m_1402b9180

// @f4 0x1402b91f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:342
namespace f4m_1402b9200 {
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
}   // namespace f4m_1402b9200

// @f4 0x1402b9260
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:342
namespace f4m_1402b9270 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_2(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1402b9270

// @f4 0x1402b9380
// NiExtraDataContainer::GetOrCreate<<lambda_d9a627090533b6b215a545fe594d913f> >   niextradata.h:166
namespace f4m_1402b9390 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1402b9390
{
    explicit BSAutoWriteLock_1402b9390(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_1402b9390() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Object_1402b9390;

struct Registry_1402b9390
{
    Object_1402b9390** items;       // 0x00
    char pad08[0x18 - 0x8];
    BSReadWriteLock lock;           // 0x18

    Object_1402b9390* NiExtraDataContainer_GetOrCreate(const void* key, void* source);
};

int NiExtraDataContainer_FindIndex(Registry_1402b9390* self, const void* key) throw();
Object_1402b9390* lambda_d9a62709_op_call(void* source) throw();
void BSTArray_Add_4(Registry_1402b9390* self, Object_1402b9390* object) throw();
void NiExtraDataContainer_CheckLargeSize(Registry_1402b9390* self) throw();

Object_1402b9390* Registry_1402b9390::NiExtraDataContainer_GetOrCreate(const void* key, void* source)
{
    BSAutoWriteLock_1402b9390 guard(&lock);
    Object_1402b9390* result;
    int index = NiExtraDataContainer_FindIndex(this, key);
    if (index >= 0)
    {
        result = items[(uint32_t)index];
    }
    else
    {
        result = lambda_d9a62709_op_call(source);
        if (result)
        {
            BSTArray_Add_4(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace f4m_1402b9390

// @f4 0x1402b94d0
// NiObjectNET::GetOrCreateExtraData<<lambda_d2df51ce9537fbecbbfdb845f8fa2967> >   niobjectnet.h:107
namespace f4m_1402b94e0 {
struct SubMap_1402b94e0 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1402b94e0* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_1402b94e0* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_2(SubMap_1402b94e0* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_1402b94e0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1402b94e0 {
    void* lock;
    AutoWriteLock_1402b94e0(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_1402b94e0() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_1402b94e0 {
    uint32_t prev;
    AutoTag_1402b94e0(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_1402b94e0() {
        etMemContextS = prev;
    }
};

struct Handler_1402b94e0 {
    uint64_t unk00[4];
    SubMap_1402b94e0* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler_1402b94e0::Dispatch(void* a2, void* a3) {
    AutoTag_1402b94e0 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_1402b94e0(), sizeof(SubMap_1402b94e0), 0, false);
        SubMap_1402b94e0* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock_1402b94e0 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_1402b94e0(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_2(subMap, a2, a3);
}
}   // namespace f4m_1402b94e0

// @f4 0x1402b9610
// NiObjectNET::GetOrCreateExtraData<<lambda_d9a627090533b6b215a545fe594d913f> >   niobjectnet.h:107
namespace f4m_1402b9620 {
struct SubMap_1402b9620 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1402b9620* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_1402b9620* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate(SubMap_1402b9620* sub, void* a2, void* a3);

extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_1402b9620() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1402b9620 {
    void* lock;
    AutoWriteLock_1402b9620(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_1402b9620() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_1402b9620 {
    uint32_t prev;
    AutoTag_1402b9620(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag_1402b9620() { etMemContextS = prev; }
};

struct Handler_1402b9620 {
    uint64_t unk00[4];
    SubMap_1402b9620* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_1402b9620::Dispatch(void* a2, void* a3) {
    AutoTag_1402b9620 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_1402b9620(), sizeof(SubMap_1402b9620), 0, false);
        SubMap_1402b9620* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_1402b9620 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_1402b9620(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate(subMap, a2, a3);
}
}   // namespace f4m_1402b9620

// @f4 0x1402b9750
// NiObjectNET::GetOrCreateExtraData<<lambda_fef31736fd0079ba2887beabe31d8ba2> >   niobjectnet.h:107
namespace f4m_1402b9760 {
struct SubMap_1402b9760 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1402b9760* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_1402b9760* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_3(SubMap_1402b9760* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_1402b9760() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1402b9760 {
    void* lock;
    AutoWriteLock_1402b9760(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_1402b9760() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_1402b9760 {
    uint32_t prev;
    AutoTag_1402b9760(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag_1402b9760() { etMemContextS = prev; }
};

struct Handler_1402b9760 {
    uint64_t unk00[4];
    SubMap_1402b9760* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_1402b9760::Dispatch(void* a2, void* a3) {
    AutoTag_1402b9760 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_1402b9760(), sizeof(SubMap_1402b9760), 0, false);
        SubMap_1402b9760* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_1402b9760 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_1402b9760(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_3(subMap, a2, a3);
}
}   // namespace f4m_1402b9760

// @f4 0x1402b9890
// NiObjectNET::GetOrCreateExtraDataType<BSDismembermentExtraData>   niobjectnet.h:127
namespace f4m_1402b98a0 {
extern uint8_t BSDismembermentExtraData_sTag[];
extern void NiObjectNET_GetOrCreateExtraData_3(uint64_t, uint64_t, uint64_t);

void NiObjectNET_GetOrCreateExtraDataType(uint64_t argument1)
{
  uint64_t* buffer;
  {
    uint64_t storage;
    buffer = &storage;
  }

  return NiObjectNET_GetOrCreateExtraData_3(argument1, (uint64_t)BSDismembermentExtraData_sTag, (uint64_t)buffer);
}
}   // namespace f4m_1402b98a0

// @f4 0x1402b98b0
// NiObjectNET::GetOrCreateExtraDataType<BSDismember::BSShaderDismembermentExtraData>   niobjectnet.h:127
namespace f4m_1402b98c0 {
extern uint8_t BSDismember_BSShaderDismembermentExtraData_sTag[];
extern void NiObjectNET_GetOrCreateExtraData_2(uint64_t, uint64_t, uint64_t);

void NiObjectNET_GetOrCreateExtraDataType_2(uint64_t argument1)
{
  uint64_t* buffer;
  {
    uint64_t storage;
    buffer = &storage;
  }

  return NiObjectNET_GetOrCreateExtraData_2(argument1, (uint64_t)BSDismember_BSShaderDismembermentExtraData_sTag, (uint64_t)buffer);
}
}   // namespace f4m_1402b98c0

// @f4 0x1402ba1d0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<Ni   bstbtree.h:507
namespace f4m_1402ba1e0 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_3(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_3(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1402ba1e0

// @f4 0x1402ba270
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectAren   bstbtree.h:507
namespace f4m_1402ba280 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_4(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_2(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_4(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1402ba280

// @f4 0x1402ba310
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:962
namespace f4m_1402ba320 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1402ba320

// @f4 0x1402ba3d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:962
namespace f4m_1402ba3e0 {
struct OwnedObject;
struct PoolEntryObject_1402ba3e0;
struct VisitOwner;

void FinalizeDismembermentForActor_f(uint32_t* key, VisitOwner* owner);
void FinalizeDismembermentData_dtor(PoolEntryObject_1402ba3e0* object);
void MemoryManager_Deallocate(uint64_t*, OwnedObject*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolEntry_1402ba3e0 {
    uint32_t key;
    uint32_t unk04;
    PoolEntryObject_1402ba3e0* object;
    int64_t handle;
};

struct PoolTable_1402ba3e0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry_1402ba3e0* entries;
};

int BSTScatterTableBase_KillTable_2(PoolTable_1402ba3e0* self, void* unused, bool freeAll)
{
    PoolEntry_1402ba3e0* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->handle != 0)
            {
                PoolEntryObject_1402ba3e0* object = entry->object;
                uint32_t key = entry->key;
                FinalizeDismembermentForActor_f(&key, (VisitOwner*)object);
                if (object != nullptr)
                {
                    FinalizeDismembermentData_dtor(object);
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)object, 0);
                }
                entry->handle = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            PoolEntry_1402ba3e0* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_1402ba3e0

// @f4 0x1402ba4e0
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc   bstbtree.h:966
namespace f4m_1402ba4f0 {
// B-tree lookup: binary search on the key hashes of a node's 6 keys, then
// descend into the matching child until a leaf or a hit.
// src: reasoned name (B-tree node with keys[6], children[7], keyCount).
struct Node
{
    uint64_t keys[6];
    Node* children[7];
    uint32_t keyCount;
};

extern uint64_t BSFixedString_QString(const uint64_t& key);

bool BSTBTreePolicy_Search(Node* node, const uint64_t& key)
{
    do
    {
        uint32_t count = node->keyCount;
        uint32_t lo = 0;
        uint32_t hi = count;
        while (lo < hi)
        {
            uint32_t mid = (lo + hi) >> 1;
            uint64_t keyHash = BSFixedString_QString(key);
            if (keyHash <= BSFixedString_QString(node->keys[mid]))
                hi = mid;
            else
                lo = mid + 1;
        }
        if (hi < count && node->keys[hi] == key)
            return true;
        node = node->children[hi];
    } while (node);
    return false;
}
}   // namespace f4m_1402ba4f0

// @f4 0x1402ba5a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:438
namespace f4m_1402ba5b0 {
struct ScatterEntry_1402ba5b0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1402ba5b0* next;

    ScatterEntry_1402ba5b0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1402ba5b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1402ba5b0;
extern ScatterEntry_1402ba5b0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1402ba5b0* table, ScatterEntry_1402ba5b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1402ba5b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402ba5b0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1402ba5b0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1402ba5b0::InsertEntry(ScatterEntry_1402ba5b0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402ba5b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402ba5b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402ba5b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1402ba5b0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1402ba5b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402ba5b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402ba5b0), entry, sizeof(ScatterEntry_1402ba5b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402ba5b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402ba5b0

// @f4 0x1402ba710
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObject   bstbtree.h:280
namespace f4m_1402ba720 {
void BSTBTreePolicy_InsertEntryAtRoot_2(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot_2(first, second, third, fourth, 1);
}
}   // namespace f4m_1402ba720

// @f4 0x1402ba730
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<NiPointer<   bstbtree.h:251
namespace f4m_1402ba740 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_1402ba740

// @f4 0x1402ba750
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1058
namespace f4m_1402ba760 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1402ba760

// @f4 0x1402ba7e0
// BSVisit::TraverseScenegraphAVObjects<<lambda_ab6f60cbc39b9cd0dc5a8242edfda9a3> >   bsnodevisitation.h:431
namespace f4m_1402ba7f0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_ab6f60cb_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_ab6f60cb_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402ba7f0

// @f4 0x1402ba8b0
// BSVisit::TraverseScenegraphAVObjects<<lambda_ff08384228dd0cc010a0f640ff5d3bc0> >   bsnodevisitation.h:431
namespace f4m_1402ba8c0 {
struct NiNode;
struct BSGeometry;
struct BSGeometrySegmentData;

// NiAVObject  // src: PDB 1.10.155
struct NiAVObject
{
    virtual void dtr() {}
    virtual void DeleteThis() {}
    virtual void* GetRTTI() { return nullptr; }
    virtual const NiNode* IsNode() { return nullptr; }
    virtual NiNode* IsNode_2() { return nullptr; }          // vtable +0x20
    virtual void* IsSwitchNode() { return nullptr; }
    virtual void* IsFadeNode() { return nullptr; }
    virtual void* IsMultiBoundNode() { return nullptr; }
    virtual BSGeometry* IsGeometry() { return nullptr; }    // vtable +0x40

    char pad0[0x8];
    BSFixedString m_kName;   // 0x10
};

// NiPointer<NiAVObject>  // src: PDB 1.10.155
struct NiChildPointer
{
    NiAVObject* m_pObject;
};

// NiTObjectArray<NiPointer<NiAVObject> >  // src: PDB 1.10.155
struct NiChildArray
{
    void* vftable;                    // 0x00
    NiChildPointer* m_pBase;          // 0x08
    unsigned short m_usMaxSize;       // 0x10
    unsigned short m_usSize;          // 0x12
};

// NiNode  // src: PDB 1.10.155
struct NiNode
{
    void* vftable;
    char pad0[0x118];
    NiChildArray m_kChildren;   // 0x120
};

// BSGeometry  // src: PDB 1.10.155
struct BSGeometry
{
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual BSGeometrySegmentData* GetSegmentData() { return nullptr; }   // vtable +0x1d8
};

// BSGeometrySegmentData::DisableAllSegments  // src: PDB 1.10.155
void BSGeometrySegmentData_DisableAllSegments(BSGeometrySegmentData* apSegmentData);

// FixedStrings::strLimbNodeName  // src: PDB 1.10.155
extern BSFixedString FixedStrings_strLimbNodeName;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVC_Continue = 0,   // src: reasoned
        BSVC_Abort = 1,      // src: reasoned
    };
}

// Visitor functor of the dismembered-limb pass  // src: PDB 1.10.155
struct LimbDismemberVisitor;

// BSVisit::TraverseScenegraphAVObjects<<lambda_ff08384228dd0cc010a0f640ff5d3bc0> >  // src: PC_PDB_2019 0x1402ba8c0
BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_2(NiAVObject* apAVObject, const LimbDismemberVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::BSVC_Continue;
    if (apAVObject != nullptr && apAVObject->m_kName.pData != FixedStrings_strLimbNodeName.pData) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry != nullptr) {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData != nullptr)
                BSGeometrySegmentData_DisableAllSegments(pSegmentData);
        }

        NiNode* pNode = apAVObject->IsNode_2();
        if (pNode != nullptr) {
            unsigned int uiChildCount = pNode->m_kChildren.m_usSize;
            for (unsigned int uiIndex = 0; uiIndex < uiChildCount; ++uiIndex) {
                if (eResult == BSVisit::BSVC_Abort)
                    break;
                NiChildPointer* pChildren = pNode->m_kChildren.m_pBase;
                NiAVObject* pChild = pChildren[uiIndex].m_pObject;
                eResult = BSVisit_TraverseScenegraphAVObjects_2(pChild, visitor);
            }
        }
    }
    return eResult;
}
}   // namespace f4m_1402ba8c0

// @f4 0x1402ba9a0
// BSVisit::TraverseScenegraphGeometries<<lambda_10018551551fa7af56a4dfb04ae0c037> >   bsnodevisitation.h:165
namespace f4m_1402ba9b0 {
struct Node_1402ba9b0;
struct Leaf_1402ba9b0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402ba9b0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402ba9b0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402ba9b0* AsLeaf();
};

struct Node_1402ba9b0 {
    uint8_t unk00[0x128];
    Object_1402ba9b0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_10018551_op_call(void* visitor, Leaf_1402ba9b0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_1402ba9b0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402ba9b0* leaf = object->AsLeaf()) {
            result = lambda_10018551_op_call(visitor, leaf);
        } else if (Node_1402ba9b0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402ba9b0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402ba9b0

// @f4 0x1402baa60
// BSVisit::TraverseScenegraphGeometries<<lambda_4d6011aee5b7270193f9271f4ea4517b> >   bsnodevisitation.h:165
namespace f4m_1402baa70 {
struct Node_1402baa70;
struct Leaf_1402baa70;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402baa70 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402baa70* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402baa70* AsLeaf();
};

struct Node_1402baa70 {
    uint8_t unk00[0x128];
    Object_1402baa70** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_4d6011ae_op_call(void* visitor, Leaf_1402baa70* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_5(Object_1402baa70* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402baa70* leaf = object->AsLeaf()) {
            result = lambda_4d6011ae_op_call(visitor, leaf);
        } else if (Node_1402baa70* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402baa70* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_5(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402baa70

// @f4 0x1402bab20
// BSVisit::TraverseScenegraphGeometries<<lambda_a2c6cc6ddfa0aef14a4c85d9d3bee481> >   bsnodevisitation.h:165
namespace f4m_1402babf0 {
struct Node_1402babf0;
struct Leaf_1402babf0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402babf0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402babf0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402babf0* AsLeaf();
};

struct Node_1402babf0 {
    uint8_t unk00[0x128];
    Object_1402babf0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_c4d368fb_op_call(void* visitor, Leaf_1402babf0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_1402babf0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402babf0* leaf = object->AsLeaf()) {
            result = lambda_c4d368fb_op_call(visitor, leaf);
        } else if (Node_1402babf0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402babf0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402babf0

// @f4 0x1402babe0
// BSVisit::TraverseScenegraphGeometries<<lambda_aac0128220521136ed79ddbc55276dc7> >   bsnodevisitation.h:165
namespace f4m_1402bab30 {
struct Node_1402bab30;
struct Leaf_1402bab30;

class Object_1402bab30 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1402bab30* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_1402bab30* unk40();
};

struct Leaf_1402bab30 {
    uint8_t field00[0x108];
    uint64_t flags;                 
};

struct Node_1402bab30 {
    uint8_t field00[0x128];
    Object_1402bab30** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

int BSVisit_TraverseScenegraphGeometries_9(Object_1402bab30* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402bab30* leaf = object->unk40()) {
            leaf->flags |= 0x100000;
        } else if (Node_1402bab30* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402bab30* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_9(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bab30

// @f4 0x1402baca0
// BSVisit::TraverseScenegraphGeometries<<lambda_c4d368fb115d43ec64084b4c0a1b94d3> >   bsnodevisitation.h:165
namespace f4m_1402bacb0 {
struct Node_1402bacb0;
struct Leaf_1402bacb0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402bacb0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402bacb0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402bacb0* AsLeaf();
};

struct Node_1402bacb0 {
    uint8_t unk00[0x128];
    Object_1402bacb0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_d62e5c9d_op_call(void* visitor, Leaf_1402bacb0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_4(Object_1402bacb0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402bacb0* leaf = object->AsLeaf()) {
            result = lambda_d62e5c9d_op_call(visitor, leaf);
        } else if (Node_1402bacb0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402bacb0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_4(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bacb0

// @f4 0x1402bad60
// BSVisit::TraverseScenegraphGeometries<<lambda_d62e5c9d84baf54e733222dd13df1e07> >   bsnodevisitation.h:165
namespace f4m_1402bad70 {
struct Node_1402bad70;
struct Leaf_1402bad70;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402bad70 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402bad70* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402bad70* AsLeaf();
};

struct Node_1402bad70 {
    uint8_t unk00[0x128];
    Object_1402bad70** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_d67a0c70_op_call(void* visitor, Leaf_1402bad70* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_6(Object_1402bad70* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402bad70* leaf = object->AsLeaf()) {
            result = lambda_d67a0c70_op_call(visitor, leaf);
        } else if (Node_1402bad70* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402bad70* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_6(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bad70

// @f4 0x1402bae20
// BSVisit::TraverseScenegraphGeometries<<lambda_d67a0c70e8ba6781a77f578688013da6> >   bsnodevisitation.h:165
namespace f4m_1402bae30 {
struct Node_1402bae30;
struct Leaf_1402bae30;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402bae30 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402bae30* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402bae30* AsLeaf();
};

struct Node_1402bae30 {
    uint8_t unk00[0x128];
    Object_1402bae30** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_a2c6cc6d_op_call(void* visitor, Leaf_1402bae30* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_7(Object_1402bae30* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402bae30* leaf = object->AsLeaf()) {
            result = lambda_a2c6cc6d_op_call(visitor, leaf);
        } else if (Node_1402bae30* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402bae30* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_7(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bae30

// @f4 0x1402baee0
// BSVisit::TraverseScenegraphGeometries<<lambda_e74b430e2a980466f22f9ed28213d61e> >   bsnodevisitation.h:165
namespace f4m_1402baef0 {
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiRTTI;

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

// NiObjectNET (0x10-0x27) and NiAVObject (0x28-0x11F) fields; this function reads none of them.
class NiAVObject : public NiObject {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T> {};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace BSSkin {
class Instance {
public:
    void MakeBonesReal();
};
} // namespace BSSkin

class BSGeometry : public NiAVObject {
public:
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    NiPointer<BSSkin::Instance> spSkinInstance;
};

namespace BSVisit {

enum BSVisitControl {
    BS_VISIT_CONTINUE = 0,
    BS_VISIT_STOP = 1,
};

// <lambda_e74b430e2a980466f22f9ed28213d61e> (BSDismember.cpp): makes the bones of every skinned geometry real.
struct MakeBonesRealVisitor {
    BSVisitControl operator()(BSGeometry* apGeometry) const {
        if (apGeometry->spSkinInstance) {
            apGeometry->spSkinInstance->MakeBonesReal();
        }
        return BS_VISIT_CONTINUE;
    }
};

// BSVisit::TraverseScenegraphGeometries<<lambda_e74b430e2a980466f22f9ed28213d61e> >
// src: PC_PDB_2019 0x1402baef0
BSVisitControl BSVisit_TraverseScenegraphGeometries_8(NiAVObject* apAVObject, const MakeBonesRealVisitor& visitor) {
    BSVisitControl eControl = BS_VISIT_CONTINUE;
    if (apAVObject) {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry) {
            eControl = visitor(pGeometry);
        } else {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode) {
                const unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eControl != BS_VISIT_STOP; ++i) {
                    eControl = BSVisit_TraverseScenegraphGeometries_8(pNode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
    }
    return eControl;
}

} // namespace BSVisit
}   // namespace f4m_1402baef0

// @f4 0x1402bafb0
// BSVisit::TraverseScenegraphGeometries<<lambda_ecf340ccc69c197d70231ecf8f46f706> >   bsnodevisitation.h:165
namespace f4m_1402bafc0 {
struct Node_1402bafc0;
struct Leaf_1402bafc0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1402bafc0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1402bafc0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1402bafc0* AsLeaf();
};

struct Node_1402bafc0 {
    uint8_t unk00[0x128];
    Object_1402bafc0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_ecf340cc_op_call(void* visitor, Leaf_1402bafc0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_3(Object_1402bafc0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1402bafc0* leaf = object->AsLeaf()) {
            result = lambda_ecf340cc_op_call(visitor, leaf);
        } else if (Node_1402bafc0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1402bafc0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_3(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bafc0

// @f4 0x1402bb070
// BSVisit::TraverseScenegraphNPCollision<<lambda_0f436a40056a8ce3e0d38e8a551aa87c> >   bsnodevisitation.h:241
namespace f4m_1402bb080 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_0f436a40_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_0f436a40_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb080

// @f4 0x1402bb150
// BSVisit::TraverseScenegraphNPCollision<<lambda_39606f33752cbc1e94d82c1074e3a318> >   bsnodevisitation.h:241
namespace f4m_1402bb160 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_39606f33_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_3(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_39606f33_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_3(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb160

// @f4 0x1402bb230
// BSVisit::TraverseScenegraphNPCollision<<lambda_452de65a62ce5b93e78b4dd5f0b60022> >   bsnodevisitation.h:241
namespace f4m_1402bb240 {
class NiNode;

class NiCollisionObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void* GetWorldObject();
};

// The functor run on every collision object of the tree.
struct CollisionVisitor {
    int lambda_96b1420a_op_call(NiCollisionObject* collision);
};

enum VisitControl {
    kVisitContinue,
    kVisitStop,
    kVisitSkipChildren
};

class NiAVObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual NiNode* IsNode();

    NiCollisionObject* GetCollisionObject() const {
        return *reinterpret_cast<NiCollisionObject* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100);
    }
};

// The child array of a node.
struct NiChildArray {
    const void* const* vtable;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;

    NiAVObject* GetAt(uint32_t index) const { return data[index]; }
};

class NiNode : public NiAVObject {
public:
    const NiChildArray& GetChildren() const {
        return *reinterpret_cast<const NiChildArray*>(reinterpret_cast<const uint8_t*>(this) + 0x120);
    }
};

// Visits the collision objects of a scene graph, depth first, until the visitor stops it.
int BSVisit_TraverseScenegraphNPCollision_2(NiAVObject* object, CollisionVisitor& visitor) {
    int result = kVisitContinue;
    if (object) {
        NiCollisionObject* collision = object->GetCollisionObject();
        if (collision && collision->GetWorldObject())
            result = visitor.lambda_96b1420a_op_call(collision);
        if (result == kVisitSkipChildren)
            result = kVisitContinue;
        else {
            NiNode* node = object->IsNode();
            if (node) {
                uint32_t count = node->GetChildren().size;
                for (uint32_t i = 0; i < count && result != kVisitStop; ++i)
                    result = BSVisit_TraverseScenegraphNPCollision_2(node->GetChildren().GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb240

// @f4 0x1402bb310
// BSVisit::TraverseScenegraphNPCollision<<lambda_8108fa60d972c1546897f129aad43f35> >   bsnodevisitation.h:241
namespace f4m_1402bb320 {
struct CollisionBody
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t flags;
    uint16_t unk44;
    uint16_t layer;
};

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void* GetBody();
};

CollisionBody* bhkNPCollisionObject_AccessBody(NiCollisionObject* object);

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();

    NiCollisionObject* GetCollisionObject() { return *reinterpret_cast<NiCollisionObject**>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

class NiNode : public NiAVObject
{
public:
    NiAVObject** GetChildren() { return *reinterpret_cast<NiAVObject***>(reinterpret_cast<uint8_t*>(this) + 0x128); }

    uint16_t GetChildCount() { return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x132); }
};

struct LayerVisitor
{
    uint32_t* layer;
};

// Clears flag 0x10000000 on every body in the tree whose layer differs from the visitor's; returns 1 to stop.
int BSVisit_TraverseScenegraphNPCollision_4(NiAVObject* object, LayerVisitor* visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (object)
    {
        NiCollisionObject* collision = object->GetCollisionObject();
        if (collision && collision->GetBody())
        {
            CollisionBody* body = bhkNPCollisionObject_AccessBody(collision);
            if (body && body->layer != *visitor->layer)
                body->flags &= ~0x10000000u;
        }
        NiNode* node = object->IsNode();
        if (node)
        {
            uint32_t count = node->GetChildCount();
            for (; i < count; ++i)
            {
                if (result == 1)
                    break;
                NiAVObject* child = node->GetChildren()[i];
                result = BSVisit_TraverseScenegraphNPCollision_4(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb320

// @f4 0x1402bb3f0
// BSVisit::TraverseScenegraphNPCollision<<lambda_96b1420aa18b3190d18505acb7f0680e> >   bsnodevisitation.h:241
namespace f4m_1402bb400 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_452de65a_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_5(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_452de65a_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_5(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb400

// @f4 0x1402bb4d0
// BSVisit::TraverseScenegraphNodes<<lambda_9a7bc4a35043f3aeb7d8932be76fc204> >   bsnodevisitation.h:92
namespace f4m_1402bb4e0 {
// BSVisit_TraverseScenegraphNodes: walks a scene graph depth first. Each node is handed to lambda_9a7bc4a3_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_9a7bc4a3_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_9a7bc4a3_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb4e0

// @f4 0x1402bb590
// BSVisit::TraverseScenegraphNodes<<lambda_9eb2dc373e933b6800e94422b7ffb609> >   bsnodevisitation.h:92
namespace f4m_1402bb5a0 {
// BSVisit_TraverseScenegraphNodes_2: walks a scene graph depth first. Each node is handed to lambda_9eb2dc37_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_9eb2dc37_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_2(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_9eb2dc37_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_2(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb5a0

// @f4 0x1402bb790
// BSScrapArray<NiNode *>::BSScrapArray<NiNode *>   bsscraparray.inl:23
namespace f4m_1402bb7a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402bb7a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402bb7a0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1402bb7a0* Cls1402bb7a0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402bb7a0

// @f4 0x1402bb7c0
// BSTArray<BSDismember::DismemberCSData *,BSTArrayHeapAllocator>::BSTArray<BSDismember::DismemberCSData *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402bb7d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402bb7d0

// @f4 0x1402bb7e0
// BSTArray<NiNode *,BSScrapArrayAllocator>::BSTArray<NiNode *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1402bb7f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402bb7f0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402bb7f0* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1402bb7f0* Cls1402bb7f0::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402bb7f0

// @f4 0x1402bb810
// BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:56
namespace f4m_1402bb820 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const DAT_142c6b140[];
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayForC0ByteEntries(uint8_t* fields, uint32_t count) {
    BSTAlignedHeapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c6b140, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0xc0);
    return fields;
}
}   // namespace f4m_1402bb820

// @f4 0x1402bb870
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402bb880 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402bb880

// @f4 0x1402bb920
// BSTBTree<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<NiPointer<bhkNPCollisionObject>,   bstbtree.h:1212
namespace f4m_1402bb930 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bb930

// @f4 0x1402bb970
// BSTBTree<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:1212
namespace f4m_1402bb980 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_2(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bb980

// @f4 0x1402bb9c0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<NiPointer<bhkNPColli   bstbtree.h:212
namespace f4m_1402bb9d0 {
struct ScratchAllocator
{
    void* heap;
};

struct ScratchBlock
{
    ScratchBlock*& Next()
    {
        return *reinterpret_cast<ScratchBlock**>(reinterpret_cast<uint8_t*>(this) + 0x30);
    }

    uint32_t& UsedCount()
    {
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }
};

void BSTObjectArenaScrapAllocBase_ctor(ScratchAllocator* allocator);
ScratchBlock* BSTObjectArenaScrapAlloc_Allocate(ScratchAllocator* allocator, uint32_t bytes);

struct ScratchBuffer
{
    ScratchAllocator allocator;
    uint32_t count;
    uint32_t capacity;
    ScratchBlock* first;
    ScratchBlock* current;

    ScratchBuffer();
    ScratchBuffer* BSTBTreePolicy_ctor();
};

inline ScratchBuffer::ScratchBuffer()
{
    BSTObjectArenaScrapAllocBase_ctor(&allocator);
    capacity = 6;
    count = 0;
    first = 0;
    current = 0;
    ScratchBlock* block = BSTObjectArenaScrapAlloc_Allocate(&allocator, 0x80);
    block->UsedCount() = 0;
    block->Next() = 0;
    first = block;
}

ScratchBuffer* ScratchBuffer::BSTBTreePolicy_ctor()
{
    this->ScratchBuffer::ScratchBuffer();
    return this;
}
}   // namespace f4m_1402bb9d0

// @f4 0x1402bba10
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:212
namespace f4m_1402bba20 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_2(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bba20

// @f4 0x1402bbac0
// BSTHashMapBase<BSTHashMapTraits<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhk   bsthashmap.h:151
namespace f4m_1402bbad0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bbad0

// @f4 0x1402bbb10
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,unsigned int,BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapTraits<BSFi   bsthashmap.h:151
namespace f4m_1402bbb20 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_2(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bbb20

// @f4 0x1402bbbe0
// BSTPoint3<float,BSTPointDefaultOps<float> >::BSTPoint3<float,BSTPointDefaultOps<float> >   bstpoint3.h:36
namespace f4m_1402bbbf0 {
uint64_t BSTPoint3_ctor(uint64_t value)
{
    return value;
}
}   // namespace f4m_1402bbbf0

// @f4 0x1402bbbf0
// BSTPoint3Base<float>::BSTPoint3Base<float>   bstpointbase.h:36
namespace f4m_1402bbc00 {
struct S { float a; float b; float c; };
S* BSTPoint3Base_ctor(S* self, float x, float y, float z)
{
    self->a = x;
    self->b = y;
    self->c = z;
    return self;
}
}   // namespace f4m_1402bbc00

// @f4 0x1402bbc10
// BSTPoint3Base<float>::BSTPoint3Base<float>   bstpointbase.h:35
namespace f4m_1402bbc20 {
// Returns the object itself.
void* BSTPoint3Base_ctor_2(void* self) { return self; }
}   // namespace f4m_1402bbc20

// @f4 0x1402bbc20
// BSTScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8   bstscattertable.h:1591
namespace f4m_1402bbc30 {
struct TableSentinel;
// The marker that ends every chain of an empty table.
extern const TableSentinel DAT_1436e01ac;

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    ScatterTableState* BSTScatterTable_ctor();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    const TableSentinel* sentinel;
    uint64_t unk18;
    void* entries;
};

// Sets the table up empty and returns it.
ScatterTableState* ScatterTableState::BSTScatterTable_ctor()
{
    capacity = 0;
    free = 0;
    good = 0;
    sentinel = &DAT_1436e01ac;
    entries = 0;
    return this;
}
}   // namespace f4m_1402bbc30

// @f4 0x1402bbc40
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1004
namespace f4m_1402bbc50 {
extern uint8_t DAT_1436e01ac;
// src: reasoned — initializes empty string-buffer storage and its default data
// pointer.
void *InitializeDefaultStringBuffer(void *buffer) {
  uint8_t *data = static_cast<uint8_t *>(buffer);
  *reinterpret_cast<uint64_t *>(data + 4) = 0;
  *reinterpret_cast<uint32_t *>(data + 0xC) = 0;
  *reinterpret_cast<void **>(data + 0x10) = &DAT_1436e01ac;
  *reinterpret_cast<uint64_t *>(data + 0x20) = 0;
  return buffer;
}
}   // namespace f4m_1402bbc50

// @f4 0x1402bbc60
// BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *>::BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointe   handletypes.h:141
namespace f4m_1402bbc70 {
// src: REASONED initializes two fields from separate caller-provided inputs.
uint8_t* CopyInputsToDwordAt0AndQwordAt8(uint8_t* fields, const uint32_t* first, const uint64_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    *reinterpret_cast<uint64_t*>(fields + 8) = second[0];
    return fields;
}
}   // namespace f4m_1402bbc70

// @f4 0x1402bbc70
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUnt   bstscattertable.h:70
namespace f4m_1402bbc80 {
// src: REASONED initializes one value field and the fields supplied through both input pointers.
uint8_t* InitializeThreeInputsAt0And10And8(uint8_t* fields, uintptr_t value, const uint32_t* first, const uintptr_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    const uintptr_t extra = second[0];
    *reinterpret_cast<uint64_t*>(fields + 16) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = extra;
    return fields;
}
}   // namespace f4m_1402bbc80

// @f4 0x1402bbc90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage> >::BSTScatterTableHeapAlloca   bstscattertable.h:1660
namespace f4m_1402bbca0 {
// Returns the object itself.
void* BSTScatterTableHeapAllocator_ctor(void* self) { return self; }
}   // namespace f4m_1402bbca0

// @f4 0x1402bbca0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:726
namespace f4m_1402bbcb0 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x4];
	unsigned __int64 u4;
	unsigned int uc;
	void** pVtable10;
};
#pragma pack(pop)
extern void* DAT_1436e01ac[];

Object* BSTScatterTableKernel_ctor(Object* apThis)
{
	apThis->u4 = 0;
	apThis->uc = 0;
	apThis->pVtable10 = DAT_1436e01ac;
	return apThis;
}
}   // namespace f4m_1402bbcb0

// @f4 0x1402bbcc0
// BSTScrapSet<NiPointer<bhkNPCollisionObject> >::BSTScrapSet<NiPointer<bhkNPCollisionObject> >   bstscrapset.h:48
namespace f4m_1402bbcd0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bbcd0

// @f4 0x1402bbe20
// BSTLocklessQueue::PtrMultiProdCons<BGSDismembermentManager::DismemberState,256,0>::PtrMultiProdCons<BGSDismembermentManager::DismemberState,256,0>   bstlocklessqueue.h:193
namespace f4m_1402bbe30 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace f4m_1402bbe30

// @f4 0x1402bbe60
// BSTAlignedHeapArrayAllocator<16>::Allocator::Allocator   bstalignedheaparrayallocator.h:118
namespace f4m_1402bbe70 {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* apThis);

void* BSTAlignedHeapArrayAllocator_Allocator_ctor(void* apThis)
{
	BSTAlignedHeapArrayAllocatorBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1402bbe70

// @f4 0x1402bbeb0
// BSDismembermentExtraData::BSDismembermentExtraData   bsdismember.h:491
namespace f4m_1402bbec0 {
uint64_t NiExtraData_ctor();
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t NiExtraData_SetName(uint64_t, uint64_t);

extern unsigned char DAT_142c6b2d8[];
extern unsigned char BSDismembermentExtraData_sTag[];

uint64_t BSDismembermentExtraData_ctor(uint64_t arg1)
{
    NiExtraData_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6b2d8);
    uint64_t loopValue1 = arg1 + 0x18;
    uint32_t loopValue2 = 15;
    do {
        BSTArrayHeapAllocator_ctor(loopValue1);
        BSTArrayBase_ctor(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    NiExtraData_SetName(arg1, reinterpret_cast<uintptr_t>(BSDismembermentExtraData_sTag));
    return arg1;
}
}   // namespace f4m_1402bbec0

// @f4 0x1402bbf20
// BSShaderMaterialExtraData::BSShaderMaterialExtraData   bsshadermaterial.h:119
namespace f4m_1402bbf30 {
struct StringPoolEntry;

struct NiExtraData {
    const void* dispatch;
    uint32_t refCount;
    BSFixedString name;
};

struct BSShaderMaterialExtraData : NiExtraData {
    void* material;
};

extern const void* const DAT_142c6afd8[];
extern BSFixedString BSShaderMaterialExtraData_TagS;
NiExtraData* NiExtraData_ctor(NiExtraData* data);
void NiExtraData_SetName(NiExtraData* data, const BSFixedString& name);

// RTTI: BSShaderMaterialExtraData.
extern "C" BSShaderMaterialExtraData* BSShaderMaterialExtraData_ctor(BSShaderMaterialExtraData* data, void* material)
{
    NiExtraData_ctor(data);
    data->dispatch = DAT_142c6afd8;
    data->material = material;
    NiExtraData_SetName(data, BSShaderMaterialExtraData_TagS);
    return data;
}
}   // namespace f4m_1402bbf30

// @f4 0x1402bbf80
// BSDismember::BoneMapEntry::BoneMapEntry   bsdismember.cpp:198
namespace f4m_1402bbf90 {
void BSFixedString_ctor_2(void* apThis);

void* BSDismember_BoneMapEntry_ctor(void* apThis)
{
	BSFixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1402bbf90

// @f4 0x1402bbfa0
// BSDismember::BoneMapEntry::BoneMapEntry   bsdismember.cpp:196
namespace f4m_1402bbfb0 {
void BSFixedString_ctor(void*, int);

void* BSDismember_BoneMapEntry_ctor_2(void* apArg1)
{
    BSFixedString_ctor(apArg1, 0);
    return apArg1;
}
}   // namespace f4m_1402bbfb0

// @f4 0x1402bc090
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::EntryAccum   bstbtree.h:135
namespace f4m_1402bc0a0 {
uint64_t BSFixedString_ctor(uint64_t, uint32_t);

uint64_t BSTBTreePolicy_EntryAccum_ctor(uint64_t arg1)
{
    BSFixedString_ctor(arg1, 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    return arg1;
}
}   // namespace f4m_1402bc0a0

// @f4 0x1402bc320
// BSDismember::SeveredLimbData::SeveredLimbData
namespace f4m_1402bc330 {
struct Object
{
	volatile unsigned __int64 u0;
	char pad08[0x44];
	volatile unsigned int u4c;
	char pad50[0x3c];
	volatile unsigned int u8c;
};


Object* BSDismember_SeveredLimbData_ctor(Object* apThis)
{
	apThis->u4c = 0x3f800000;
	apThis->u0 = 0;
	apThis->u8c = 0x3f800000;
	return apThis;
}
}   // namespace f4m_1402bc330

// @f4 0x1402bc340
// hkQuaternionf::hkQuaternionf   hkquaternionf.h:60
namespace f4m_1402bc350 {
// Returns the object itself.
void* hkQuaternionf_ctor(void* self) { return self; }
}   // namespace f4m_1402bc350

// @f4 0x1402bc350
// hkTransformf::hkTransformf   hktransformf.inl:71
namespace f4m_1402bc360 {
struct FUN_1402bc360_Object;
void hkRotationf_set(FUN_1402bc360_Object* object, void* arg, const __m128* position);

// Reasoned: sets the position (0x30) then finishes the setup.
struct FUN_1402bc360_Object
{
    FUN_1402bc360_Object* hkTransformf_ctor(void* arg, const __m128* position);

    uint8_t unk00[0x30];
    __m128  position; // 0x30
};

FUN_1402bc360_Object* FUN_1402bc360_Object::hkTransformf_ctor(void* arg, const __m128* pos)
{
    position = *pos;
    hkRotationf_set(this, arg, pos);
    return this;
}
}   // namespace f4m_1402bc360

// @f4 0x1402bc380
// BSScrapArray<NiNode *>::~BSScrapArray<NiNode *>
namespace f4m_1402bc390 {
struct NiNode;  // NiNode
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NiNode*, BSScrapArrayAllocator>
struct NiNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiNodePtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1402bc390

// @f4 0x1402bc3b0
// BSTArray<BSDismember::DismemberCSData *,BSTArrayHeapAllocator>::~BSTArray<BSDismember::DismemberCSData *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402bc3c0 {
struct BSDismember_DismemberCSData;  // BSDismember::DismemberCSData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator>
struct BSDismember_DismemberCSDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDismember_DismemberCSDataPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402bc3c0

// @f4 0x1402bc3f0
// BSTArray<NiNode *,BSScrapArrayAllocator>::~BSTArray<NiNode *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1402bc400 {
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
}   // namespace f4m_1402bc400

// @f4 0x1402bc420
// BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_1402bc430 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefCounted_1402bc430
{
public:
    virtual void Unused();
    virtual void Destroy();         // vtable slot 1
    long refCount;                  // 0x08
};

struct Element_1402bc430
{
    RefCounted_1402bc430* object;   // 0x00
    char pad[0xb8];

    ~Element_1402bc430() throw()
    {
        RefCounted_1402bc430* obj = object;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            obj->Destroy();
    }
};

class Allocator_FUN_141b11790
{
public:
    ~Allocator_FUN_141b11790() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
    uint32_t pad;
};

struct Base_FUN_141b10fc0 : public BSTArrayBase
{
    ~Base_FUN_141b10fc0() throw();
};

class RefArray_FUN_1402bc430 : public Allocator_FUN_141b11790, public Base_FUN_141b10fc0
{
public:
    ~RefArray_FUN_1402bc430() throw();
};

RefArray_FUN_1402bc430::~RefArray_FUN_1402bc430() throw()
{
    Element_1402bc430* entry = static_cast<Element_1402bc430*>(data);
    if (entry)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                entry->~Element_1402bc430();
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1402bc430

// @f4 0x1402bc4a0
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402bc4b0 {
struct RefBase_1402bc4b0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1402bc4b0 { RefBase_1402bc4b0* obj; };

struct ScrapArr_1402bc4b0 {
    Elem_1402bc4b0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_4();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1402bc4b0::BSTArray_dtor_4() {
    Elem_1402bc4b0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1402bc4b0

// @f4 0x1402bc680
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0   bstbtree.h:237
namespace f4m_1402bc690 {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct Node {
    BSFixedString keys[6];
    void* children[7];
    uint32_t count;
};

struct FreeNode {
    uint64_t pad[6];
    FreeNode* next;
};

class Tree {
public:
    void Clear();
    uint64_t pad0;
    uint32_t field_8;
    uint32_t field_c;
    Node* root;
    FreeNode* freeList;
};

void BSTBTreePolicy_ClearNode_2(Tree* t, void** child, uint32_t* out, bool flag);
void BSTObjectArenaScrapAlloc_Deallocate(Tree* t, void* node);
void BSTObjectArenaScrapAllocBase_dtor(Tree* t);

void Tree::Clear()
{
    Node* r = root;
    if (r) {
        uint32_t c = r->count;
        if (c) {
            void** child = r->children;
            BSFixedString* key = r->keys;
            uint32_t out;
            do {
                BSTBTreePolicy_ClearNode_2(this, child, &out, true);
                key->~BSFixedString();
                ++child;
                ++key;
                --c;
            } while (c);
            BSTBTreePolicy_ClearNode_2(this, child, &out, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        field_c -= 6;
    }
    (&root)[0] = nullptr;
    for (FreeNode* fn = freeList; fn; ) {
        FreeNode* cur = fn;
        fn = fn->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
    }
    field_8 = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1402bc690

// @f4 0x1402bc790
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::~BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>   bstobjectarena.h:149
namespace f4m_1402bc7a0 {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A pointer that holds a reference to a Gamebryo object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    T* object;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject {
};
// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1402bc7a0
template <>
BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_1402bc7a0

// @f4 0x1402bc8a0
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::~BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>   bstobjectarena.h:149
namespace f4m_1402bc8b0 {
struct Slot56_1402bc8b0 {
    uint64_t f0, f1, f2, f3, f4, f5, f6;
};

struct Block_1402bc8b0 {
    Slot56_1402bc8b0 slots[0x380 / 0x38];
    Block_1402bc8b0* next;
};

struct BlockQueue_1402bc8b0 {
    Block_1402bc8b0* head;
    Block_1402bc8b0** tailPtr;
    Block_1402bc8b0* tail;
    Block_1402bc8b0* freeList;
    Slot56_1402bc8b0* writeCur;
    Slot56_1402bc8b0* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_1402bc8b0* blk);
    inline void pop_block() {
        Block_1402bc8b0* blk = head;
        Block_1402bc8b0* next = blk->next;
        if (blk == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(blk);
        head = next;
    }
    void BSTObjectArena_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_1402bc8b0::BSTObjectArena_dtor() {
    while (count != 0) {
        ++readCur;
        Slot56_1402bc8b0* end = reinterpret_cast<Slot56_1402bc8b0*>(&head->next);
        if (readCur >= end) {
            Block_1402bc8b0* next = *reinterpret_cast<Block_1402bc8b0**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_1402bc8b0* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_1402bc8b0* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_1402bc8b0

// @f4 0x1402bc9a0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::~BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>   bstobjectarena.h:149
namespace f4m_1402bc9b0 {
struct RefObj_1402bc9b0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_1402bc9b0 {
    RefObj_1402bc9b0* ptr;
    ~QueueElem_1402bc9b0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1402bc9b0 {
    QueueElem_1402bc9b0 items[16];
    QueuePage_1402bc9b0* next;
};

struct PagedQueue_1402bc9b0 {
    QueuePage_1402bc9b0* headPage;
    QueuePage_1402bc9b0** tailNextPtr;
    QueuePage_1402bc9b0* tailPage;
    QueuePage_1402bc9b0* freePages;
    QueueElem_1402bc9b0* writePtr;
    QueueElem_1402bc9b0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_1402bc9b0* queue, QueuePage_1402bc9b0* page);

inline void PagedQueue_1402bc9b0::ReleaseHeadPage(bool freeMem) {
    QueuePage_1402bc9b0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_1402bc9b0(PagedQueue_1402bc9b0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1402bc9b0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_1402bc9b0* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_1402bc9b0

// @f4 0x1402bcac0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1024
namespace f4m_1402bcad0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TableEntry
{
    uint32_t key;
    void* value;
    TableEntry* next;
};
void BSTScatterTableKernel_NoOpFunctor(const uint32_t* key, void** value);

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* endMarker;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_dtor();
};

inline void FreeTableEntries(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void ScatterTable::BSTScatterTableBase_dtor()
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeTableEntries(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeIndex = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeIndex = 0;
    }
}
}   // namespace f4m_1402bcad0

// @f4 0x1402bcc60
// BSTAlignedHeapArrayAllocator<16>::Allocator::~Allocator
namespace f4m_1402bcc70 {
extern "C" void BSTAlignedHeapArrayAllocatorBase_dtor(void* self);
// src: PC_PDB_2019 0x1402bcc70
void BSTAlignedHeapArrayAllocator_Allocator_dtor(void* self) { BSTAlignedHeapArrayAllocatorBase_dtor(self); }
}   // namespace f4m_1402bcc70

// @f4 0x1402bcc70
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::~AllocatorFunctor   bstalignedheaparrayallocator.h:83
namespace f4m_1402bcc80 {
// Object whose vtable is installed here (src: RTTI BSTArrayBase::IAllocatorFunctor).
struct BSTArrayBase_IAllocatorFunctor {
    const void* const* vtable;
};

// vtable of BSTArrayBase::IAllocatorFunctor (src: RTTI .?AUIAllocatorFunctor@BSTArrayBase@@)
extern const void* const DAT_142c496c8[];

// src: RTTI (constructor of BSTArrayBase::IAllocatorFunctor with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSTArrayBase_IAllocatorFunctor_1402bcc80(BSTArrayBase_IAllocatorFunctor* object)
{
    object->vtable = DAT_142c496c8;
}
}   // namespace f4m_1402bcc80

// @f4 0x1402bcc80
// BSDismembermentExtraData::~BSDismembermentExtraData   bsdismember.h:492
namespace f4m_1402bcc90 {
extern "C" void BSTArrayBase_dtor(void* base);        // BSTArrayBase::~BSTArrayBase
extern "C" void BSTArrayHeapAllocator_Deallocate(void* allocator);   // BSTArrayHeapAllocator::Deallocate
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
extern "C" void NiExtraData_dtor(void* object);      // NiExtraData::~NiExtraData

struct NiAVObject_1402bcc90 {
    virtual void unk00();
    virtual void Release();
    volatile long refCount;  // 0x08
};

struct LimbArray_1402bcc90 {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

class BSDismembermentExtraData {
public:
    virtual ~BSDismembermentExtraData();  // src: PC_PDB_2019 0x1402bcc90
    char basePad[0x10];                   // vftable at 0, NiExtraData part up to 0x18
    LimbArray_1402bcc90 limbs[16];        // 0x18, 16 * 0x18
};

// src: PC_PDB_2019 0x1402bcc90
BSDismembermentExtraData::~BSDismembermentExtraData()
{
    LimbArray_1402bcc90* array = limbs + 16;
    int index = 15;

    do {
        --array;
        NiAVObject_1402bcc90** buffer = static_cast<NiAVObject_1402bcc90**>(array->allocator.data);

        if (buffer != nullptr) {
            uint32_t count = array->base.size;
            if (count != 0) {
                uint64_t i = count;
                do {
                    NiAVObject_1402bcc90* object = *buffer;
                    if (object != nullptr) {
                        uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
                        if (newRefCount == 0)
                            object->Release();
                    }
                    ++buffer;
                } while (--i != 0);
            }
            BSTArrayHeapAllocator_Deallocate(&array->allocator);
            array->base.size = 0;
        }

        BSTArrayBase_dtor(&array->base);
        BSTArrayHeapAllocator_dtor(&array->allocator);
    } while (--index >= 0);

    NiExtraData_dtor(this);
}
}   // namespace f4m_1402bcc90

// @f4 0x1402bcd40
// BSShaderMaterialExtraData::~BSShaderMaterialExtraData   bsshadermaterial.h:125
namespace f4m_1402bcd50 {
extern "C" void* DAT_142c6afd8;
extern "C" void NiExtraData_dtor(void* self);

struct BSShaderMaterialExtraData_1402bcd50 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void BSShaderMaterialExtraData_dtor(BSShaderMaterialExtraData_1402bcd50* self)
{
    self->vtable = &DAT_142c6afd8;
    void* p = self->unk18;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void (*Deleter)(void*, int);
        Deleter fn = reinterpret_cast<Deleter>(vtbl[0]);
        fn(p, 1);
    }
    self->unk18 = nullptr;
    NiExtraData_dtor(self);
}
}   // namespace f4m_1402bcd50

// @f4 0x1402bd0e0
// BSDismember::SeveredLimbData::~SeveredLimbData
namespace f4m_1402bd0f0 {
// A reference-counted object that deletes itself through its second virtual function.
struct RefObject1402bd0f0 {
    virtual void Unknown00();
    virtual void DeleteThis();

    long refCount;
};

// A counted reference; dropping the last one deletes the object.
struct RefPointer1402bd0f0 {
    ~RefPointer1402bd0f0();

    RefObject1402bd0f0* object;
};

RefPointer1402bd0f0::~RefPointer1402bd0f0()
{
    RefObject1402bd0f0* released = object;
    if (released && _InterlockedDecrement(&released->refCount) == 0)
        released->DeleteThis();
}
}   // namespace f4m_1402bd0f0

// @f4 0x1402bd100
// BSTPoint3<float,BSTPointDefaultOps<float> >::operator=
namespace f4m_1402bd110 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* BSTPoint3_op_assign(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;

    return dest;
}
}   // namespace f4m_1402bd110

// @f4 0x1402bd120
// BSTPoint3Base<float>::operator=   bstpointbase.inl:43
namespace f4m_1402bd130 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* BSTPoint3Base_op_assign(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;

    return dest;
}
}   // namespace f4m_1402bd130

// @f4 0x1402bd140
// NiPointer<BSShaderTextureSet>::operator=   nismartpointer.h:143
namespace f4m_1402bd150 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1402bd150

// @f4 0x1402bd180
// NiPointer<BSSubIndexTriShape>::operator=   nismartpointer.h:143
namespace f4m_1402bd190 {
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    volatile long referenceCount;
};

struct ObjectPtr {
    RefCountedObject* pointer;

    ObjectPtr& NiPointer_op_assign_2(const ObjectPtr& source);
};

ObjectPtr& ObjectPtr::NiPointer_op_assign_2(const ObjectPtr& source)
{
    RefCountedObject* replacement = source.pointer;
    RefCountedObject* previous = pointer;
    if (previous != replacement) {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        pointer = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            previous->DeleteThis();
    }
    return *this;
}
}   // namespace f4m_1402bd190

// @f4 0x1402bd1c0
// NiPointer<BSSubIndexTriShape>::operator=   nismartpointer.h:155
namespace f4m_1402bd1d0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_3(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1402bd1d0

// @f4 0x1402bd200
// NiPointer<bhkNPCollisionObject>::operator=   nismartpointer.h:143
namespace f4m_1402bd210 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_4(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1402bd210

// @f4 0x1402bd260
// BSDismember::BoneMapEntry::operator=   bsdismember.cpp:202
namespace f4m_1402bd270 {
void BSFixedString_op_assign(void* apThis);

void* BSDismember_BoneMapEntry_op_assign(void* apThis)
{
	BSFixedString_op_assign(apThis);
	return apThis;
}
}   // namespace f4m_1402bd270

// @f4 0x1402bd280
// BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry::operator=   bstscrapset.h:33
namespace f4m_1402bd290 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** BSTScrapSet_Entry_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1402bd290

// @f4 0x1402bd2c0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::operator=   bstbtree.h:144
namespace f4m_1402bd2d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A reference-counted pointer and a pointer-sized value; BSTBTreePolicy_EntryAccum_op_assign is its copy assignment: the pointer as a counted
// assignment written out (new reference taken before the old one is dropped), then the value.
struct PointerWithValuebd2d0
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08

	PointerWithValuebd2d0& BSTBTreePolicy_EntryAccum_op_assign(const PointerWithValuebd2d0& a_source);
};

PointerWithValuebd2d0& PointerWithValuebd2d0::BSTBTreePolicy_EntryAccum_op_assign(const PointerWithValuebd2d0& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
	return *this;
}
}   // namespace f4m_1402bd2d0

// @f4 0x1402bd310
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::operator=   bstbtree.h:144
namespace f4m_1402bd320 {
void BSFixedString_op_assign(void*);
void* BSTBTreePolicy_EntryAccum_op_assign_2(void* apArg1, void* apArg2)
{
    BSFixedString_op_assign(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1402bd320

// @f4 0x1402bd430
// NiPointer<BSGeometrySegmentData>::operator BSGeometrySegmentData *   nismartpointer.h:125
namespace f4m_1402bd440 {
uint64_t NiPointer_op_convert(const unsigned char* object)
{
    return *reinterpret_cast<const uint64_t*>(object);
}
}   // namespace f4m_1402bd440

// @f4 0x1402bd440
// NiPointer<BSShaderTextureSet>::operator BSShaderTextureSet *   nismartpointer.h:125
namespace f4m_1402bd450 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd450 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_convert_2(Owner_1402bd450* p) { return p->value; }
}   // namespace f4m_1402bd450

// @f4 0x1402bd450
// BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_1402bd460 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd460 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_op_arrow(Owner_1402bd460* p) { return p->value; }
}   // namespace f4m_1402bd460

// @f4 0x1402bd460
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_1402bd470 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd470 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTObjectArena_Iterator_op_arrow(Owner_1402bd470* p) { return p->value; }
}   // namespace f4m_1402bd470

// @f4 0x1402bd470
// BSTArrayConstIterator<NiPointer<BSSubIndexTriShape> >::operator*   bstarray.inl:1602
namespace f4m_1402bd480 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd480 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_op_times(Owner_1402bd480* p) { return p->value; }
}   // namespace f4m_1402bd480

// @f4 0x1402bd480
// BSTArrayIterator<BSDismember::DismemberCSData *>::operator*   bstarray.inl:1707
namespace f4m_1402bd490 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd490 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times(Owner_1402bd490* p) { return p->value; }
}   // namespace f4m_1402bd490

// @f4 0x1402bd490
// BSTArrayIterator<NiNode *>::operator*   bstarray.inl:1707
namespace f4m_1402bd4a0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd4a0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times_2(Owner_1402bd4a0* p) { return p->value; }
}   // namespace f4m_1402bd4a0

// @f4 0x1402bd4a0
// BSTArrayIterator<BSDismember::SeveredLimbData>::operator*   bstarray.inl:1707
namespace f4m_1402bd4b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd4b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times_3(Owner_1402bd4b0* p) { return p->value; }
}   // namespace f4m_1402bd4b0

// @f4 0x1402bd4b0
// BSTArrayIterator<NiPointer<BSSubIndexTriShape> >::operator*   bstarray.inl:1707
namespace f4m_1402bd4c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd4c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times_4(Owner_1402bd4c0* p) { return p->value; }
}   // namespace f4m_1402bd4c0

// @f4 0x1402bd4c0
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaScrapAlloc,32>::Iterator::operator*   bstobjectarena.h:517
namespace f4m_1402bd4d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd4d0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTObjectArena_Iterator_op_times(Owner_1402bd4d0* p) { return p->value; }
}   // namespace f4m_1402bd4d0

// @f4 0x1402bd4d0
// BSTArrayConstIterator<NiPointer<BSSubIndexTriShape> >::operator++   bstarray.inl:1627
namespace f4m_1402bd4e0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd4e0

// @f4 0x1402bd4e0
// BSTArrayIterator<BSDismember::DismemberCSData *>::operator++   bstarray.inl:1729
namespace f4m_1402bd4f0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd4f0

// @f4 0x1402bd4f0
// BSTArrayIterator<NiNode *>::operator++   bstarray.inl:1729
namespace f4m_1402bd500 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment_2(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd500

// @f4 0x1402bd500
// BSTArrayIterator<BSDismember::SeveredLimbData>::operator++   bstarray.inl:1729
namespace f4m_1402bd510 {
struct Object_1402bd510
{
    Object_1402bd510& BSTArrayIterator_op_increment_3();

    uint64_t value; // 0x00
};

// Advances the value by 0xc0 and returns the object.
Object_1402bd510& Object_1402bd510::BSTArrayIterator_op_increment_3()
{
    value += 0xc0;
    return *this;
}
}   // namespace f4m_1402bd510

// @f4 0x1402bd510
// BSTArrayIterator<NiPointer<BSSubIndexTriShape> >::operator++   bstarray.inl:1729
namespace f4m_1402bd520 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment_4(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd520

// @f4 0x1402bd520
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_1402bd530 {
// One block of a block chain; the next block follows the fixed-size payload.
// src: reasoned name (0x380-byte payload and a next link, as in BlockChain)
struct ChainBlock
{
    char payload[0x380];   // 0x000
    ChainBlock* next;      // 0x380
};

// A walk position: the current element and the block that holds it.
// src: reasoned name (BlockChain iterator)
struct ChainCursor
{
    char* pos;             // 0x00
    ChainBlock* block;     // 0x08
};

// Steps the cursor one element (0x38 bytes) forward, moving to the next block
// when the current one is exhausted.  src: reasoned name
ChainCursor* Advance(ChainCursor* cursor)
{
    ChainBlock* block = cursor->block;
    cursor->pos += 0x38;
    if (cursor->pos >= (char*)&block->next)
    {
        cursor->block = block->next;
        if (cursor->block != 0)
            cursor->pos = (char*)cursor->block;
    }
    return cursor;
}
}   // namespace f4m_1402bd530

// @f4 0x1402bd550
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaScrapAlloc,32>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_1402bd560 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy38ToBoundary700(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x38;
    const uintptr_t end = chunk + 0x700;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_1402bd560

// @f4 0x1402bd580
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:137
namespace f4m_1402bd590 {
// Reasoned: a writer that stores a value through the pointer it holds (a visitor callback; always continues).
struct FUN_1402bd590_Writer
{
    void** target;
    bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(void* unused, void* const* value);
};

bool FUN_1402bd590_Writer::BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(void* unused, void* const* value)
{
    *target = *value;
    return true;
}
}   // namespace f4m_1402bd590

// @f4 0x1402bd590
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::NoOpFunctor::operator()   bstbtree.h:113
namespace f4m_1402bd5a0 {
// Always reports the same state value.
int BSTBTreePolicy_NoOpFunctor_op_call()
{
    return 1;
}
}   // namespace f4m_1402bd5a0

// @f4 0x1402bd5a0
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::NoOpFunctor::operator()   bstbtree.h:113
namespace f4m_1402bd5b0 {
// BSTBTreePolicy_NoOpFunctor_op_call_2: returns the constant 1.
// src: reasoned â€” immediate-return shape.
int BSTBTreePolicy_NoOpFunctor_op_call_2(void* self) { return 1; }
}   // namespace f4m_1402bd5b0

// @f4 0x1402bd5b0
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::NoOpFunctor::operator()   bstbtree.h:114
namespace f4m_1402bd5c0 {
// Does nothing (an empty override or callback).
void BSTBTreePolicy_NoOpFunctor_op_call_3()
{
}
}   // namespace f4m_1402bd5c0

// @f4 0x1402bd5c0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402bd5d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1402bd5d0

// @f4 0x1402bd610
// BSTTuple<NiPointer<NiAVObject>,bool>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402bd620 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** BSTTuple_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402bd620
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd680
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::`scalar deleting destructor'
namespace f4m_1402bd690 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402bd690

// @f4 0x1402bd6d0
// BSDismembermentExtraData::`scalar deleting destructor'
namespace f4m_1402bd6e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSDismembermentExtraData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSDismembermentExtraData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSDismembermentExtraData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402bd6e0

// @f4 0x1402bd730
// BSDismembermentLimbExtraData::`scalar deleting destructor'
namespace f4m_1402bd740 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (BSDismembermentLimbExtraData, vtable slot 0 is its scalar deleting destructor)
class BSDismembermentLimbExtraData
{
public:
	virtual ~BSDismembermentLimbExtraData() { NiExtraData_dtor(this); }

	void* BSDismembermentLimbExtraData_scalar_deleting_destructor(unsigned int flags);
};

void* BSDismembermentLimbExtraData::BSDismembermentLimbExtraData_scalar_deleting_destructor(unsigned int flags)
{
	this->BSDismembermentLimbExtraData::~BSDismembermentLimbExtraData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1402bd740

// @f4 0x1402bd790
// BSShaderMaterialExtraData::`scalar deleting destructor'
namespace f4m_1402bd7a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6afd8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiExtraData_dtor(void*);

void* BSShaderMaterialExtraData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c6afd8;
    if (apArg1->m18 != 0)
    {
        apArg1->m18->vf0(1);
    }
    apArg1->m18 = 0;
    NiExtraData_dtor(apArg1);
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
}   // namespace f4m_1402bd7a0

// @f4 0x1402bd810
// BSDismember::BoneMapEntry::`scalar deleting destructor'
namespace f4m_1402bd820 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFixedString_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSDismember_BoneMapEntry_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSFixedString_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402bd820

// @f4 0x1402bd870
// BSDismember::DismemberCSData::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402bd880 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

uint8_t* BSDismember_DismemberCSData_scalar_deleting_destructor(uint8_t* object, unsigned int flags)
{
    NiRefObject* referenced = *reinterpret_cast<NiRefObject**>(object + 0x1f0);
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402bd880
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd8e0
// BGSDismembermentManager::DismemberState::`scalar deleting destructor'
namespace f4m_1402bd8f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSDismembermentManager_DismemberState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSDismembermentManager_DismemberState_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSDismembermentManager_DismemberState_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402bd8f0

// @f4 0x1402bd940
// BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402bd950 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** BSTScrapSet_Entry_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402bd950
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bd9b0
// FinalizeDismembermentData::`scalar deleting destructor'
namespace f4m_1402bd9c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FinalizeDismembermentData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FinalizeDismembermentData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    FinalizeDismembermentData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402bd9c0

// @f4 0x1402bda10
// BSDismember::SeveredLimbData::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402bda20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** BSDismember_SeveredLimbData_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402bda20
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bda80
// VATSCommand::`scalar deleting destructor'
namespace f4m_1402bda90 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void VATSCommand_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* VATSCommand_scalar_deleting_destructor(void* object, uint32_t flags)
{
    VATSCommand_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402bda90

// @f4 0x1402bdaf0
// BSTArray<BSDismember::DismemberCSData *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402bdb00 {
struct Form;

class BSTArrayHeapAllocator
{
public:
    Form** entries;
    uint32_t capacity;
};

template<class Allocator>
class BSTArrayAllocatorFunctor
{
public:
    explicit BSTArrayAllocatorFunctor(Allocator& source) : allocator(&source) {}

    virtual bool Allocate(uint32_t capacity, uint32_t elementSize);
    virtual bool Resize(uint32_t capacity, uint32_t preserveCount, uint32_t skipCount,
                        uint32_t copyOffset, uint32_t elementSize);

private:
    Allocator* allocator;
};

struct FormArray : BSTArrayHeapAllocator
{
    uint32_t size;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                       uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Add_5(FormArray* array, Form* const& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(*array);
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->size, &allocator, array->capacity, sizeof(Form*));
    if (index != uint32_t(-1))
    {
        Form** slot = array->entries + index;
        if (slot)
            *slot = value;
    }
    return index;
}
}   // namespace f4m_1402bdb00

// @f4 0x1402bdb50
// BSTArray<NiNode *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1402bdb60 {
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
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_6(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1402bdb60

// @f4 0x1402bdbb0
// BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:584
namespace f4m_1402bdbc0 {
extern void BSTArray_ConstructItems_2(uint8_t*, uint32_t, uint32_t, const void*);
extern const void* const DAT_142c6b140[];

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertAlignedArrayValueOfSizeC0(uint8_t* fields, const void* value) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc0);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_2(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_1402bdbc0

// @f4 0x1402bdc20
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::Add   bstobjectarena.h:176
namespace f4m_1402bdc30 {
struct RefHolder_1402bdc30 {
    void* ptr;
    uint8_t flag;
};

struct RefSource_1402bdc30 {
    void* ptr;
    uint8_t flag;
};

struct RefCounted_1402bdc30 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t refCount;
};

struct RefContainer_1402bdc30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t count;
};

RefHolder_1402bdc30* BSTObjectArena_Reserve_3(RefContainer_1402bdc30* container);

uint32_t BSTObjectArena_Add_2(RefContainer_1402bdc30* container, RefSource_1402bdc30* source)
{
    RefHolder_1402bdc30* holder = BSTObjectArena_Reserve_3(container);
    if (holder) {
        holder->ptr = source->ptr;
        RefCounted_1402bdc30* counted = (RefCounted_1402bdc30*)source->ptr;
        if (counted)
            _InterlockedIncrement((long*)&counted->unk08);
        holder->ptr = counted;
        holder->flag = source->flag;
    }
    return container->count - 1;
}
}   // namespace f4m_1402bdc30

// @f4 0x1402bdc70
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Add   bstobjectarena.h:176
#pragma push_macro("BSTObjectArenaHeapAlloc_1402bdc80")
#pragma push_macro("BSTObjectArena_1402bdc80")
#pragma push_macro("HavokBodySaveLoad_1402bdc80")
namespace f4m_1402bdc80 {
// addr: 0x1402bdc80
// src: public symbol PC_PDB_2019 0x1402bdc80
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Add
// Shared/TempEffects/BSDismember.cpp
// Reserves a slot in the arena, copy-constructs the element into it and
// returns the index of the new element.

struct NiPoint3_1402bdc80
{
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08

    NiPoint3_1402bdc80(const NiPoint3_1402bdc80& arOther)
        : x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

struct NiQuaternion_1402bdc80
{
    float w;    // +0x00
    float x;    // +0x04
    float y;    // +0x08
    float z;    // +0x0C

    NiQuaternion_1402bdc80(const NiQuaternion_1402bdc80& arOther)
        : w(arOther.w), x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

#define HavokBodySaveLoad_1402bdc80 HavokBodySaveLoad
struct HavokBodySaveLoad_1402bdc80
{
    NiPoint3_1402bdc80 Pos;              // +0x00
    NiQuaternion_1402bdc80 Rot;          // +0x0C
    NiPoint3_1402bdc80 LinVel;           // +0x1C
    NiPoint3_1402bdc80 AngVel;           // +0x28
    char cFlags;                         // +0x34
    bool bComponentWritten[3];           // +0x35

    static void* operator new(unsigned __int64, void* apWhere) // placement
    { return apWhere; }
    static void operator delete(void*, void*) // placement
    { }
};

#define BSTObjectArenaHeapAlloc_1402bdc80 BSTObjectArenaHeapAlloc
struct BSTObjectArenaHeapAlloc_1402bdc80
{
};

#define BSTObjectArena_1402bdc80 BSTObjectArena
template <class T, class Alloc, int PageSize>
class BSTObjectArena_1402bdc80
{
    friend unsigned int BSTObjectArena_Add_3(BSTObjectArena_1402bdc80<HavokBodySaveLoad_1402bdc80, BSTObjectArenaHeapAlloc_1402bdc80, 16>* apThis, const HavokBodySaveLoad_1402bdc80& arElem);

private:
    void* Reserve();

    char pad00[0x20];       // +0x00
    char* pCurrAddPos;      // +0x20
    char* pCurrHeadPos;     // +0x28
    unsigned int Size;      // +0x30
};

typedef BSTObjectArena_1402bdc80<HavokBodySaveLoad_1402bdc80, BSTObjectArenaHeapAlloc_1402bdc80, 16> Arena_1402bdc80;

unsigned int BSTObjectArena_Add_3(Arena_1402bdc80* apThis, const HavokBodySaveLoad_1402bdc80& arElem)
{
    new (apThis->Reserve()) HavokBodySaveLoad_1402bdc80(arElem);
    return apThis->Size - 1;
}
}   // namespace f4m_1402bdc80
#pragma pop_macro("BSTObjectArenaHeapAlloc_1402bdc80")
#pragma pop_macro("BSTObjectArena_1402bdc80")
#pragma pop_macro("HavokBodySaveLoad_1402bdc80")

// @f4 0x1402bdd10
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::Add   bstobjectarena.h:176
namespace f4m_1402bdd20 {
void* BSTObjectArena_Reserve(void*, void*);

int BSTObjectArena_Add_4(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_1402bdd20

// @f4 0x1402bdd40
// BSTLocklessQueue::PtrMultiProdCons<BGSDismembermentManager::DismemberState,256,0>::Add   bstlocklessqueue.h:218
namespace f4m_1402bdd50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_1402bdd50(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_1402bdd50

// @f4 0x1402bde00
// BSDismembermentExtraData::AddObjectForBodyPart   bsdismember.h:500
namespace f4m_1402bde10 {
// addr: 0x1402bde10
// src: reasoned from disassembly and shared BSTArray RTTI

struct Obj_1402bde10 { uint8_t pad[8]; long refs; };
struct Group_1402bde10 : public BSTArrayHeapAllocator { BSTArrayBase base; };
struct Extra_1402bde10 { uint8_t pad[0x18]; Group_1402bde10 groups[1]; };

void BSDismembermentExtraData_AddObjectForBodyPart(Extra_1402bde10* self, int32_t limb, Obj_1402bde10* obj)
{
    Group_1402bde10* g = &self->groups[limb];
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(g);
    uint32_t index = g->base.AddUninitialized(functor, g->capacity, 8);
    if (index != 0xffffffff) {
        Obj_1402bde10** slot = (Obj_1402bde10**)g->data + index;
        if (slot) {
            *slot = obj;
            if (obj) _InterlockedIncrement(&obj->refs);
        }
    }
}
}   // namespace f4m_1402bde10

// @f4 0x1402bde70
// BSTArray<BSDismember::DismemberCSData *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402bde80 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1402bde80

// @f4 0x1402bdeb0
// BSTArray<NiNode *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402bdec0 {
struct NiNode;  // NiNode
class ScrapHeap;

// BSTArray<NiNode*, BSScrapArrayAllocator>
struct NiNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiNodePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiNode*));
}
}   // namespace f4m_1402bdec0

// @f4 0x1402bdef0
// BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402bdf00 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSizeC0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc0);
}
}   // namespace f4m_1402bdf00

// @f4 0x1402bdf30
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402bdf40 {
struct NiPointerBSSubIndexTriShape;  // NiPointer<BSSubIndexTriShape>

// BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSSubIndexTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSSubIndexTriShapeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSSubIndexTriShape>) */);
}
}   // namespace f4m_1402bdf40

// @f4 0x1402bdf70
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1402bdf80 {
struct BoundObject
{
    virtual ~BoundObject();
    virtual void DeleteThis();

    long references;
};

struct BindingSlots
{
    BoundObject* objects[6];
    void* contexts[7];
};

struct ObjectBinding
{
    BoundObject* object;
    void* context;

    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(const BindingSlots& source, uint32_t index);
};

void ObjectBinding::BSTBTreePolicy_EntryAccum_AdoptNodeEntry(const BindingSlots& source, uint32_t index)
{
    BoundObject* previous = object;
    if (previous && !_InterlockedDecrement(&previous->references))
        previous->DeleteThis();

    memcpy_s(&object, sizeof(object), &source.objects[index], sizeof(object));
    context = source.contexts[index + 1];
}
}   // namespace f4m_1402bdf80

// @f4 0x1402bdfd0
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1402bdfe0 {
struct EntryPair
{
    uint64_t key;
    uint64_t value;
};

struct EntryTable
{
    uint64_t keys[6];
    uint64_t values[7];
};

void BSFixedString_dtor(EntryPair* entry);

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_2(EntryPair* entry, const EntryTable* table, uint32_t index)
{
    BSFixedString_dtor(entry);
    memcpy_s(&entry->key, sizeof(entry->key), &table->keys[index], sizeof(entry->key));
    entry->value = table->values[index + 1];
}
}   // namespace f4m_1402bdfe0

// @f4 0x1402be020
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402be030 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry), 0, false);
}
}   // namespace f4m_1402be030

// @f4 0x1402be070
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Allocate   bstalignedheaparrayallocator.h:86
namespace f4m_1402be080 {
uint64_t BSTAlignedHeapArrayAllocatorBase_Allocate(uint64_t, uint8_t, uint32_t, uint32_t);

uint64_t BSTAlignedHeapArrayAllocator_AllocatorFunctor_Allocate(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    return BSTAlignedHeapArrayAllocatorBase_Allocate(value1, 16, static_cast<uint32_t>(arg2), static_cast<uint32_t>(arg3));
}
}   // namespace f4m_1402be080

// @f4 0x1402be190
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Begin   bstobjectarena.h:554
namespace f4m_1402be1a0 {
struct BlockIterator1402be1a0 {
    char* current;
    void* block;

    BlockIterator1402be1a0(char* current, void* block) : current(current), block(block) {}
    BlockIterator1402be1a0(const BlockIterator1402be1a0& other) : current(other.current), block(other.block) {}
};

// A chain of fixed-size blocks; the last pointer of each block links to the next one.
struct BlockChain1402be1a0 {
    void* firstBlock;
    void* unknown08;
    char* currentBlock;
    void* unknown18;
    char* start;
    char* current;

    char* GetStart() const
    {
        char* at = start;
        if (currentBlock) {
            char** link = reinterpret_cast<char**>(currentBlock + 0x380);
            if (at >= reinterpret_cast<char*>(link) && *link)
                at = *link;
        }
        return at;
    }

    BlockIterator1402be1a0 GetPosition() const;
};

// src: reasoned name (returns the position of the chain's cursor, stepping into the next block at a block's end)
BlockIterator1402be1a0 BlockChain1402be1a0::GetPosition() const
{
    return current == start ? BlockIterator1402be1a0(GetStart(), 0)
                            : BlockIterator1402be1a0(firstBlock ? current : 0, firstBlock);
}
}   // namespace f4m_1402be1a0

// @f4 0x1402be200
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1402be210 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary700(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x700) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x700);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1402be210

// @f4 0x1402be280
// BSTArray<BSDismember::DismemberCSData *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402be290 {
struct BSDismember_DismemberCSData;  // BSDismember::DismemberCSData

// BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator>
struct BSDismember_DismemberCSDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDismember_DismemberCSDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402be290

// @f4 0x1402be2b0
// BSTArray<NiNode *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402be2c0 {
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
}   // namespace f4m_1402be2c0

// @f4 0x1402be2e0
// BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_1402be2f0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefCounted_1402be2f0
{
public:
    virtual void Unused();
    virtual void Destroy();         // vtable slot 1
    long refCount;                  // 0x08
};

struct Element_1402be2f0
{
    RefCounted_1402be2f0* object;   // 0x00
    char pad[0xb8];
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array) throw();

struct Array_1402be2f0
{
    void BSTArray_Clear_2(bool freeMemory);

    Element_1402be2f0* data;        // 0x00
    char pad[8];
    uint32_t size;                  // 0x10
};

void Array_1402be2f0::BSTArray_Clear_2(bool freeMemory)
{
    Element_1402be2f0* it = data;
    if (it) {
        uint32_t count = size;
        if (count) {
            for (uint64_t n = count; n; --n, ++it) {
                RefCounted_1402be2f0* obj = it->object;
                if (obj && AtomicDecrement(&obj->refCount) == 0)
                    obj->Destroy();
            }
        }
        if (freeMemory)
            BSTAlignedHeapArrayAllocatorBase_Deallocate(this);
        size = 0;
    }
}
}   // namespace f4m_1402be2f0

// @f4 0x1402be360
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402be370 {
struct RefBase_1402be370 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1402be370 {
    RefBase_1402be370* obj;
};
struct Elem16_1402be370 {
    RefBase_1402be370* obj;
    uint64_t unk08;
};

struct ScrapArr_1402be370 {
    Elem8_1402be370* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_3(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1402be370::BSTArray_Clear_3(bool freeMem) {
    Elem8_1402be370* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402be370

// @f4 0x1402be3e0
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::Clear   bstobjectarena.h:367
namespace f4m_1402be3f0 {
struct RefObj_1402be3f0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_1402be3f0 {
    RefObj_1402be3f0* ptr;
    uint64_t tailData[1];
    ~QueueElem_1402be3f0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1402be3f0 {
    QueueElem_1402be3f0 items[16];
    QueuePage_1402be3f0* next;
};

struct PagedQueue_1402be3f0 {
    QueuePage_1402be3f0* headPage;
    QueuePage_1402be3f0** tailNextPtr;
    QueuePage_1402be3f0* tailPage;
    QueuePage_1402be3f0* freePages;
    QueueElem_1402be3f0* writePtr;
    QueueElem_1402be3f0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_1402be3f0* queue, QueuePage_1402be3f0* page);

inline void PagedQueue_1402be3f0::ReleaseHeadPage(bool freeMem) {
    QueuePage_1402be3f0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_1402be3f0(PagedQueue_1402be3f0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1402be3f0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_1402be3f0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1402be3f0

// @f4 0x1402be530
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Clear   bstobjectarena.h:367
namespace f4m_1402be540 {
// addr: 0x1402be540
// src: reasoned name: pool clear / release

struct Node1402be540 {
    uint8_t data[0x380];
    Node1402be540* next;
};

struct Pool1402be540 {
    Node1402be540* head;      // 0x00
    void* sentinel;           // 0x08
    Node1402be540* end;       // 0x10
    Node1402be540* freeList;  // 0x18
    void* field20;            // 0x20
    uint8_t* cursor;          // 0x28
    int32_t count;            // 0x30
};

void BSTObjectArenaHeapAlloc_Deallocate(Pool1402be540* self, Node1402be540* item);

void BSTObjectArena_Clear(Pool1402be540* self, bool flag)
{
    Node1402be540* node;
    Node1402be540* next;

    while (self->count != 0) {
        node = self->head;
        self->cursor += 0x38;
        Node1402be540** nextp = &node->next;
        if (self->cursor >= (uint8_t*)nextp) {
            next = *nextp;
            if (node == self->end) {
                self->field20 = 0;
                self->cursor = 0;
                self->sentinel = self;
                self->end = 0;
            } else {
                self->cursor = (uint8_t*)next;
            }
            if (flag) {
                BSTObjectArenaHeapAlloc_Deallocate(self, node);
            } else {
                *nextp = self->freeList;
                self->freeList = self->head;
            }
            self->head = next;
        }
        --self->count;
    }

    while (self->head != 0) {
        next = self->head->next;
        if (self->head == self->end) {
            self->field20 = 0;
            self->cursor = 0;
            self->sentinel = self;
            self->end = 0;
        } else {
            self->cursor = (uint8_t*)next;
        }
        if (flag) {
            BSTObjectArenaHeapAlloc_Deallocate(self, self->head);
        } else {
            self->head->next = self->freeList;
            self->freeList = self->head;
        }
        self->head = next;
    }

    self->end = 0;
    self->field20 = 0;
    self->cursor = 0;
    self->sentinel = self;

    if (flag && self->freeList != 0) {
        do {
            node = self->freeList;
            next = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, self->freeList);
            self->freeList = next;
        } while (self->freeList != 0);
    }
}
}   // namespace f4m_1402be540

// @f4 0x1402be660
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::Clear   bstobjectarena.h:367
namespace f4m_1402be670 {
struct RefObj_1402be670 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_1402be670 {
    RefObj_1402be670* ptr;
    ~QueueElem_1402be670() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1402be670 {
    QueueElem_1402be670 items[16];
    QueuePage_1402be670* next;
};

struct PagedQueue_1402be670 {
    QueuePage_1402be670* headPage;
    QueuePage_1402be670** tailNextPtr;
    QueuePage_1402be670* tailPage;
    QueuePage_1402be670* freePages;
    QueueElem_1402be670* writePtr;
    QueueElem_1402be670* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_1402be670* queue, QueuePage_1402be670* page);

inline void PagedQueue_1402be670::ReleaseHeadPage(bool freeMem) {
    QueuePage_1402be670* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_1402be670(PagedQueue_1402be670* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1402be670();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_1402be670* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1402be670

// @f4 0x1402be7b0
// BSTLocklessQueue::PtrMultiProdCons<BGSDismembermentManager::DismemberState,256,0>::Clear   bstlocklessqueue.h:202
namespace f4m_1402be7c0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket_1402be7c0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1402be7c0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t         table[0x100];  // 000
    Bucket_1402be7c0 buckets[4];    // 800
};

void Object_1402be7c0::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1402be7c0

// @f4 0x1402be7f0
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::ClearFront   bstobjectarena.h:346
namespace f4m_1402be800 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One 16-byte entry of the queue: a reference-counted pointer and an 8-byte value.
struct PointerQueueEntryE800
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08
};

// One page of the queue: 16 entries, then the link to the next page.
struct PointerQueuePageE800
{
	PointerQueueEntryE800  m_items[16];  // 000
	PointerQueuePageE800*  m_next;       // 100
};

struct PointerQueueE800;

void BSTObjectArena_RemoveHeadPage(PointerQueueE800* a_queue, bool a_arg);

// A queue of 16-byte entries kept in pages; BSTObjectArena_ClearFront drops the front entry.
struct PointerQueueE800
{
	PointerQueuePageE800*  m_frontPage;  // 00
	void*                  unk08;        // 08
	void*                  unk10;        // 10
	void*                  unk18;        // 18
	void*                  unk20;        // 20
	PointerQueueEntryE800* m_front;      // 28
	int                    m_count;      // 30

	void BSTObjectArena_ClearFront(bool a_arg);
};

void PointerQueueE800::BSTObjectArena_ClearFront(bool a_arg)
{
	m_front->m_object.Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 16) {
		BSTObjectArena_RemoveHeadPage(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_1402be800

// @f4 0x1402be850
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::ClearFront   bstobjectarena.h:346
namespace f4m_1402be860 {
struct MessageSlot
{
    uint64_t payload[7];
};

struct MessageBlock
{
    MessageSlot messages[16];
    MessageBlock* next;
};

struct MessageQueue
{
    MessageBlock* head;
    MessageBlock** tailLink;
    MessageBlock* tail;
    MessageBlock* reusable;
    MessageSlot* writeCursor;
    MessageSlot* readCursor;
    uint32_t size;
};

void BSTObjectArenaHeapAlloc_Deallocate(MessageQueue* queue, MessageBlock* block);

void BSTObjectArena_ClearFront_2(MessageQueue* queue, bool releaseBlock)
{
    ++queue->readCursor;
    MessageBlock* block = queue->head;
    if (queue->readCursor >= block->messages + 16)
    {
        MessageBlock* next = block->next;
        if (block == queue->tail)
        {
            queue->tailLink = &queue->head;
            queue->writeCursor = 0;
            queue->readCursor = 0;
            queue->tail = 0;
        }
        else
        {
            queue->readCursor = next->messages;
        }

        if (releaseBlock)
        {
            BSTObjectArenaHeapAlloc_Deallocate(queue, block);
        }
        else
        {
            block->next = queue->reusable;
            queue->reusable = queue->head;
        }
        queue->head = next;
    }
    --queue->size;
}
}   // namespace f4m_1402be860

// @f4 0x1402be8e0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::ClearFront   bstobjectarena.h:346
namespace f4m_1402be8f0 {
uint64_t BSTObjectArena_RemoveHeadPage_2(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1402be8f0_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSTObjectArena_ClearFront_3(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    if (!(value201 == 0)) {
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value201)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface1402be8f0_25*>(value201)->Invoke();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x28) + 8);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value521 < (value401 - 0xffffffffffffff80ULL)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x30) - 1);
        return (value401 - 0xffffffffffffff80ULL);
    } else {
        const uint64_t callResult651 = BSTObjectArena_RemoveHeadPage_2(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x30) - 1);
        return callResult651;
    }
}
}   // namespace f4m_1402be8f0

// @f4 0x1402be940
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_1402be950 {
struct Chunk
{
    void* entries[6];
    Chunk* nextFree;
};

struct ChunkPool
{
    void* allocator;
    uint32_t liveCount;
    uint32_t allocatedCount;
    Chunk* root;
    Chunk* freeList;
};

void BSTBTreePolicy_ClearNode(ChunkPool* pool, Chunk** root, uint32_t* traversalState, bool releaseStorage);
void BSTObjectArenaScrapAlloc_Deallocate(ChunkPool* pool, Chunk* chunk);

void BSTBTreePolicy_ClearImpl(ChunkPool* pool, bool releaseStorage)
{
    uint32_t traversalState;
    BSTBTreePolicy_ClearNode(pool, &pool->root, &traversalState, releaseStorage);
    if (releaseStorage)
    {
        Chunk* chunk = pool->freeList;
        while (chunk)
        {
            Chunk* released = chunk;
            chunk = chunk->nextFree;
            BSTObjectArenaScrapAlloc_Deallocate(pool, released);
        }
    }
    pool->liveCount = 0;
}
}   // namespace f4m_1402be950

// @f4 0x1402be9a0
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_1402be9b0 {
extern void BSTBTreePolicy_ClearNode_2(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_2(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_2(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1402be9b0

// @f4 0x1402bea40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402bea50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402bea50

// @f4 0x1402bea90
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Deallocate   bstalignedheaparrayallocator.h:95
namespace f4m_1402beaa0 {
class PinnedArrayAllocator;
void BSTAlignedHeapArrayAllocatorBase_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate()
{
    BSTAlignedHeapArrayAllocatorBase_Deallocate(allocator);
}
}   // namespace f4m_1402beaa0

// @f4 0x1402beaa0
// VATSCommand::DecRef   vats.h:59
namespace f4m_1402beab0 {
extern void HitData_ClearVATSCommand(void *state);
// src: reasoned release of a self-owned reference and its atomic count.
long ReleaseSelfOwnedReference(void *state) {
  uint8_t *data = static_cast<uint8_t *>(state);
  if (*reinterpret_cast<const uint32_t *>(data) == 2 &&
      *reinterpret_cast<void *const *>(data + 0x98) == state)
    HitData_ClearVATSCommand(data + 0x20);
  return _InterlockedDecrement(reinterpret_cast<long *>(data));
}
}   // namespace f4m_1402beab0

// @f4 0x1402beae0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_1402beaf0 {
struct Entry
{
    uint8_t unknown000[0x30];
    Entry* unknown030;
    uint8_t unknown038[0x30];
    int32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0xc];
    int32_t unknown00c;
    uint8_t unknown010[0x8];
    Entry* unknown018;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object*, Entry*, bool);

void BSTBTreePolicy_DeleteNode(Object* object, Entry* entry, bool flag)
{
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, entry, flag);
        object->unknown00c -= 6;
        return;
    }
    Entry* previous = object->unknown018;
    entry->unknown068 = 0;
    entry->unknown030 = previous;
    object->unknown018 = entry;
}
}   // namespace f4m_1402beaf0

// @f4 0x1402beb20
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_1402beb30 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_2(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1402beb30

// @f4 0x1402beb90
// BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402beba0 {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08();

    uint32_t refCount;
};

struct Slot_1402beba0
{
    RefCountedObject* object;
    uint8_t refCount[0xb8];
};

struct SlotArray_1402beba0
{
    Slot_1402beba0* slots;
};

void BSTArray_DestructItems(SlotArray_1402beba0* array, uint32_t index, uint32_t count)
{
    Slot_1402beba0* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = slot->object;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            object->unk08();
        ++slot;
    }
}
}   // namespace f4m_1402beba0

// @f4 0x1402bebe0
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402bebf0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1402bebf0

// @f4 0x1402bee80
// BSDismember::FindRootFunctor::DoFind   bsdismember.cpp:397
namespace f4m_1402bee90 {
class NiNode;
class NiRTTI;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class ScrapHeap;

template<class T> class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3 { float m_pEntry[3][4]; };  // three four-float rows
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

class NiNode : public NiAVObject
{
public:
    template<class F> BSContainer::ForEachResult ForEachChild(const F& visit) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned int i = 0; result == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
        {
            NiAVObject* child = m_kChildren.m_pBase[i].m_pObject;
            if (child)
                result = visit(child);
        }
        return result;
    }
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

struct BSTObjectArenaScrapAlloc
{
    ScrapHeap* pHeap;  // inferred allocator state
};

template<class K, class V, class Entry, class Alloc, unsigned int MaxSize, unsigned int Flags>
class BSTBTreePolicy : public Alloc
{
    struct Node;
    struct NoOpFunctor {};
    unsigned int size;  // inferred entry count
    unsigned int capacity;  // inferred allocated entry capacity
    Node* pRoot;
    template<class F> static bool Search(const Node*, const K&, F&);
public:
    bool Contains(const K& key) const
    {
        NoOpFunctor f;
        if (pRoot)
            return Search(pRoot, key, f);
        return false;
    }
};

template<class K, class V, class Entry, class Alloc, unsigned int MaxSize, unsigned int Flags>
class BSTBTree : public BSTBTreePolicy<K,V,Entry,Alloc,MaxSize,Flags> {};

namespace BSDismember
{
    struct BoneMapEntry;
    class FindRootFunctor
    {
        BSTBTree<BSFixedString,unsigned int,BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>& rMap;
        NiNode* pRoot;
        unsigned int RootCount;
        bool DoFind(NiNode* apNode);
    };
}

// src: PC_PDB_2019 0x1402bee90
bool BSDismember::FindRootFunctor::DoFind(NiNode* apNode)
{
    unsigned int count = 0;
    apNode->ForEachChild([&](NiAVObject* child)
    {
        NiNode* node = child->IsNode();
        if (node && DoFind(node))
            ++count;
        return BSContainer::Continue;
    });

    bool found = rMap.Contains(apNode->m_kName);
    if (found || count > 1 || (count == 1 && RootCount == 0))
    {
        pRoot = apNode;
        RootCount = count;
    }
    return found;
}
}   // namespace f4m_1402bee90

// @f4 0x1402beff0
// BSDismember::FindRootFunctor::Find   bsdismember.cpp:385
namespace f4m_1402bf000 {
uint64_t BSDismember_FindRootFunctor_DoFind();

uint64_t BSDismember_FindRootFunctor_Find(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        BSDismember_FindRootFunctor_DoFind();
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        return value2;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    return value1;
}
}   // namespace f4m_1402bf000

// @f4 0x1402bf050
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:301
namespace f4m_1402bf060 {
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

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_1402bf060

// @f4 0x1402bf0b0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1133
namespace f4m_1402bf0c0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_1402bf0c0

// @f4 0x1402bf180
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:236
namespace f4m_1402bf190 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values FinalizeDismembermentData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSTScatterTableKernel_GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryKernel::BSTScatterTableKernel_GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1402bf190

// @f4 0x1402bf1f0
// BSDismembermentExtraData::GetRTTI   bsdismember.h:486
namespace f4m_1402bf200 {
struct NiRTTI;
extern const NiRTTI BSDismembermentExtraData_ms_RTTI;

class BSDismembermentExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDismembermentExtraData::GetRTTI() const
{
    return &BSDismembermentExtraData_ms_RTTI;
}
}   // namespace f4m_1402bf200

// @f4 0x1402bf200
// BSDismembermentLimbExtraData::GetRTTI   bsdismember.h:451
namespace f4m_1402bf210 {
struct NiRTTI;
extern const NiRTTI BSDismembermentLimbExtraData_ms_RTTI;

class BSDismembermentLimbExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDismembermentLimbExtraData::GetRTTI() const
{
    return &BSDismembermentLimbExtraData_ms_RTTI;
}
}   // namespace f4m_1402bf210

// @f4 0x1402bf210
// BSShaderMaterialExtraData::GetRTTI   bsshadermaterial.h:116
namespace f4m_1402bf220 {
class NiRTTI;
extern const NiRTTI BSShaderMaterialExtraData_ms_RTTI;

class BSShaderMaterialExtraData {
public:
    virtual const NiRTTI* BSShaderMaterialExtraData_GetRTTI() const;
};

const NiRTTI* BSShaderMaterialExtraData::BSShaderMaterialExtraData_GetRTTI() const
{
    return &BSShaderMaterialExtraData_ms_RTTI;
}
}   // namespace f4m_1402bf220

// @f4 0x1402bf220
// NiMatrix3::GetRow   nimatrix3.inl:154
namespace f4m_1402bf230 {
// Reasoned: three parallel arrays of four; reads all three values at an index.
struct FUN_1402bf230_Table
{
    void NiMatrix3_GetRow(uint32_t index, uint32_t* a, uint32_t* b, uint32_t* c) const;

    uint32_t first[4];  // 0x00
    uint32_t second[4]; // 0x10
    uint32_t third[4];  // 0x20
};

void FUN_1402bf230_Table::NiMatrix3_GetRow(uint32_t index, uint32_t* a, uint32_t* b, uint32_t* c) const
{
    *a = first[index];
    *b = second[index];
    *c = third[index];
}
}   // namespace f4m_1402bf230

// @f4 0x1402bf240
// NiMatrix3::GetRow   nimatrix3.inl:143
namespace f4m_1402bf250 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

// Copies one column of the matrix into the point.
void NiMatrix3_GetRow_2(const NiMatrix3* matrix, uint32_t column, NiPoint3* out)
{
    out->x = matrix->entry[0][column];
    out->y = matrix->entry[1][column];
    out->z = matrix->entry[2][column];
}
}   // namespace f4m_1402bf250

// @f4 0x1402bf260
// BGSCameraShot::GetTargetObject   bgscamerashot.h:158
namespace f4m_1402bf270 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bf270 {
    uint8_t unknown0[104];
    int value;
};

// Reads the value through argument 1.
int BGSCameraShot_GetTargetObject(Owner_1402bf270* p) { return p->value; }
}   // namespace f4m_1402bf270

// @f4 0x1402bf270
// BSDismembermentLimbExtraData::GetValue   bsdismember.h:474
namespace f4m_1402bf280 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bf280 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int BSDismembermentLimbExtraData_GetValue(Owner_1402bf280* p) { return p->value; }
}   // namespace f4m_1402bf280

// @f4 0x1402bf280
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:217
namespace f4m_1402bf290 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402bf290

// @f4 0x1402bf2a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:215
namespace f4m_1402bf2b0 {
// Forward declarations for types not in shared headers
struct FinalizeDismembermentData; // src: PDB 1.10.155

struct BSUntypedPointerHandle_21_5 // src: PDB 1.10.155
{
    unsigned int iBits;
};

struct BSPointerHandle_TESObjectREFR // src: PDB 1.10.155
    : BSUntypedPointerHandle_21_5
{
};

struct BSTScatterTableDefaultKVStorage_REFR_FinalizeDism // src: PDB 1.10.155
{
    BSPointerHandle_TESObjectREFR Key;
    FinalizeDismembermentData* Value;
};

struct __declspec(align(8)) BSTScatterTableEntry_REFR_FinalizeDism // src: PDB 1.10.155
    : BSTScatterTableDefaultKVStorage_REFR_FinalizeDism
{
    BSTScatterTableEntry_REFR_FinalizeDism* pNext;
};

struct BSTScatterTableKernel_REFR_FinalizeDism // src: PDB 1.10.155
{
    char pad0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry_REFR_FinalizeDism* pTerminator;

    const BSTScatterTableEntry_REFR_FinalizeDism* BSTScatterTableKernel_HashToEntry_2(
        const BSTScatterTableEntry_REFR_FinalizeDism* apTable,
        unsigned int auiHashValue);
};

// HashToEntry: compute the bucket slot for the given hash value // src: PDB 1.10.155
const BSTScatterTableEntry_REFR_FinalizeDism* BSTScatterTableKernel_REFR_FinalizeDism::BSTScatterTableKernel_HashToEntry_2(
    const BSTScatterTableEntry_REFR_FinalizeDism* apTable,
    unsigned int auiHashValue)
{
    return &apTable[auiHashValue & (this->uiSize - 1)];
}
}   // namespace f4m_1402bf2b0

// @f4 0x1402bf2c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:213
namespace f4m_1402bf2d0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402bf2d0

// @f4 0x1402bf2d0
// BSTArray<BSDismember::SeveredLimbData,BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1402bf2e0 {
extern const void* const DAT_142c6b140[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedArrayForC0ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c6b140, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0xc0);
}
}   // namespace f4m_1402bf2e0

// @f4 0x1402bf330
// NiMatrix3::Inverse   nimatrix3.inl:316
namespace f4m_1402bf340 {
uint64_t NiMatrix3_Inverse();

uint64_t NiMatrix3_Inverse_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = NiMatrix3_Inverse();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return arg2;
    }
    _mm_store_ps(reinterpret_cast<float*>(arg2), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x10), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x20), _mm_setzero_ps());
    return arg2;
}
}   // namespace f4m_1402bf340

// @f4 0x1402bf360
// NiTransform::InvertNonUniform   nitransform.h:272
namespace f4m_1402bf370 {
struct Matrix3
{
    float row[3][4];
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct __declspec(align(16)) AlignedVector3
{
    float x;
    float y;
    float z;
};

struct Transform
{
    Matrix3 rotation;
    Vector3 translation;
    float scale;
};

void NiMatrix3_Inverse(const Matrix3* input, Matrix3* inverse);

void NiTransform_InvertNonUniform(const Transform* input, Transform* inverse)
{
    NiMatrix3_Inverse(&input->rotation, &inverse->rotation);
    const float inverseScale = 1.0f / input->scale;
    inverse->scale = inverseScale;

    const float x = -input->translation.x;
    const float y = -input->translation.y;
    const float z = -input->translation.z;
    const Matrix3& matrix = inverse->rotation;

    AlignedVector3 rotated;
    rotated.x = y * matrix.row[1][0] + x * matrix.row[0][0] + z * matrix.row[2][0];
    rotated.y = y * matrix.row[1][1] + x * matrix.row[0][1] + z * matrix.row[2][1];
    rotated.z = y * matrix.row[1][2] + x * matrix.row[0][2] + z * matrix.row[2][2];

    // Only the three coordinate lanes are stored. The fourth lane is padding.
    const __m128 translated = _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_load1_ps(&inverseScale));
    inverse->translation.x = translated.m128_f32[0];
    inverse->translation.y = translated.m128_f32[1];
    inverse->translation.z = translated.m128_f32[2];
}
}   // namespace f4m_1402bf370

// @f4 0x1402bf460
// NiMatrix3::MakeYRotation   nimatrix3.inl:510
namespace f4m_1402bf470 {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DirectX_g_XMIdentityR1;
extern "C" const __m128 DirectX_g_XMNegateZ;

struct XMMATRIX3_ { __m128 r[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DirectX_g_XMMaskX;

inline XMMATRIX_ XMMatrixRotationY_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
    XMMATRIX_ M;
    M.r[2] = vSin;
    M.r[1] = DirectX_g_XMIdentityR1;
    vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
    vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateZ);
    M.r[0] = vSin;
    M.r[3] = DirectX_g_XMMaskX;
    return M;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    void MakeYRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1402bf470
void NiMatrix3::MakeYRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationY_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace f4m_1402bf470

// @f4 0x1402bf4d0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1402bf4e0 {
// BSTBTreePolicy_MoveToNode: copies count items from one block to another, from and to the given indices, in both of the block's
// parallel arrays of seven 8-byte items. The block is a private stand-in; the item type is known only by its width.

struct ItemBlock
{
    uint64_t first[7];
    uint64_t second[7];
};

void BSTBTreePolicy_MoveToNode(ItemBlock* target, uint32_t targetIndex, const ItemBlock* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        size_t size = count * sizeof(uint64_t);
        memcpy_s(&target->first[targetIndex], size, &source->first[sourceIndex], size);
        memcpy_s(&target->second[targetIndex], size, &source->second[sourceIndex], size);
    }
}
}   // namespace f4m_1402bf4e0

// @f4 0x1402bf550
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1402bf560 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_2(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_1402bf560

// @f4 0x1402bf5d0
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1402bf5e0 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1402bf5e0

// @f4 0x1402bf620
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1402bf630 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_2(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1402bf630

// @f4 0x1402bf670
// BSTLocklessQueue::PtrMultiProdCons<BGSDismembermentManager::DismemberState,256,0>::Next   bstlocklessqueue.h:289
namespace f4m_1402bf680 {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1402bf680 {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1402bf680(LockFreePointerRing1402bf680* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1402bf680

// @f4 0x1402bf720
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:148
namespace f4m_1402bf730 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402bf730

// @f4 0x1402bf730
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::PageEnd   bstobjectarena.h:66
namespace f4m_1402bf740 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1402bf740

// @f4 0x1402bf740
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::PageEnd   bstobjectarena.h:66
namespace f4m_1402bf750 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_2(Obj* self) { return (Obj*)((char*)self + 0x380); }
}   // namespace f4m_1402bf750

// @f4 0x1402bf750
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1402bf760 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_3(Obj* self) { return (Obj*)((char*)self + 0x700); }
}   // namespace f4m_1402bf760

// @f4 0x1402bf760
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::PageEnd   bstobjectarena.h:66
namespace f4m_1402bf770 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_4(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402bf770

// @f4 0x1402bf770
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1402bf780 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_5(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402bf780

// @f4 0x1402bf780
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::PageEndT   bstobjectarena.h:68
namespace f4m_1402bf790 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1402bf790

// @f4 0x1402bf790
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::PageEndT   bstobjectarena.h:68
namespace f4m_1402bf7a0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_2(Obj* self) { return (Obj*)((char*)self + 0x380); }
}   // namespace f4m_1402bf7a0

// @f4 0x1402bf7a0
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1402bf7b0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_3(Obj* self) { return (Obj*)((char*)self + 0x700); }
}   // namespace f4m_1402bf7b0

// @f4 0x1402bf7b0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::PageEndT   bstobjectarena.h:68
namespace f4m_1402bf7c0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_4(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402bf7c0

// @f4 0x1402bf7c0
// BSTAlignedHeapArrayAllocatorBase::QAllocSize   bstalignedheaparrayallocator.h:57
namespace f4m_1402bf7d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bf7d0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTAlignedHeapArrayAllocatorBase_QAllocSize(Owner_1402bf7d0* p) { return p->value; }
}   // namespace f4m_1402bf7d0

// @f4 0x1402bf7d0
// BSSkin::Instance::QBones   bsskininstance.h:146
namespace f4m_1402bf7e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSSkin_Instance_QBones(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1402bf7e0

// @f4 0x1402bf7e0
// BSTAlignedHeapArrayAllocatorBase::QBuffer   bstalignedheaparrayallocator.h:40
namespace f4m_1402bf7f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bf7f0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTAlignedHeapArrayAllocatorBase_QBuffer(Owner_1402bf7f0* p) { return p->value; }
}   // namespace f4m_1402bf7f0

// @f4 0x1402bf7f0
// BGSDismembermentManager::DismemberStateRing::QCommitted   bsdismember.h:669
namespace f4m_1402bf800 {
struct Obj {
    char m_pad_0x0[0x8240];
    void* m_value;
};

void* BGSDismembermentManager_DismemberStateRing_QCommitted(Obj* self) { return self->m_value; }
}   // namespace f4m_1402bf800

// @f4 0x1402bf800
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,   bsthashmap.h:216
namespace f4m_1402bf810 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_1402bf810

// @f4 0x1402bf810
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,unsigned int,BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0> > >::QContainsKey   bsthashmap.h:216
namespace f4m_1402bf820 {
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const void* entry;
};
struct BSTObjectArenaScrapAlloc;

namespace BSDismember {
struct BoneMapEntry;
}

template <class Object, class Allocator, unsigned int BlockSize>
class BSTObjectArena {
    struct Block;
    Block* blocks;
    Object* freeList;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const Key& key) const {
        if (root) {
            NoOpFunctor visit;
            return Search(root, key, visit);
        }
        return false;
    }

private:
    struct Node {
        Key keys[6];
        Node* children[7];
        unsigned int size;
    };

    struct NoOpFunctor {
        void operator()(const Node&, unsigned int) const {}
    };

    template <class Visitor>
    static bool Search(const Node* node, const Key& key, Visitor& visit) {
        do {
            const unsigned int size = node->size;
            unsigned int first = 0;
            unsigned int last = size;
            if (size) {
                do {
                    const unsigned int middle = (first + last) / 2;
                    if (key.QString() <= node->keys[middle].QString()) {
                        last = middle;
                    } else {
                        first = middle + 1;
                    }
                } while (first < last);
                if (last < size && node->keys[last] == key) {
                    visit(*node, last);
                    return true;
                }
            }
            node = node->children[last];
        } while (node);
        return false;
    }

    BSTObjectArena<Node, Allocator, BlockSize> arena;
    Node* root;
};

template <class Key, class Value, class Policy>
struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Policy PolicyType;
};

template <class Traits>
class BSTHashMapBase : public Traits::PolicyType {
public:
    bool QContainsKey(const typename Traits::KeyType& key) const;
};

typedef BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry,
                       BSTObjectArenaScrapAlloc, 128, 0> BoneMapPolicy;
typedef BSTHashMapTraits<BSFixedString, unsigned int, BoneMapPolicy> BoneMapTraits;

// src: PC_PDB_2019 0x1402bf820
template <>
bool BSTHashMapBase<BoneMapTraits>::QContainsKey(const BSFixedString& key) const {
    return QContainsKeyImpl(key);
}
}   // namespace f4m_1402bf820

// @f4 0x1402bf830
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:360
namespace f4m_1402bf840 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1402bf840

// @f4 0x1402bf8b0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1138
namespace f4m_1402bf8c0 {
struct HashEntry_1402bf8c0
{
    uint32_t key;                     // 0x00
    char pad04[0xc];
    HashEntry_1402bf8c0* next;        // 0x10: null when the slot is empty
};

struct HashTable_1402bf8c0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_1402bf8c0* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry_1402bf8c0* entries;     // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_1402bf8c0* Find_1402bf8c0(HashTable_1402bf8c0* table, HashEntry_1402bf8c0* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_1402bf8c0* result = 0;
    if (entries)
    {
        HashEntry_1402bf8c0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool BSTScatterTableBase_QContainsKeyImpl(HashTable_1402bf8c0* table, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1402bf8c0* entry = Find_1402bf8c0(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace f4m_1402bf8c0

// @f4 0x1402bfb80
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Reallocate   bstalignedheaparrayallocator.h:92
namespace f4m_1402bfb90 {
struct Object {
    uint8_t unknown000[8];
    void* target;
};

void BSTAlignedHeapArrayAllocatorBase_Reallocate(void* object, uint8_t flag, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);

void BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate(Object* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth)
{
    BSTAlignedHeapArrayAllocatorBase_Reallocate(object->target, 0x10, first, second, third, fourth, fifth);
}
}   // namespace f4m_1402bfb90

// @f4 0x1402bfbb0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402bfbc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402bfbc0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402bfcc0
// BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release   bstsmartpointer.h:428
namespace f4m_1402bfcd0 {
// Drops a reference to a counted object (count at +0): when only it and its own self-reference (+0x98 == this)
// remain, the self-reference is broken first (HitData_ClearVATSCommand on +0x20); the last release destroys it
// (VATSCommand_dtor) and frees it to the MemoryManager. Real names unknown.

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct SelfLink1402bfcd0
{
    void HitData_ClearVATSCommand() throw();
};

struct Counted1402bfcd0
{
    ~Counted1402bfcd0() { VATSCommand_dtor(); }
    void VATSCommand_dtor() throw();

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
    }

    long refCount;                 // 00
    char unk04[0x20 - 0x04];
    SelfLink1402bfcd0 selfLink;    // 20
    char unk21[0x98 - 0x21];
    Counted1402bfcd0* self;        // 98
};

void Release1402bfcd0(Counted1402bfcd0* object)
{
    if (object) {
        if (object->refCount == 2 && object->self == object)
            object->selfLink.HitData_ClearVATSCommand();
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace f4m_1402bfcd0

// @f4 0x1402bfd50
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,   bsthashmap.h:228
namespace f4m_1402bfd60 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt(void* table, void* buckets, uint32_t hash, const uint32_t* key, uint64_t& value);

// The counted table sits at 0x08 of the owner; its bucket block is at table+0x20.  src: reasoned name
struct InnerTable {
    char pad00[0x20];
    void* buckets;  // 0x20
};

// The owner of the counted table.  src: reasoned name
struct TableOwner {
    char pad00[8];
    InnerTable table;  // 0x08
};

// Inserts the value under the key's hash.  src: reasoned name
void TableOwner_Insert(TableOwner* self, const uint32_t* key, uint64_t value)
{
    InnerTable* table = &self->table;

    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    uint64_t entry = value;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, key, entry);
}
}   // namespace f4m_1402bfd60

// @f4 0x1402bfdb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:681
namespace f4m_1402bfdc0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_1402bfdc0

// @f4 0x1402bfde0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1150
namespace f4m_1402bfdf0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_ConditionalRemoveAt(void* table, void* entries, uint32_t hash, const uint32_t* key, void** value);

bool BSTScatterTableBase_RemoveAtImpl(void* table, const uint32_t* key, void* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    void* entries = *reinterpret_cast<void**>(static_cast<uint8_t*>(table) + 0x20);
    void* tmp = value;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, hash, key, &tmp);
}
}   // namespace f4m_1402bfdf0

// @f4 0x1402bfe40
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1402bfe50 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x100];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_1402bfe50

// @f4 0x1402bfec0
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1402bfed0 {
// Intrusive singly-linked list bookkeeping: takes the head node of the live
// list (link at node+0x380), optionally releases it through the shared heap
// object, otherwise moves it onto the spare list kept in the same header.

struct Node {
    unsigned __int64 unk000;  // +0x000
    unsigned __int64 unk008;  // +0x008
    unsigned __int64 unk010;  // +0x010
    unsigned __int64 unk018;  // +0x018
    unsigned __int64 unk020;  // +0x020
    unsigned __int64 unk028;  // +0x028
    unsigned __int64 unk030;  // +0x030
    unsigned __int64 unk038;  // +0x038
    unsigned __int64 unk040;  // +0x040
    unsigned __int64 unk048;  // +0x048
    unsigned __int64 unk050;  // +0x050
    unsigned __int64 unk058;  // +0x058
    unsigned __int64 unk060;  // +0x060
    unsigned __int64 unk068;  // +0x068
    unsigned __int64 unk070;  // +0x070
    unsigned __int64 unk078;  // +0x078
    unsigned __int64 unk080;  // +0x080
    unsigned __int64 unk088;  // +0x088
    unsigned __int64 unk090;  // +0x090
    unsigned __int64 unk098;  // +0x098
    unsigned __int64 unk0A0;  // +0x0A0
    unsigned __int64 unk0A8;  // +0x0A8
    unsigned __int64 unk0B0;  // +0x0B0
    unsigned __int64 unk0B8;  // +0x0B8
    unsigned __int64 unk0C0;  // +0x0C0
    unsigned __int64 unk0C8;  // +0x0C8
    unsigned __int64 unk0D0;  // +0x0D0
    unsigned __int64 unk0D8;  // +0x0D8
    unsigned __int64 unk0E0;  // +0x0E0
    unsigned __int64 unk0E8;  // +0x0E8
    unsigned __int64 unk0F0;  // +0x0F0
    unsigned __int64 unk0F8;  // +0x0F8
    unsigned __int64 unk100;  // +0x100
    unsigned __int64 unk108;  // +0x108
    unsigned __int64 unk110;  // +0x110
    unsigned __int64 unk118;  // +0x118
    unsigned __int64 unk120;  // +0x120
    unsigned __int64 unk128;  // +0x128
    unsigned __int64 unk130;  // +0x130
    unsigned __int64 unk138;  // +0x138
    unsigned __int64 unk140;  // +0x140
    unsigned __int64 unk148;  // +0x148
    unsigned __int64 unk150;  // +0x150
    unsigned __int64 unk158;  // +0x158
    unsigned __int64 unk160;  // +0x160
    unsigned __int64 unk168;  // +0x168
    unsigned __int64 unk170;  // +0x170
    unsigned __int64 unk178;  // +0x178
    unsigned __int64 unk180;  // +0x180
    unsigned __int64 unk188;  // +0x188
    unsigned __int64 unk190;  // +0x190
    unsigned __int64 unk198;  // +0x198
    unsigned __int64 unk1A0;  // +0x1A0
    unsigned __int64 unk1A8;  // +0x1A8
    unsigned __int64 unk1B0;  // +0x1B0
    unsigned __int64 unk1B8;  // +0x1B8
    unsigned __int64 unk1C0;  // +0x1C0
    unsigned __int64 unk1C8;  // +0x1C8
    unsigned __int64 unk1D0;  // +0x1D0
    unsigned __int64 unk1D8;  // +0x1D8
    unsigned __int64 unk1E0;  // +0x1E0
    unsigned __int64 unk1E8;  // +0x1E8
    unsigned __int64 unk1F0;  // +0x1F0
    unsigned __int64 unk1F8;  // +0x1F8
    unsigned __int64 unk200;  // +0x200
    unsigned __int64 unk208;  // +0x208
    unsigned __int64 unk210;  // +0x210
    unsigned __int64 unk218;  // +0x218
    unsigned __int64 unk220;  // +0x220
    unsigned __int64 unk228;  // +0x228
    unsigned __int64 unk230;  // +0x230
    unsigned __int64 unk238;  // +0x238
    unsigned __int64 unk240;  // +0x240
    unsigned __int64 unk248;  // +0x248
    unsigned __int64 unk250;  // +0x250
    unsigned __int64 unk258;  // +0x258
    unsigned __int64 unk260;  // +0x260
    unsigned __int64 unk268;  // +0x268
    unsigned __int64 unk270;  // +0x270
    unsigned __int64 unk278;  // +0x278
    unsigned __int64 unk280;  // +0x280
    unsigned __int64 unk288;  // +0x288
    unsigned __int64 unk290;  // +0x290
    unsigned __int64 unk298;  // +0x298
    unsigned __int64 unk2A0;  // +0x2A0
    unsigned __int64 unk2A8;  // +0x2A8
    unsigned __int64 unk2B0;  // +0x2B0
    unsigned __int64 unk2B8;  // +0x2B8
    unsigned __int64 unk2C0;  // +0x2C0
    unsigned __int64 unk2C8;  // +0x2C8
    unsigned __int64 unk2D0;  // +0x2D0
    unsigned __int64 unk2D8;  // +0x2D8
    unsigned __int64 unk2E0;  // +0x2E0
    unsigned __int64 unk2E8;  // +0x2E8
    unsigned __int64 unk2F0;  // +0x2F0
    unsigned __int64 unk2F8;  // +0x2F8
    unsigned __int64 unk300;  // +0x300
    unsigned __int64 unk308;  // +0x308
    unsigned __int64 unk310;  // +0x310
    unsigned __int64 unk318;  // +0x318
    unsigned __int64 unk320;  // +0x320
    unsigned __int64 unk328;  // +0x328
    unsigned __int64 unk330;  // +0x330
    unsigned __int64 unk338;  // +0x338
    unsigned __int64 unk340;  // +0x340
    unsigned __int64 unk348;  // +0x348
    unsigned __int64 unk350;  // +0x350
    unsigned __int64 unk358;  // +0x358
    unsigned __int64 unk360;  // +0x360
    unsigned __int64 unk368;  // +0x368
    unsigned __int64 unk370;  // +0x370
    unsigned __int64 unk378;  // +0x378
    Node* next;                // +0x380
};

struct List {
    Node* head;                // +0x00
    List* self;                // +0x08
    Node* end;                 // +0x10
    Node* spare;               // +0x18
    Node* unk20;               // +0x20
    Node* unk28;               // +0x28
};

void BSTObjectArenaHeapAlloc_Deallocate(List* list, Node* node);

void BSTObjectArena_RemoveHeadPage_3(List* list, bool release)
{
    Node* node = list->head;
    Node* next = node->next;
    if (node == list->end) {
        list->self = list;
        list->unk20 = 0;
        list->unk28 = 0;
        list->end = 0;
    } else {
        list->unk28 = next;
    }
    if (release) {
        BSTObjectArenaHeapAlloc_Deallocate(list, node);
        list->head = next;
        return;
    }
    node->next = list->spare;
    Node* old = list->head;
    list->head = next;
    list->spare = old;
}
}   // namespace f4m_1402bfed0

// @f4 0x1402bff40
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1402bff50 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x80];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_2(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_1402bff50

// @f4 0x1402bffc0
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::Reserve   bstobjectarena.h:72
namespace f4m_1402bffd0 {
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve_3(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 0x100) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 0x100);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 0x108);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 0x100) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 0x100;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 0x10;
    return res;
}
}   // namespace f4m_1402bffd0

// @f4 0x1402c0050
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Reserve   bstobjectarena.h:72
namespace f4m_1402c0060 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x380];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_4(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x380) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x388);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x38;
    return slot;
}
}   // namespace f4m_1402c0060

// @f4 0x1402c00e0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::Reserve   bstobjectarena.h:72
namespace f4m_1402c00f0 {
struct ItemPoolBlock
{
    void* items[16];
    ItemPoolBlock* next;
};

struct ItemPoolHeap
{
    void* heap;
};

struct ItemPool
{
    ItemPoolHeap allocator;
    ItemPoolBlock** tail;
    ItemPoolBlock* current;
    ItemPoolBlock* freeBlocks;
    void** cursor;
    ItemPoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaHeapAlloc_Allocate(ItemPoolHeap* allocator, size_t size);

// src: reasoned name (hands out the next slot, chaining a new block when the current one is full)
void** BSTObjectArena_Reserve_2(ItemPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 16) {
        ItemPoolBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = static_cast<ItemPoolBlock*>(BSTObjectArenaHeapAlloc_Allocate(&pool->allocator, sizeof(ItemPoolBlock)));
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first)
            pool->first = block;
    }
    ++pool->count;
    return pool->cursor++;
}
}   // namespace f4m_1402c00f0

// @f4 0x1402c0170
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::Reserve   bstobjectarena.h:72
namespace f4m_1402c0180 {
extern "C" void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t align);

struct FUN_1402c0180_Struct
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_Reserve(FUN_1402c0180_Struct* self)
{
    void* node = self->unk18;
    if (node != nullptr)
    {
        if (self->unk28 != (uint8_t*)node + 0x80)
        {
            goto have_node;
        }
    }

    {
        void* next = self->unk20;
        if (next != nullptr)
        {
            self->unk20 = *(void**)((uint8_t*)next + 0x80);
            node = next;
        }
        else
        {
            node = ScrapHeap_Allocate(self->unk00, 0x88, 0x10);
        }

        if (node != nullptr)
        {
            void* link = (uint8_t*)node + 0x80;
            *(void**)link = nullptr;
            *(void**)(self->unk10) = node;
            self->unk10 = link;
        }

        self->unk18 = node;
        self->unk28 = node;
        if (self->unk30 == nullptr)
        {
            self->unk30 = node;
        }
    }

have_node:
    void* result = self->unk28;
    ++self->unk38;
    self->unk28 = (uint8_t*)result + 4;
    return result;
}
}   // namespace f4m_1402c0180

// @f4 0x1402c0260
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:370
namespace f4m_1402c0270 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1402c0270

// @f4 0x1402c03c0
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl   bstbtree.h:291
namespace f4m_1402c03d0 {
struct Allocator;
struct InternedString;
struct EntryValue;

struct EntryBlock
{
    InternedString* keys[6];
    EntryBlock* next;
    EntryValue* values[6];
    uint32_t count;
};

struct BlockTable
{
    Allocator* allocator;
    uint32_t size;
    uint32_t capacity;
    EntryBlock* root;
    EntryBlock* freeBlocks;
};

EntryBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTable* table, uint32_t size);
bool BSTBTreePolicy_InsertEntry_4(BlockTable* table, EntryBlock** root, const InternedString* key,
                   const EntryValue* value, uint32_t* insertionIndex, bool insert);

inline EntryBlock* AcquireBlock(BlockTable* table)
{
    EntryBlock* block = table->freeBlocks;
    if (block)
        table->freeBlocks = block->next;
    else
    {
        block = BSTObjectArenaScrapAlloc_Allocate(table, 128);
        table->capacity += 6;
    }
    block->count = 0;
    return block;
}

bool BSTBTreePolicy_SetAtIfNotPresentImpl_2(BlockTable* table, const InternedString* key, const EntryValue* value)
{
    if (!table->root)
    {
        EntryBlock* root = AcquireBlock(table);
        table->root = root;
        root->next = 0;
    }

    uint32_t insertionIndex;
    return BSTBTreePolicy_InsertEntry_4(table, &table->root, key, value, &insertionIndex, true);
}
}   // namespace f4m_1402c03d0

// @f4 0x1402c0450
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_1402c0460 {
// BSTBTreePolicy_SetAtImpl_2: inserts a key and its value into a block-based map: when the map has no root block yet, one is taken
// from the spare chain or allocated (BSTObjectArenaScrapAlloc_Allocate, 0x80 bytes, counting 6 more units), emptied and made the root;
// then BSTBTreePolicy_InsertEntry_3 inserts from the root. The map and its blocks are private stand-ins in own words.

struct MapBlock
{
    uint8_t unknown000[0x30];
    MapBlock* next;
    uint8_t unknown038[0x30];
    uint32_t count;
    uint8_t unknown06c[0x14];
};

struct InsertResult;

struct BlockMap
{
    void BSTBTreePolicy_SetAtImpl_2(void* key, void* value);
    MapBlock* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);   // allocates a block
    void BSTBTreePolicy_InsertEntry_3(MapBlock** root, void* key, void* value, InsertResult** result, bool replace);

    uint8_t unknown000[0xc];
    int32_t units;
    MapBlock* root;
    MapBlock* spare;
};

void BlockMap::BSTBTreePolicy_SetAtImpl_2(void* key, void* value)
{
    if (!root)
    {
        MapBlock* block = spare;
        if (block)
        {
            spare = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(MapBlock));
            units += 6;
        }
        block->count = 0;
        root = block;
        block->next = 0;
    }
    InsertResult* result;
    BSTBTreePolicy_InsertEntry_3(&root, key, value, &result, false);
}
}   // namespace f4m_1402c0460

// @f4 0x1402c04e0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,FinalizeDismembermentData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1077
namespace f4m_1402c04f0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1402c04f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402c04f0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1402c04f0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_1402c04f0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1402c04f0

// @f4 0x1402c05a0
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::Node::SetFromAccum   bstbtree.h:188
namespace f4m_1402c05b0 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

extern "C" void BSTBTreePolicy_Node_SetFromAccum(uint8_t* self, uint32_t index, uint8_t* src)
{
    uint8_t* slot = self + (static_cast<uint64_t>(index) * 8);
    if (slot != nullptr) {
        BSFixedString_ctor_2(slot, src);
    }
    uint64_t value = *reinterpret_cast<uint64_t*>(src + 8);
    uint32_t next = index + 1;
    *reinterpret_cast<uint64_t*>(self + static_cast<uint64_t>(next) * 8 + 0x30) = value;
}
}   // namespace f4m_1402c05b0

// @f4 0x1402c0720
// BSTBTreePolicy<NiPointer<bhkNPCollisionObject>,NiPointer<bhkNPCollisionObject>,BSTScrapSet<NiPointer<bhkNPCollisionObject> >::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1402c0730 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, uint64_t destinationSize, const void* source, uint64_t count);

void BSTBTreePolicy_ShiftRight(uint64_t* elements, uint32_t index, uint32_t count)
{
    uint32_t remaining = count - index;
    if (remaining == 0)
        return;
    uint64_t size = (uint64_t)remaining * 8;
    memmove_s(elements + index + 1, size, elements + index, size);
    memmove_s(elements + index + 8, size, elements + index + 7, size);
}
}   // namespace f4m_1402c0730

// @f4 0x1402c0790
// BSTBTreePolicy<BSFixedString,unsigned int,BSDismember::BoneMapEntry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1402c07a0 {
struct Entry;
struct EntryMetadata;

struct EntrySlots
{
    Entry* entries[7];
    EntryMetadata* metadata[7];
};

void BSTBTreePolicy_ShiftRight_2(EntrySlots* slots, uint32_t first, uint32_t end)
{
    const uint32_t count = end - first;
    if (count)
    {
        const size_t bytes = static_cast<size_t>(count) * sizeof(slots->entries[0]);
        Entry** entries = slots->entries + first;
        memmove_s(entries + 1, bytes, entries, bytes);
        const size_t firstSlot = first;
        memmove_s(&slots->metadata[firstSlot + 1], bytes, &slots->metadata[firstSlot], bytes);
    }
}
}   // namespace f4m_1402c07a0

// @f4 0x1402c0820
// BSDismembermentLimbExtraData::Tag   bsdismember.h:468
namespace f4m_1402c0830 {
// src: reasoned name

extern unsigned char BSDismembermentLimbExtraData_sTag[];

void* BSDismembermentLimbExtraData_Tag()
{
    return BSDismembermentLimbExtraData_sTag;
}
}   // namespace f4m_1402c0830

// @f4 0x1402c0830
// BSDismember::BSShaderDismembermentExtraData::Tag   bsshaderdismembermentdata.h:71
namespace f4m_1402c0840 {
// src: reasoned name

extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];

void* BSDismember_BSShaderDismembermentExtraData_Tag()
{
    return BSDismember_BSShaderDismembermentExtraData_sTag;
}
}   // namespace f4m_1402c0840

// @f4 0x1402c0840
// BSShaderMaterialExtraData::Tag   bsshadermaterial.h:131
namespace f4m_1402c0850 {
// src: reasoned name

extern unsigned char BSShaderMaterialExtraData_TagS[];

void* BSShaderMaterialExtraData_Tag()
{
    return BSShaderMaterialExtraData_TagS;
}
}   // namespace f4m_1402c0850

// @f4 0x1402c09a0
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1402c09b0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary700_1402c09b0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x700) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x700);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1402c09b0

// @f4 0x1429bfac0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429bfad0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429bfad0

// @f4 0x1429bfaf0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429bfb00 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429bfb00

// @f4 0x1429bfb00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bfb10 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bfb10

// @f4 0x1429bfb10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429bfb20 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bfb20

// @f4 0x1429bfb20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bfb30 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429bfb30

// @f4 0x1429bfb30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429bfb40 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429bfb40

// @f4 0x1429bfb40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429bfb50 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429bfb50

// @f4 0x1429bfb50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429bfb60 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429bfb60

// @f4 0x1429bfb60
// `dynamic initializer for 'BGSDismembermentManager::bDisplayCutPlanes''   bsdismember.cpp:94
namespace f4m_1429bfb70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BGSDismembermentManager_bDisplayCutPlanes;   // INISetting "bDisplayCutPlanes:Dismemberment"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDisplayCutPlanes();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisplayCutPlanes:Dismemberment": registers it with the INISettingCollection.
// src: STRING "bDisplayCutPlanes:Dismemberment" (the key of the setting at BGSDismembermentManager_bDisplayCutPlanes)
void InitINISetting_bDisplayCutPlanes_Dismemberment()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BGSDismembermentManager_bDisplayCutPlanes);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDisplayCutPlanes);
}
}   // namespace f4m_1429bfb70

// @f4 0x1429bfbc0
// `dynamic initializer for 'BGSDismembermentManager::iNumSteps''   bsdismember.cpp:93
namespace f4m_1429bfbd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BGSDismembermentManager_iNumSteps;   // INISetting "iNumSteps:Dismemberment"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_iNumSteps();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iNumSteps:Dismemberment": registers it with the INISettingCollection.
// src: STRING "iNumSteps:Dismemberment" (the key of the setting at BGSDismembermentManager_iNumSteps)
void InitINISetting_iNumSteps_Dismemberment()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BGSDismembermentManager_iNumSteps);
    etMemContextS = uiSaved;
    atexit_f(destroy_iNumSteps);
}
}   // namespace f4m_1429bfbd0

// @f4 0x1429bfc20
// `dynamic initializer for 'BSDismembermentExtraData::ms_RTTI''   bsdismember.cpp:674
namespace f4m_1429bfc30 {
void NiRTTI_ctor(void* typeInfo, const char* typeName, void* typeData);
extern uint8_t BSDismembermentExtraData_ms_RTTI;
extern uint8_t NiIntegerExtraData_ms_RTTI;

// Registers the BSDismembermentExtraData type.
// src: string "BSDismembermentExtraData" in the executable
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSDismembermentExtraData_ms_RTTI, "BSDismembermentExtraData", &NiIntegerExtraData_ms_RTTI);
}
}   // namespace f4m_1429bfc30

// @f4 0x1429bfc40
// `dynamic initializer for 'BSDismembermentLimbExtraData::ms_RTTI''   bsdismember.cpp:692
namespace f4m_1429bfc50 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSDismembermentLimbExtraData_ms_RTTI;
extern uint8_t NiIntegerExtraData_ms_RTTI;
}

// src: string BSDismembermentLimbExtraData; registers this Gamebryo type.
void RegisterType_BSDismembermentLimbExtraData()
{
    NiRTTI_ctor(&BSDismembermentLimbExtraData_ms_RTTI, "BSDismembermentLimbExtraData", &NiIntegerExtraData_ms_RTTI);
}
}   // namespace f4m_1429bfc50

// @f4 0x1429bfc60
// `dynamic initializer for 'BSDismembermentExtraData::sTag''   bsdismember.cpp:675
namespace f4m_1429bfc70 {
extern unsigned char BSDismembermentExtraData_sTag[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_sTag();

void init_sTag()
{
    BSFixedString_ctor(BSDismembermentExtraData_sTag, "BDY");
    atexit_f(destroy_sTag);
}
}   // namespace f4m_1429bfc70

// @f4 0x1429bfc90
// `dynamic initializer for 'BSDismembermentLimbExtraData::sTag''   bsdismember.cpp:693
namespace f4m_1429bfca0 {
extern unsigned char BSDismembermentLimbExtraData_sTag[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_sTag_2();

void init_sTag_2()
{
    BSFixedString_ctor(BSDismembermentLimbExtraData_sTag, "LMB");
    atexit_f(destroy_sTag_2);
}
}   // namespace f4m_1429bfca0

// @f4 0x1429bfcc0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429bfcd0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429bfcd0

// @f4 0x1429bfce0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429bfcf0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429bfcf0

// @f4 0x1429bfd00
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_1429bfd10 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_1429bfd10

// @f4 0x1429bfd20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bfd30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bfd30

// @f4 0x1429bfd30
// BSDismember::`dynamic initializer for 'bDebugDismemberments''   bsdismember.cpp:187
namespace f4m_1429bfd40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSDismember_bDebugDismemberments;   // INISetting "bDebugDismemberments:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSDismember_destroy_bDebugDismemberments();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDebugDismemberments:General": registers it with the INISettingCollection.
// src: STRING "bDebugDismemberments:General" (the key of the setting at BSDismember_bDebugDismemberments)
void InitINISetting_bDebugDismemberments_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSDismember_bDebugDismemberments);
    etMemContextS = uiSaved;
    atexit_f(BSDismember_destroy_bDebugDismemberments);
}
}   // namespace f4m_1429bfd40

// @f4 0x1429bfd90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429bfda0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429bfda0

// @f4 0x1429bfdb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429bfdc0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429bfdc0

// @f4 0x1429bfdd0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429bfde0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429bfde0

// @f4 0x1429bfdf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429bfe00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429bfe00

// @f4 0x1429bfe10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429bfe20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429bfe20

// @f4 0x1429bfe30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429bfe40 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e2a24;
extern "C" float DAT_1458e2a28;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e2a24 = v;
    DAT_1458e2a28 = v;
}
}   // namespace f4m_1429bfe40

// @f4 0x1429bfe60
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429bfe70 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e2a14;
extern "C" float DAT_1458e2a18;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e2a14 = v;
    DAT_1458e2a18 = v;
}
}   // namespace f4m_1429bfe70

// @f4 0x142b61f30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b61f40 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b61f40() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b61f40

// @f4 0x142b61f90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b61fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b61fa0

// @f4 0x142b61fa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b61fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b61fb0

// @f4 0x142b61fb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b61fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b61fc0

// @f4 0x142b61fc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b61fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b61fd0

// @f4 0x142b61fd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b61fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b61fe0

// @f4 0x142b61fe0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b61ff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b61ff0

// @f4 0x142b61ff0
// `dynamic atexit destructor for 'BGSDismembermentManager::bDisplayCutPlanes''
namespace f4m_142b62000 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDisplayCutPlanes:Dismemberment".
extern SettingT<INISettingCollection> BGSDismembermentManager_bDisplayCutPlanes;

// Exit-time destructor of the INI setting "bDisplayCutPlanes:Dismemberment".  src: STRING "bDisplayCutPlanes:Dismemberment" (the setting's key)
void DestroyINISetting_bDisplayCutPlanes_Dismemberment()
{
    BGSDismembermentManager_bDisplayCutPlanes.~SettingT();
}
}   // namespace f4m_142b62000

// @f4 0x142b62030
// `dynamic atexit destructor for 'BGSDismembermentManager::iNumSteps''
namespace f4m_142b62040 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iNumSteps:Dismemberment".
extern SettingT<INISettingCollection> BGSDismembermentManager_iNumSteps;

// Exit-time destructor of the INI setting "iNumSteps:Dismemberment".  src: STRING "iNumSteps:Dismemberment" (the setting's key)
void DestroyINISetting_iNumSteps_Dismemberment()
{
    BGSDismembermentManager_iNumSteps.~SettingT();
}
}   // namespace f4m_142b62040

// @f4 0x142b62070
// `dynamic atexit destructor for 'BSDismembermentExtraData::sTag''
namespace f4m_142b62080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDismembermentExtraData_sTag;
void BSFixedString_dtor(void *object);

void destroy_sTag() { BSFixedString_dtor(&BSDismembermentExtraData_sTag); }
}   // namespace f4m_142b62080

// @f4 0x142b62080
// `dynamic atexit destructor for 'BSDismembermentLimbExtraData::sTag''
namespace f4m_142b62090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDismembermentLimbExtraData_sTag;
void BSFixedString_dtor(void *object);

void destroy_sTag_2() { BSFixedString_dtor(&BSDismembermentLimbExtraData_sTag); }
}   // namespace f4m_142b62090

// @f4 0x142b62090
// BSDismember::`dynamic atexit destructor for 'bDebugDismemberments''
namespace f4m_142b620a0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDebugDismemberments:General".
extern SettingT<INISettingCollection> BSDismember_bDebugDismemberments;

// Exit-time destructor of the INI setting "bDebugDismemberments:General".  src: STRING "bDebugDismemberments:General" (the setting's key)
void DestroyINISetting_bDebugDismemberments_General()
{
    BSDismember_bDebugDismemberments.~SettingT();
}
}   // namespace f4m_142b620a0
