#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"

// @f4 0x141f63b80
// BSCyclicBlendTransitionGenerator::BSCyclicBlendTransitionGenerator   bscyclicblendtransitiongenerator.cpp:40
namespace f4m_141f63b90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    char pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* __restrict m78; // +0x78
    uint8_t pad80[0x10];
    void* m90; // +0x90
    unsigned int m98; // +0x98
    uint8_t pad9c[0x4];
    void* ma0; // +0xa0
    unsigned int ma8; // +0xa8
    uint8_t padac[0x4];
    void* mb0; // +0xb0
    unsigned int mb8; // +0xb8
    uint8_t padbc[0x4];
    void* mc0; // +0xc0
    unsigned int mc8; // +0xc8
    uint8_t padcc[0x4];
    void* md0; // +0xd0
    int md8; // +0xd8
    int mdc; // +0xdc
    unsigned char me0; // +0xe0
    uint8_t pade1[0x7];
    void* me8; // +0xe8
    int mf0; // +0xf0
    unsigned int mf4; // +0xf4
    void* mf8; // +0xf8
    int m100; // +0x100
    unsigned int m104; // +0x104
    void* m108; // +0x108
    unsigned char m110; // +0x110
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142ea4338[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor(void*, int);

void* BSCyclicBlendTransitionGenerator_ctor(Object* apArg1)
{
    hkbNode_ctor(apArg1, 0x10);
    apArg1->m0 = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m78 = 0;
    apArg1->m0 = DAT_142ea4338;
    apArg1->m90 = 0;
    (&apArg1->m98)[0] = 0xffffffff;
    apArg1->ma0 = 0;
    (&apArg1->ma8)[0] = 0xffffffff;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0xffffffff;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0xffffffff;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    apArg1->mdc = 0x3e4ccccd;
    apArg1->me0 = 0;
    apArg1->me8 = 0;
    apArg1->mf0 = 0;
    apArg1->mf4 = 0x80000000;
    apArg1->mf8 = 0;
    apArg1->m100 = 0;
    apArg1->m104 = 0x80000000;
    (&apArg1->m108)[0] = 0;
    apArg1->m110 = 0xff;
    return apArg1;
}
}   // namespace f4m_141f63b90

// @f4 0x141f63d00
// BSCyclicBlendTransitionGenerator::activate   bscyclicblendtransitiongenerator.cpp:92
namespace f4m_141f63d10 {
// src: PC_PDB_2019 0x141f63d10

class hkMemoryAllocator {};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void reserve(int n) {
        int cap = getCapacity();
        if (cap < n) {
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, sizeof(T));
        }
    }

    void setSize(int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = cap + cap;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n < cap2 ? cap2 : n, sizeof(T));
        }
        m_size = n;
    }
};

struct LessThan {
    void* m_ptr;
};

namespace hkAlgorithm {
template <typename T, typename Cmp>
void bubbleSort(T* pArr, int count, Cmp cmp);
}

class hkbNode {
public:
    uint8_t m_unk00[0x43];
    uint8_t m_b43;
    uint8_t m_unk44[0x56];
    int16_t m_flags;
    uint8_t m_unk9C[4];
    void* m_unkA0;
    int m_count;
};

class hkbContext;

class hkbBehaviorGraph {
public:
    hkbNode* getOrCreateNodeClone(const hkbContext& context, hkbNode* node, bool reset);
};

class hkbCharacter {
public:
    uint8_t m_unk00[0x80];
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class BSCyclicBlendTransitionGenerator {
public:
    virtual void activate(const hkbContext& context);

    uint8_t m_unk08[0x88];
    hkbNode* m_gen;
    uint8_t m_unk98[0x60];
    hkArray<int16_t> m_indices;
    uint8_t m_unk108[8];
    uint8_t m_b110;
};

void BSCyclicBlendTransitionGenerator::activate(const hkbContext& context) {
    m_b110 = 0;
    hkbBehaviorGraph* rootBeh = context.m_behavior ? context.m_behavior : context.m_character->m_rootBehavior;
    if (m_gen && rootBeh && m_gen->m_b43 == 3) {
        hkbNode* clone = rootBeh->getOrCreateNodeClone(context, m_gen, false);
        clone->m_flags &= ~0x10;
    }
    hkbNode* gen = m_gen;
    int count = gen->m_count;
    if (m_indices.m_size != count) {
        m_indices.reserve(count);
        m_indices.setSize(count);
        for (int16_t i = 0; i < count; ++i) {
            m_indices.m_data[i] = i;
        }
    }
    LessThan cmp;
    cmp.m_ptr = gen->m_unkA0;
    hkAlgorithm::bubbleSort(m_indices.m_data, count, cmp);
}
}   // namespace f4m_141f63d10

// @f4 0x141f63e40
// BSCyclicBlendTransitionGenerator::deactivate   bscyclicblendtransitiongenerator.cpp:130
namespace f4m_141f63e50 {
// src: REASONED sets the field to the observed constant.
void SetByteAt110ToFF(uint8_t* fields) {
    fields[272] = 0xff;
}
}   // namespace f4m_141f63e50

// @f4 0x141f64300
// BSCyclicBlendTransitionGenerator::handleEvent   bscyclicblendtransitiongenerator.cpp:216
namespace f4m_141f64310 {
// BSCyclicBlendTransitionGenerator::handleEvent
// src: PC_PDB_2019 0x141f64310

extern unsigned char hkbContextConstants_cEventChangedNodeStateFlagC;

struct hkbEvent
{
	int m_id; // 0x0
};

struct hkbContext
{
	unsigned char pad0[0x40];		// 0x0
	mutable unsigned char m_flags;	// 0x40
};

struct BSCyclicBlendTransitionGenerator
{
	unsigned char pad0[0x98];	// 0x0
	int m_eventIdA;				// 0x98
	unsigned char pad9c[0x0c];	// 0x9c
	int m_eventIdB;				// 0xa8
	unsigned char padac[0x0c];	// 0xac
	int m_eventIdC;				// 0xb8
	unsigned char padbc[0x0c];	// 0xbc
	int m_eventIdD;				// 0xc8
	unsigned char padcc[0x44];	// 0xcc
	unsigned char m_state;		// 0x110

	void BSCyclicBlendTransitionGenerator_handleEvent(const hkbContext& arContext, const hkbEvent* aEvent);
};

void BSCyclicBlendTransitionGenerator::BSCyclicBlendTransitionGenerator_handleEvent(const hkbContext& arContext, const hkbEvent* aEvent)
{
	if ( ( m_state == 1 && aEvent->m_id == m_eventIdB ) ||
		 ( m_state == 4 && aEvent->m_id == m_eventIdD ) )
	{
		m_state = 2;
	}
	else if ( ( m_state == 0 || m_state == 2 ) && aEvent->m_id == m_eventIdA )
	{
		m_state = 1;
	}
	else if ( aEvent->m_id == m_eventIdC )
	{
		m_state = ( m_state == 3 || m_state == 5 ) ? 5 : 4;
	}
	else
	{
		return;
	}
	arContext.m_flags |= hkbContextConstants_cEventChangedNodeStateFlagC;
}
}   // namespace f4m_141f64310

// @f4 0x141f643a0
// BSCyclicBlendTransitionGenerator::cloneNode   bscyclicblendtransitiongenerator.cpp:238
namespace f4m_141f643b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSCyclicBlendTransitionGenerator_ctor_2(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f643b0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x120);
    return mem ? BSCyclicBlendTransitionGenerator_ctor_2(mem, arg) : 0;
}
}   // namespace f4m_141f643b0

// @f4 0x141f643f0
// BSCyclicBlendTransitionGenerator::getMaxNumChildren   bscyclicblendtransitiongenerator.cpp:247
namespace f4m_141f64400 {
void BSCyclicBlendTransitionGenerator_GetCurrentNumberOfChildren();

void BSCyclicBlendTransitionGenerator_getMaxNumChildren(void)
{
    BSCyclicBlendTransitionGenerator_GetCurrentNumberOfChildren();
    return;
}
}   // namespace f4m_141f64400

// @f4 0x141f64400
// BSCyclicBlendTransitionGenerator::getChildren   bscyclicblendtransitiongenerator.cpp:256
namespace f4m_141f64410 {
// src: PC_PDB_2019 0x141f64410

class hkbGenerator;

struct hkbNodeChildInfo
{
    hkbGenerator* m_generator;
    unsigned __int64 pad8;
    unsigned short pad10;
    unsigned char m_isActive;
    unsigned char pad13;
    unsigned char pad14[4];

    hkbNodeChildInfo()
        : m_generator(0), pad8(0), pad10(0), m_isActive(0), pad13(0)
    {
    }
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& m_childInfos;
    };
};

class BSCyclicBlendTransitionGenerator
{
public:
    void BSCyclicBlendTransitionGenerator_getChildren(int aFlags, hkbNode::ChildrenInfo& arChildrenInfo);

private:
    int GetCurrentNumberOfChildren() const;

    unsigned char pad0[0x90];
    hkbGenerator* m_generator;
};

void BSCyclicBlendTransitionGenerator::BSCyclicBlendTransitionGenerator_getChildren(
    int aFlags,
    hkbNode::ChildrenInfo& arChildrenInfo)
{
    int flags = aFlags;
    arChildrenInfo.m_childInfos.setSize(GetCurrentNumberOfChildren());

    if (m_generator)
    {
        arChildrenInfo.m_childInfos[0].m_generator = m_generator;
        arChildrenInfo.m_childInfos[0].m_isActive = static_cast<unsigned char>((flags & 1) != 0);
    }
}
}   // namespace f4m_141f64410

// @f4 0x141f644e0
// BSCyclicBlendTransitionGenerator::isValid   bscyclicblendtransitiongenerator.cpp:273
namespace f4m_141f644f0 {
class hkbCharacter;

// Only the members this function reads are named. Unnamed gaps hold fields the function never touches.
class hkbGenerator {
public:
    virtual void UnknownVirtual0();
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint16_t uiUnknown40;
    uint8_t m_cloneState;
    uint8_t m_type;           // guessed name: node type, 3 = blender generator
    uint32_t uiUnknown44;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
};

class hkbBlenderGenerator : public hkbGenerator {
public:
    uint64_t uiUnknown90;
    uint8_t ucUnknown98;
    uint8_t ucUnknown99;
    uint16_t m_flags;         // guessed name: blender flags, bit 0x10 required here
};

class hkbEventProperty {
public:
    int m_id;
    uint64_t uiUnknown08;
};

class BSCyclicBlendTransitionGenerator : public hkbGenerator {
public:
    hkbGenerator* m_pBlenderGenerator;
    hkbEventProperty m_EventToFreezeBlendValue;
    hkbEventProperty m_EventToCrossBlend;
    hkbEventProperty m_TransitionOutEvent;
    hkbEventProperty m_TransitionInEvent;
    float m_fBlendParameter;
    float m_fTransitionDuration;

    virtual bool isValid(const hkbCharacter*, hkStringPtr& arErrorString) const;
};

extern const char DAT_142ea44a0[];
extern const char DAT_142ea44e0[];
extern const char DAT_142ea4518[];
extern const char DAT_142ea4558[];
extern const float DAT_142c4b18c;

// src: PC_PDB_2019 0x141f644f0
bool BSCyclicBlendTransitionGenerator::isValid(const hkbCharacter*, hkStringPtr& arErrorString) const
{
    hkBool bValid = false;
    if (!m_pBlenderGenerator) {
        arErrorString = "Blender Generator not set.";
    } else if (m_pBlenderGenerator->m_type != 3) {
        arErrorString = "Attached a non blender generator.";
    } else if (!(m_fTransitionDuration > 0.0f)) {
        arErrorString = DAT_142ea44a0;
    } else if (m_EventToCrossBlend.m_id == -1 || m_EventToFreezeBlendValue.m_id == -1) {
        arErrorString = DAT_142ea44e0;
    } else if (!(static_cast<hkbBlenderGenerator*>(m_pBlenderGenerator)->m_flags & 0x10)) {
        arErrorString = DAT_142ea4518;
    } else if (!(m_fTransitionDuration > DAT_142c4b18c)) {
        arErrorString = DAT_142ea4558;
    } else {
        bValid = true;
    }
    return bValid;
}
}   // namespace f4m_141f644f0

// @f4 0x141f645e0
// BSCyclicBlendTransitionGenerator::getActiveEvents   bscyclicblendtransitiongenerator.cpp:301
namespace f4m_141f645f0 {
struct BehaviorAllocator;
struct EventIdMap;
struct EventPayload;
struct BlenderGenerator;

extern BehaviorAllocator hkContainerHeapAllocator_s_alloc;
void hkMapBase_insert(EventIdMap* events, BehaviorAllocator* allocator, intptr_t eventId, size_t value);

struct BehaviorEvent
{
    int32_t id;
    EventPayload* payload;

    void Collect(EventIdMap* events) const
    {
        if (id >= 0)
        {
            hkMapBase_insert(events, &hkContainerHeapAllocator_s_alloc, id, 1);
        }
    }
};

struct BehaviorNode
{
    const void* vtable;
    uint32_t referenceState;
    const void* variableBindingSet;
    const void* bindables;
    int32_t bindableCount;
    uint32_t bindableCapacity;
    uint16_t bindingFlags;
    uint64_t userData;
    const char* name;
    uint16_t nodeId;
    uint8_t cloneState;
    uint8_t nodeType;
    const void* nodeState;
};

struct BehaviorGenerator : BehaviorNode
{
    uint64_t partitionMask[4];
    uint32_t partitionCount;
    uint32_t partitionFlags;
    void* outputCache;
    uint64_t outputState;
    uint64_t synchronizationState;
};

struct BSCyclicBlendTransitionGenerator : BehaviorGenerator
{
    BlenderGenerator* blender;
    BehaviorEvent events[4];

    void BSCyclicBlendTransitionGenerator_getActiveEvents(EventIdMap* usedEvents) const;
};

void BSCyclicBlendTransitionGenerator::BSCyclicBlendTransitionGenerator_getActiveEvents(EventIdMap* usedEvents) const
{
    events[0].Collect(usedEvents);
    events[1].Collect(usedEvents);
    events[2].Collect(usedEvents);
    events[3].Collect(usedEvents);
}
}   // namespace f4m_141f645f0

// @f4 0x141f64690
// BSCyclicBlendTransitionGenerator::generate   bscyclicblendtransitiongenerator.cpp:316
namespace f4m_141f646a0 {
class BSCyclicBlendTransitionGenerator;

void hkbGeneratorOutputUtils_copyGeneratorOutput(void* node, void* other);

// src: RTTI (slot 23 of BSCyclicBlendTransitionGenerator's vtable); the function's name is not known. Hands the node in
// the slot and the other node to hkbGeneratorOutputUtils_copyGeneratorOutput when the slot holds a node other than that one.
void BSCyclicBlendTransitionGenerator_generate(BSCyclicBlendTransitionGenerator* object, void* unused, void* const* slot, void* other)
{
    void* node = *slot;
    if (other != node && node) {
        hkbGeneratorOutputUtils_copyGeneratorOutput(node, other);
    }
}
}   // namespace f4m_141f646a0

// @f4 0x141f646b0
// BSCyclicBlendTransitionGenerator::canRecycleOutput   bscyclicblendtransitiongenerator.cpp:329
namespace f4m_141f646c0 {
class BSCyclicBlendTransitionGenerator;

bool BSCyclicBlendTransitionGenerator_canRecycleOutput(const BSCyclicBlendTransitionGenerator*)
{
    return true;
}
}   // namespace f4m_141f646c0

// @f4 0x141f646c0
// BSCyclicBlendTransitionGenerator::updateSync   bscyclicblendtransitiongenerator.cpp:336
namespace f4m_141f646d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

struct SubObj {
    uint64_t unk00[15];
    void* unk78;
    uint64_t unk80;
    uint32_t unk88;
    uint16_t unk8c;
    uint8_t flag8e;
};

struct ArgVtbl {
    void* fn[16];
    void* fn80;
};

struct Arg2 {
    ArgVtbl* vtbl;
    void* cached;
};

struct Host {
    uint64_t unk00[15];
    SubObj* obj78;
    uint64_t unk80[2];
    void* unk90;
};

extern "C" SubObj* hkbBehaviorGraph_getNodeClone(void* a, void* b);
extern "C" SubObj* hkbGeneratorSyncInfo_ctor(void* mem);
extern "C" void hkString_memCpy(SubObj* dst, void* src, uint32_t sz);
extern "C" void hkbGenerator_updateSync(Host* self);

void BSCyclicBlendTransitionGenerator_updateSync(Host* self, Arg2* arg2) {
    void* p90 = self->unk90;
    if (p90) {
        void* key = arg2->cached;
        if (!key) {
            key = arg2->vtbl->fn80;
        }
        void* src = hkbBehaviorGraph_getNodeClone(key, p90)->unk78;
        if (!self->obj78) {
            hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = r->m_heap->blockAlloc(0xa8);
            self->obj78 = mem ? hkbGeneratorSyncInfo_ctor(mem) : 0;
        }
        SubObj* dst = self->obj78;
        hkString_memCpy(dst, src, 0xa8);
        dst->flag8e = 0;
    } else {
        hkbGenerator_updateSync(self);
    }
}
}   // namespace f4m_141f646d0

// @f4 0x141f64770
// BSCyclicBlendTransitionGenerator::GetActiveBlenderFromTemplate   bscyclicblendtransitiongenerator.cpp:348
namespace f4m_141f64780 {
extern "C" void* hkbBehaviorGraph_getNodeClone(void* self, void* arg);

struct Obj_141f64780 {
    uint8_t unk00[0x43];
    uint8_t unk43;
};

extern "C" void* BSCyclicBlendTransitionGenerator_GetActiveBlenderFromTemplate(void* self, void* a2, Obj_141f64780* a3)
{
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a2) + 8);
    if (rcx == nullptr) {
        void* rax = *reinterpret_cast<void**>(a2);
        rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x80);
        if (rcx == nullptr) {
            goto fail;
        }
    }
    if (a3 == nullptr) {
        goto fail;
    }
    if (a3->unk43 != 3) {
        goto fail;
    }
    {
        void* rax = hkbBehaviorGraph_getNodeClone(rcx, a3);
        if (rax == nullptr) {
            rax = a3;
        }
        return rax;
    }
fail:
    return nullptr;
}
}   // namespace f4m_141f64780

// @f4 0x141f647c0
// BSCyclicBlendTransitionGenerator::GetCurrentNumberOfChildren   bscyclicblendtransitiongenerator.cpp:363
namespace f4m_141f647d0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

bool BSCyclicBlendTransitionGenerator_GetCurrentNumberOfChildren(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_141f647d0

// @f4 0x141f64b50
// hkArray<hkbBlenderGenerator *,hkContainerHeapAllocator>::~hkArray<hkbBlenderGenerator *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f64b60 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141f64b60

// @f4 0x141f64bc0
// BSCyclicBlendTransitionGenerator::~BSCyclicBlendTransitionGenerator
namespace f4m_141f64bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern unsigned hkMemoryRouter_s_memoryRouter;
extern void* DAT_142dc2f38[];extern void* DAT_142c4a7c0[];
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;
struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};
struct Ref {virtual void Delete(unsigned);virtual void v1();virtual void v2();virtual void Release();union{long refs;struct{unsigned short count,flags;};};void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}};
inline void Reset(Ref*& p){if(p)p->Drop();p=0;}
struct Pool {virtual void v0();virtual void v1();virtual void Free(void*,unsigned);};struct TLS {void* fields[11];Pool* pool;};
inline void PoolFree(void* p,unsigned bytes){((TLS*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->pool->Free(p,bytes);}
extern Heap hkContainerTempAllocator_s_alloc;
struct Object{char fields0[0xa0];Ref* pa0;void* pa8;Ref* pb0;void* pb8;Ref* pc0;void* pc8;Ref* pd0;void* pd8;void* pe0;Array ae8,af8;void hkbGenerator_dtor();void BSCyclicBlendTransitionGenerator_dtor();};
void Object::BSCyclicBlendTransitionGenerator_dtor(){af8.Clear(2);ae8.Clear(8);Reset(pd0);Reset(pc0);Reset(pb0);Reset(pa0);hkbGenerator_dtor();}
}   // namespace f4m_141f64bd0

// @f4 0x141f64da0
// BSCyclicBlendTransitionGenerator::operator new   bscyclicblendtransitiongenerator.h:38
namespace f4m_141f64db0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSCyclicBlendTransitionGenerator_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f64db0

// @f4 0x141f64dd0
// BSCyclicBlendTransitionGenerator::operator delete   bscyclicblendtransitiongenerator.h:38
namespace f4m_141f64de0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSCyclicBlendTransitionGenerator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f64de0

// @f4 0x141f64e50
// BSCyclicBlendTransitionGenerator::`scalar deleting destructor'
namespace f4m_141f64e60 {
// src: RTTI (owner tag: BSCyclicBlendTransitionGenerator, virtual function slot 0)

extern "C" unsigned long hkMemoryRouter_s_memoryRouter;                 // TLS slot index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" void BSCyclicBlendTransitionGenerator_dtor(void* object, unsigned int flag);

class BSCyclicBlendTransitionGenerator;

// Per-thread manager obtained from the engine's TLS block.
struct ThreadManager {
    virtual void track0() = 0;
    virtual void track1() = 0;
    virtual void notify(BSCyclicBlendTransitionGenerator* generator, unsigned int value) = 0;
};

struct ThreadTlsBlock {
    unsigned char reserved[0x58];
    ThreadManager* manager;                             // offset 0x58
};

class BSCyclicBlendTransitionGenerator {
public:
    BSCyclicBlendTransitionGenerator* Reset(unsigned int flag);
private:
    void* vftable;                                      // offset 0x00
    uint16_t field8;                                    // offset 0x08
    uint16_t fieldA;                                    // offset 0x0a, 0xffff = default
    unsigned char reserved[0x40];
};

BSCyclicBlendTransitionGenerator* BSCyclicBlendTransitionGenerator::Reset(unsigned int flag)
{
    BSCyclicBlendTransitionGenerator_dtor(this, flag);
    if (flag & 1) {
        unsigned int value = 0x120;
        if (fieldA != 0xffff)
            value = fieldA;
        ThreadTlsBlock* tls = (ThreadTlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->manager->notify(this, value);
    }
    return this;
}
}   // namespace f4m_141f64e60

// @f4 0x141f64eb0
// hkArrayBase<hkbBlenderGenerator *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f64ec0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141f64ec0

// @f4 0x141f64f20
// hkArray<hkbBlenderGenerator *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f64f30 {
// Forward declarations // src: PDB 1.10.155
struct hkbBlenderGenerator; // src: PDB 1.10.155

// Havok array layout // src: PDB 1.10.155
struct hkArray_hkbBlenderGenerator {
    hkbBlenderGenerator* m_data;              // offset 0x0 // src: PDB 1.10.155
    uint32_t m_size;                          // offset 0x8 // src: PDB 1.10.155
    int m_capacityAndFlags;                   // offset 0xC // src: PDB 1.10.155
};

// hkContainerHeapAllocator singleton data // src: reasoned
extern __int64 hkContainerHeapAllocator_s_alloc[];

// hkArray<hkbBlenderGenerator*,hkContainerHeapAllocator>::clearAndDeallocate // src: PDB 1.10.155
void hkArray_clearAndDeallocate(hkArray_hkbBlenderGenerator* thisPtr)
{
    int capacityAndFlags = thisPtr->m_capacityAndFlags;
    thisPtr->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        void* vtable = (void*)hkContainerHeapAllocator_s_alloc[0];
        void* data = thisPtr->m_data;
        ((void(__fastcall*)(__int64*, void*, uint32_t))((void**)vtable)[4])((__int64*)hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3FFFFFFF) * 8);
        thisPtr->m_data = nullptr;
        thisPtr->m_capacityAndFlags = 0x80000000;
    }
    else
    {
        thisPtr->m_data = nullptr;
        thisPtr->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_141f64f30
