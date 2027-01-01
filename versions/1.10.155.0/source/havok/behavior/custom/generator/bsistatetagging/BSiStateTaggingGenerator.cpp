#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <windows.h>
#include <cstring>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14171c530
// BSiStateTaggingGenerator::BSiStateTaggingGenerator   bsistatetagginggenerator.cpp:45
namespace f4m_14171c540 {
// src: RTTI (BSiStateTaggingGenerator : hkbGenerator : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor) and the generator part (member at
// +0x50 rebuilt by hkbGeneratorPartitionInfo_ctor, bit 0 of the node flags), and when the object is being finished, sets the node
// type 0x14 (+0x43).

// src: Havok (hkFinishLoadedObjectFlag)
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

class hkbNode;
void hkbNode_ctor(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

struct Member14171c540
{
    Member14171c540() { hkbGeneratorPartitionInfo_ctor(); }
    void hkbGeneratorPartitionInfo_ctor() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) : hkbNode(flag) { flags |= 1; }
    virtual ~hkbGenerator();

    Member14171c540 unk50;          // 50
    void* unk78;                    // 78
};

// src: RTTI (BSiStateTaggingGenerator)
class BSiStateTaggingGenerator : public hkbGenerator
{
public:
    BSiStateTaggingGenerator(hkFinishLoadedObjectFlag flag);
    virtual ~BSiStateTaggingGenerator();
};

BSiStateTaggingGenerator::BSiStateTaggingGenerator(hkFinishLoadedObjectFlag flag) : hkbGenerator(flag)
{
    if (flag.m_finishing)
        m_type = 0x14;
}
}   // namespace f4m_14171c540

// @f4 0x14171c580
// BSiStateTaggingGenerator::cloneNode   bsistatetagginggenerator.cpp:68
namespace f4m_14171c590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSiStateTaggingGenerator_ctor(void* mem, void* arg);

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
void* AllocAndConstruct_14171c590(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? BSiStateTaggingGenerator_ctor(mem, arg) : 0;
}
}   // namespace f4m_14171c590

// @f4 0x14171c5d0
// BSiStateTaggingGenerator::getMaxNumChildren   bsistatetagginggenerator.cpp:75
namespace f4m_14171c5e0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

bool BSiStateTaggingGenerator_getMaxNumChildren(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_14171c5e0

// @f4 0x14171c5f0
// BSiStateTaggingGenerator::getChildren   bsistatetagginggenerator.cpp:84
namespace f4m_14171c600 {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int capacity, int elemSize);
};

class hkbGenerator;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() throw() : m_node(0), m_nodeInfo(0), m_word(0), m_flag(0), m_pad(0) {}
    hkbGenerator* m_node;
    void* m_nodeInfo;
    uint16_t m_word;
    uint8_t m_flag;
    uint8_t m_pad;
};

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);
};

class hkbGenerator : public hkbNode
{
public:
    char pad[0x88];
};

class BSiStateTaggingGenerator : public hkbGenerator
{
public:
    virtual void getChildren(int, ChildrenInfo& arChildrenInfo);

    hkbGenerator* m_pDefaultGenerator;    // 0x90
    int m_iStateToSetAs;
    int m_iPriority;
};

// src: PC_PDB_2019 0x14171c600
void BSiStateTaggingGenerator::getChildren(int, ChildrenInfo& arChildrenInfo)
{
    if (m_pDefaultGenerator)
    {
        hkArray<hkbNodeChildInfo>& infos = arChildrenInfo.m_childInfos;
        if (infos.getCapacity() < 1)
        {
            int cap2 = infos.getCapacity() * 2;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &infos, cap2 > 1 ? cap2 : 1, sizeof(hkbNodeChildInfo));
        }
        int oldSize = infos.m_size;
        int numNew = 1 - oldSize;
        hkbNodeChildInfo* p = infos.m_data + oldSize;
        for (int i = 0; i < numNew; ++i)
            new (p + i) hkbNodeChildInfo();
        infos.m_size = 1;
        arChildrenInfo.m_childInfos.m_data[0].m_node = m_pDefaultGenerator;
        arChildrenInfo.m_childInfos.m_data[0].m_flag = 1;
    }
}
}   // namespace f4m_14171c600

// @f4 0x14171c6d0
// BSiStateTaggingGenerator::isValid   bsistatetagginggenerator.cpp:97
namespace f4m_14171c6e0 {
struct Object
{
    uint8_t unknown000[0x90];
    uint64_t unknown090;
};

void hkStringPtr_op_assign(void* context, const char* message);
int hkStringPtr_getLength(void* context);

bool BSiStateTaggingGenerator_isValid(Object* object, int flags, void* context)
{
    if (object->unknown090 == 0)
        hkStringPtr_op_assign(context, "Default Generator not set.");
    return hkStringPtr_getLength(context) == 0;
}
}   // namespace f4m_14171c6e0

// @f4 0x14171c710
// BSiStateTaggingGenerator::generate   bsistatetagginggenerator.cpp:111
namespace f4m_14171c720 {
// TtBSiStateTaggingGenerator::generate
// src: STRING "TtBSiStateTaggingGenerator::generate"

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// Thread-local slot id of hkMonitorStream and the stream's end marker.
extern uint32_t hkMonitorStream_m_instance;
extern char DAT_142c630d0;

void hkbGeneratorOutputUtils_copyGeneratorOutput(void* oldValue, void* newValue);

struct hkMonitorStream {
    char* m_start;      // 0x00
    char* m_current;    // 0x08
    char* m_bufferEnd;  // 0x10
    char* m_capacity;   // 0x18
};

// Appends one 16-byte record: a payload pointer and a 32-bit time stamp.
static __forceinline void AddMonitorEvent(const void* payload)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    char* p = stream->m_current;
    if (p < stream->m_capacity) {
        *(const void**)p = payload;
        *(uint32_t*)(p + 8) = (uint32_t)__rdtsc();
        stream->m_current = p + 16;
    }
}

void BSiStateTaggingGenerator_generate(void*, void*, void** slot, void* value)
{
    AddMonitorEvent("TtBSiStateTaggingGenerator::generate");

    void* oldValue = *slot;
    if (value != oldValue && oldValue != 0) {
        hkbGeneratorOutputUtils_copyGeneratorOutput(oldValue, value);
    }

    AddMonitorEvent(&DAT_142c630d0);
}
}   // namespace f4m_14171c720

// @f4 0x14171c7c0
// BSiStateTaggingGenerator::canRecycleOutput   bsistatetagginggenerator.cpp:125
namespace f4m_14171c7d0 {
class BSiStateTaggingGenerator;

bool BSiStateTaggingGenerator_canRecycleOutput(const BSiStateTaggingGenerator*)
{
    return true;
}
}   // namespace f4m_14171c7d0

// @f4 0x14171c7d0
// BSiStateTaggingGenerator::updateSync   bsistatetagginggenerator.cpp:132
namespace f4m_14171c7e0 {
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

void BSiStateTaggingGenerator_updateSync(Host* self, Arg2* arg2) {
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
}   // namespace f4m_14171c7e0

// @f4 0x14171c880
// BSiStateTaggingGenerator::BSiStateTaggingGenerator   bsistatetagginggenerator.cpp:61
namespace f4m_14171c890 {
struct Object;
struct Arg1;

struct Member50_Object
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	Member50_Object k50;
	unsigned __int64 u78;
	char pad80[0x10];
	unsigned __int64 u90;
	unsigned int u98;
	unsigned int u9c;
};

struct Arg1
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned int u98;
	unsigned int u9c;
};

extern void* DAT_142dc2218[];
extern void* DAT_142dc2368[];
void hkbNode_ctor_2();
void hkbGeneratorPartitionInfo_ctor(void*);

Object* BSiStateTaggingGenerator_ctor(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor_2();
	apThis->pVtable = DAT_142dc2218;
	hkbGeneratorPartitionInfo_ctor(&apThis->k50);
	apThis->u78 = 0;
	apThis->pVtable = DAT_142dc2368;
	apThis->u90 = apArg1->u90;
	apThis->u98 = apArg1->u98;
	unsigned int v0 = apArg1->u9c;
	apThis->u30 = apThis->u30 | 1;
	apThis->u9c = v0;
	return apThis;
}
}   // namespace f4m_14171c890

// @f4 0x14171c900
// BSiStateTaggingStateListener::BSiStateTaggingStateListener   bsistatetagginggenerator.cpp:142
namespace f4m_14171c910 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	unsigned int u14;
};

extern void* DAT_142dc2468[];

Object* BSiStateTaggingStateListener_ctor(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_142dc2468;
	apThis->u14 = (unsigned int)auiArg2;
	return apThis;
}
}   // namespace f4m_14171c910

// @f4 0x14171c930
// BSiStateTaggingStateListener::BSiStateTaggingStateListener   bsistatetagginggenerator.cpp:147
namespace f4m_14171c940 {
struct DispatchObject14171c940 { const void* dispatch; };
extern const char DAT_142dc2468[];

DispatchObject14171c940* BSiStateTaggingStateListener_ctor_2(DispatchObject14171c940* self)
{
    self->dispatch = DAT_142dc2468;
    return self;
}
}   // namespace f4m_14171c940

// @f4 0x14171c950
// BSiStateTaggingStateListener::BSiStateTaggingStateListener   bsistatetagginggenerator.cpp:155
namespace f4m_14171c960 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	unsigned int u14;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

extern void* DAT_142dc2468[];

Object* BSiStateTaggingStateListener_ctor_3(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142dc2468;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	return apThis;
}
}   // namespace f4m_14171c960

// @f4 0x14171c980
// BSiStateTaggingStateListener::operator=   bsistatetagginggenerator.cpp:159
namespace f4m_14171c990 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword10To10And14To14(uint32_t* dest, const uint32_t* src) {
    dest[4] = src[4];
    dest[5] = src[5];
    return dest;
}
}   // namespace f4m_14171c990

// @f4 0x14171c9a0
// BSiStateTaggingStateListener::getClassType   bsistatetagginggenerator.cpp:168
namespace f4m_14171c9b0 {
void BSiStateTaggingStateListener_staticClass();

void BSiStateTaggingStateListener_getClassType(void)
{
    BSiStateTaggingStateListener_staticClass();
    return;
}
}   // namespace f4m_14171c9b0

// @f4 0x14171c9b0
// BSiStateTaggingStateListener::clone   bsistatetagginggenerator.cpp:174
namespace f4m_14171c9c0 {
class BSiStateTaggingStateListener;

int BSiStateTaggingStateListener_clone(const BSiStateTaggingStateListener*)
{
    return 0;
}
}   // namespace f4m_14171c9c0

// @f4 0x14171c9c0
// BSiStateTaggingStateListener::onEnterImplementation   bsistatetagginggenerator.cpp:181
namespace f4m_14171c9d0 {
class DispatchInterface14171c9d0_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t IiStateTaggingListenerSingleton_pInstance;

void BSiStateTaggingStateListener_onEnterImplementation(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = IiStateTaggingListenerSingleton_pInstance;
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface14171c9d0_22*>(value1)->Invoke(arg2, arg3, value4, value2);
    return;
}
}   // namespace f4m_14171c9d0

// @f4 0x14171ca00
// BSiStateTaggingStateListener::onExitImplementation   bsistatetagginggenerator.cpp:188
namespace f4m_14171ca10 {
class DispatchInterface14171ca10_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t IiStateTaggingListenerSingleton_pInstance;

void BSiStateTaggingStateListener_onExitImplementation(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = IiStateTaggingListenerSingleton_pInstance;
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface14171ca10_22*>(value1)->Invoke(arg2, arg3, value4, value2);
    return;
}
}   // namespace f4m_14171ca10

// @f4 0x14171ca40
// IiStateTaggingListenerSingleton::~IiStateTaggingListenerSingleton   bsistatetagginggenerator.cpp:26
namespace f4m_14171ca50 {
struct C14171ca50 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc1a40;

void IiStateTaggingListenerSingleton_dtor(C14171ca50* self)
{
    self->vptr = &DAT_142dc1a40;
}
}   // namespace f4m_14171ca50

// @f4 0x14171ca50
// hkbBehaviorGraph::accessSyncInfo<1>   hkbbehaviorgraph.inl:246
namespace f4m_14171ca60 {
// src: PC_PDB_2019 0x14171ca60

struct hkbGeneratorSyncInfo;

struct IThreadAllocator {
    virtual void* Reserved() = 0;
    virtual void* Allocate(unsigned int size) = 0;
};

struct hkbThreadContext {
    char pad_00[0x58];
    IThreadAllocator* allocator;
};

struct hkbGenerator {
    char pad_00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

extern hkbGeneratorSyncInfo* hkbGeneratorSyncInfo_ctor(void* mem);

hkbGeneratorSyncInfo& hkbBehaviorGraph_accessSyncInfo(void* self, hkbGenerator* gen)
{
    (void)self;
    if (gen->m_syncInfo == nullptr) {
        hkbThreadContext* ctx = (hkbThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* mem = ctx->allocator->Allocate(0xa8);
        gen->m_syncInfo = (mem != nullptr) ? hkbGeneratorSyncInfo_ctor(mem) : nullptr;
    }
    return *gen->m_syncInfo;
}
}   // namespace f4m_14171ca60

// @f4 0x14171cae0
// hkbBehaviorGraph::copySyncInfo<0,1>   hkbbehaviorgraph.inl:290
namespace f4m_14171caf0 {
extern "C" void* hkbBehaviorGraph_getNodeClone(void* self);
extern "C" void* hkbGeneratorSyncInfo_ctor(void* self);
extern "C" void hkString_memCpy(void* dst, void* src, uint32_t size);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct Cls_14171caf0 {
    uint8_t unk00[0x78];
    void* unk78;
};

struct Tls_14171caf0 {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void hkbBehaviorGraph_copySyncInfo(Cls_14171caf0* self, void* arg2, Cls_14171caf0* arg3)
{
    void* rax = hkbBehaviorGraph_getNodeClone(self);
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x78);
    if (arg3->unk78 == nullptr) {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* mem = reinterpret_cast<void*(*)(void*, uint32_t)>(vtbl[1])(obj, 0xa8);
        if (mem != nullptr) {
            mem = hkbGeneratorSyncInfo_ctor(mem);
        }
        arg3->unk78 = mem;
    }
    void* dst = arg3->unk78;
    hkString_memCpy(dst, rdi, 0xa8);
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(dst) + 0x8e) = 0;
}
}   // namespace f4m_14171caf0

// @f4 0x14171cb50
// hkbBehaviorGraph::getSyncInfo<0>   hkbbehaviorgraph.inl:262
namespace f4m_14171cb60 {
struct Ret {
    char m_pad_0x0[0x78];
    void* m_value;
};

extern "C" void* hkbBehaviorGraph_getNodeClone();
void* hkbBehaviorGraph_getSyncInfo() { return *(void**)((char*)hkbBehaviorGraph_getNodeClone() + 0x78); }
}   // namespace f4m_14171cb60

// @f4 0x14171cb70
// hkbGenerator::hkbGenerator   hkbgenerator.h:37
namespace f4m_14171cb80 {
struct Member50
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
	unsigned __int64 u78;
};
void hkbNode_ctor_2(Object* apThis);
extern void* DAT_142dc2218[];
void hkbGeneratorPartitionInfo_ctor(void* apThis);

Object* hkbGenerator_ctor(Object* apThis)
{
	hkbNode_ctor_2(apThis);
	apThis->pVtable = DAT_142dc2218;
	hkbGeneratorPartitionInfo_ctor(&apThis->k50);
	apThis->u78 = 0;
	return apThis;
}
}   // namespace f4m_14171cb80

// @f4 0x14171cbb0
// hkbGenerator::hkbGenerator   hkbgenerator.h:115
namespace f4m_14171cbc0 {
struct Member50
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
};
void hkbNode_ctor(Object* apThis);
extern void* DAT_142dc2218[];
void hkbGeneratorPartitionInfo_ctor(void* apThis);

Object* hkbGenerator_ctor_2(Object* apThis)
{
	hkbNode_ctor(apThis);
	apThis->pVtable = DAT_142dc2218;
	hkbGeneratorPartitionInfo_ctor(&apThis->k50);
	return apThis;
}
}   // namespace f4m_14171cbc0

// @f4 0x14171cbe0
// hkbGenerator::hkbGenerator   hkbgenerator.h:32
namespace f4m_14171cbf0 {
struct Member50
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
	unsigned __int64 u78;
};
void hkbNode_ctor_3(Object* apThis);
extern void* DAT_142dc2218[];
void hkbGeneratorPartitionInfo_ctor(void* apThis);

Object* hkbGenerator_ctor_3(Object* apThis)
{
	hkbNode_ctor_3(apThis);
	apThis->pVtable = DAT_142dc2218;
	hkbGeneratorPartitionInfo_ctor(&apThis->k50);
	apThis->u78 = 0;
	return apThis;
}
}   // namespace f4m_14171cbf0

// @f4 0x14171cca0
// hkbNode::~hkbNode   hkbnode.h:207
namespace f4m_14171ccb0 {
extern "C" void hkStringPtr_dtor(void* self);
extern "C" void hkbBindable_dtor(void* self);
extern "C" void* DAT_142dc2158;
extern "C" void* imp_TlsGetValue;
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct Cls_14171ccb0 {
    void* vftable;
    uint8_t unk08[0x30];
    uint8_t unk38[0x10];
    void* unk48;
};

struct Sub_14171ccb0 {
    uint8_t unk00[0x28];
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
};

extern "C" void hkbNode_dtor(Cls_14171ccb0* self)
{
    Sub_14171ccb0* sub = static_cast<Sub_14171ccb0*>(self->unk48);
    self->vftable = &DAT_142dc2158;
    if (sub != nullptr) {
        uint32_t eax = sub->unk34;
        sub->unk30 = 0;
        if (static_cast<int32_t>(eax) >= 0) {
            void* rdx = sub->unk28;
            uint32_t count = (eax & 0x3fffffffU) * 3;
            void** vtbl = static_cast<void**>(hkContainerHeapAllocator_s_alloc);
            reinterpret_cast<void(*)(void*, void*, uint32_t)>(vtbl[4])(&hkContainerHeapAllocator_s_alloc, rdx, count << 3);
        }
        sub->unk28 = nullptr;
        sub->unk34 = 0x80000000U;
        void* tls = reinterpret_cast<void*(__stdcall*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl2 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*, int)>(vtbl2[2])(obj, sub, 0x40);
        self->unk48 = nullptr;
    }
    hkStringPtr_dtor(&self->unk38);
    hkbBindable_dtor(self);
}
}   // namespace f4m_14171ccb0

// @f4 0x14171cd50
// hkbNodeInfo::~hkbNodeInfo
namespace f4m_14171cd60 {
// The global Havok memory allocator singleton: RTTI ??_R0?AVhkMemoryAllocator@@@8 at 0x14382a4e0,
// vtable ??_7hkMemoryAllocator@@6B@ at 0x142dbce88.  src: RTTI in the executable.
struct AllocVTable {
    void* rtti;                                     // +0x00
    void* (*BlockAlloc)(void*, int);                // +0x08
    void (*BlockFree)(void*, void*, int);           // +0x10
    void* (*BufAlloc)(void*, int);                  // +0x18
    void (*BufFree)(void*, void*, int);             // +0x20
};

struct AllocObject {
    AllocVTable* vtable;                            // +0x00
};

extern AllocObject hkContainerHeapAllocator_s_alloc;

struct Target {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* buffer;       // +0x28
    uint32_t capacity;  // +0x30
    int32_t itemCount;  // +0x34
};

void hkbNodeInfo_dtor(Target* self) {
    int32_t count = self->itemCount;
    self->capacity = 0;
    if (count >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->BufFree(&hkContainerHeapAllocator_s_alloc, self->buffer, (count & 0x3fffffff) * 24);
    }
    self->buffer = nullptr;
    self->itemCount = 0x80000000;
}
}   // namespace f4m_14171cd60

// @f4 0x14171cdd0
// BSiStateTaggingGenerator::operator new   bsistatetagginggenerator.h:33
namespace f4m_14171cde0 {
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
void* BSiStateTaggingGenerator_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_14171cde0

// @f4 0x14171ce00
// hkbGeneratorSyncInfo::operator new   hkbgeneratorsyncinfo.h:27
namespace f4m_14171ce10 {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkbGeneratorSyncInfo_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
}
}   // namespace f4m_14171ce10

// @f4 0x14171ce30
// BSiStateTaggingGenerator::operator delete   bsistatetagginggenerator.h:33
namespace f4m_14171ce40 {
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
void BSiStateTaggingGenerator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171ce40

// @f4 0x14171ce80
// BSiStateTaggingStateListener::operator delete   bsistatetagginggenerator.h:102
namespace f4m_14171ce90 {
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
void BSiStateTaggingStateListener_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171ce90

// @f4 0x14171ced0
// hkbGenerator::operator delete   hkbgenerator.h:29
namespace f4m_14171cee0 {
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
void hkbGenerator_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171cee0

// @f4 0x14171cf20
// hkbNode::operator delete   hkbnode.h:196
namespace f4m_14171cf30 {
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
void hkbNode_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171cf30

// @f4 0x14171cf70
// hkbNodeInfo::operator delete   hkbnodeinfo.h:53
namespace f4m_14171cf80 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbNodeInfo_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace f4m_14171cf80

// @f4 0x14171cfb0
// hkbStateListener::operator delete   hkbstatelistener.h:29
namespace f4m_14171cfc0 {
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
void hkbStateListener_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171cfc0

// @f4 0x14171d010
// hkbGeneratorSyncInfo::operator=   hkbgeneratorsyncinfo.inl:17
namespace f4m_14171d020 {
struct Object;

struct Object
{
	char pad00[0x8e];
	unsigned char u8e;
};

unsigned __int64 hkString_memCpy(Object*, unsigned __int64, unsigned int);

void hkbGeneratorSyncInfo_op_assign(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = hkString_memCpy(apThis, auiArg1, 0xa8);
	unsigned __int64 v0 = r0;
	apThis->u8e = 0;
}
}   // namespace f4m_14171d020

// @f4 0x14171d050
// BSiStateTaggingGenerator::`scalar deleting destructor'
namespace f4m_14171d060 {
void hkbGenerator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSiStateTaggingGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSiStateTaggingGenerator(void* object, uint32_t flags) {
    hkbGenerator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14171d060

// @f4 0x14171d0b0
// BSiStateTaggingStateListener::`scalar deleting destructor'
namespace f4m_14171d0c0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSiStateTaggingStateListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSiStateTaggingStateListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14171d0c0

// @f4 0x14171d110
// hkbGenerator::`scalar deleting destructor'
namespace f4m_14171d120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbGenerator_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14171d120(hkObj* self, uint32_t flags) {
    hkbGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14171d120

// @f4 0x14171d170
// hkbNode::`scalar deleting destructor'
namespace f4m_14171d180 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14171d180(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14171d180

// @f4 0x14171d1d0
// hkbNodeInfo::`scalar deleting destructor'
namespace f4m_14171d1e0 {
class Allocator_14171d1e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_14171d1e0 hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct WorkDispatcher_14171d1e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadLocalData_14171d1e0 {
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
    WorkDispatcher_14171d1e0* dispatcher;  
};

struct BufferObject_14171d1e0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    void* data;        
    uint32_t field30;  
    int32_t count;     
};

BufferObject_14171d1e0* hkbNodeInfo_scalar_deleting_destructor(BufferObject_14171d1e0* buffer, uint32_t flags)
{
    int32_t count = buffer->count;
    buffer->field30 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 24;
        Allocator_14171d1e0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        ThreadLocalData_14171d1e0* tls = (ThreadLocalData_14171d1e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->dispatcher->unk10(buffer, 0x40);
    }

    return buffer;
}
}   // namespace f4m_14171d1e0

// @f4 0x14171d260
// hkbStateListener::`scalar deleting destructor'
namespace f4m_14171d270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14171d270(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14171d270

// @f4 0x14171d2c0
// IiStateTaggingListenerSingleton::OnStateListenerEnter   iistatetagginglistenersingleton.h:30
namespace f4m_14171d2d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkbContext;
class hkbStateMachine;

class IiStateTaggingListenerSingleton
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008(const hkbContext& context, const hkbStateMachine& machine, int state, int priority) = 0;
    virtual void unknown010(const hkbContext& context, const hkbStateMachine& machine, int state, int priority) = 0;
};

extern IiStateTaggingListenerSingleton* IiStateTaggingListenerSingleton_pInstance;

void IiStateTaggingListenerSingleton_OnStateListenerEnter(const hkbContext& arContext, const hkbStateMachine& arStateMachine, int aiState, int aiPriority)
{
    IiStateTaggingListenerSingleton* instance = IiStateTaggingListenerSingleton_pInstance;
    if (instance != nullptr)
    {
        instance->unknown008(arContext, arStateMachine, aiState, aiPriority);
    }
}
}   // namespace f4m_14171d2d0

// @f4 0x14171d2f0
// IiStateTaggingListenerSingleton::OnStateListenerExit   iistatetagginglistenersingleton.h:40
namespace f4m_14171d300 {
struct Service
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010(void* object, void* data, uint32_t first, uint32_t second) = 0;
};

extern Service* IiStateTaggingListenerSingleton_pInstance;

void IiStateTaggingListenerSingleton_OnStateListenerExit(void* object, void* data, uint32_t first, uint32_t second)
{
    Service* service = IiStateTaggingListenerSingleton_pInstance;
    if (service != NULL)
    {
        service->unknown010(object, data, first, second);
    }
}
}   // namespace f4m_14171d300

// @f4 0x14171d320
// hkArrayBase<hkbNodeChildInfo>::_reserve   hkarray.inl:76
namespace f4m_14171d330 {
struct HashSlot_14171d330
{
    uint32_t value;
};

struct HashTable_14171d330
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_14171d330* slot, void* key, HashTable_14171d330* table, int capacity, int mode);

HashSlot_14171d330* hkArrayBase_reserve(HashTable_14171d330* table, HashSlot_14171d330* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14171d330

// @f4 0x14171d400
// hkbGenerator::accessSyncInfo   hkbgenerator.inl:13
namespace f4m_14171d410 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
    }

    char pad00[0xa8];
};

class hkbGenerator
{
public:
    hkbGeneratorSyncInfo& accessSyncInfo();

    char pad00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
};

// src: PC_PDB_2019 0x14171d410
hkbGeneratorSyncInfo& hkbGenerator::accessSyncInfo()
{
    if (!m_syncInfo)
        m_syncInfo = new hkbGeneratorSyncInfo();
    return *m_syncInfo;
}
}   // namespace f4m_14171d410

// @f4 0x14171d460
// hkbNode::activate   hkbnode.h:229
namespace f4m_14171d470 {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void activate(const hkbContext& context);
};

// src: PC_PDB_2019 0x14171d470
void hkbNode::activate(const hkbContext& context)
{
}
}   // namespace f4m_14171d470

// @f4 0x14171d470
// hkbNode::deactivate   hkbnode.h:250
namespace f4m_14171d480 {
class hkbContext;

class hkbNode
{
public:
    virtual void deactivate(hkbContext const& context);
};

// src: PC_PDB_2019 0x14171d480
void hkbNode::deactivate(hkbContext const& context)
{
}
}   // namespace f4m_14171d480

// @f4 0x14171d480
// hkbNode::discardNodeInfo   hkbnode.inl:102
namespace f4m_14171d490 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    int m30; // +0x30
    int m34; // +0x34
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void hkbNode_discardNodeInfo(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        int value2 = apArg1->m48->m34;
        apArg1->m48->m30 = 0;
        if (value2 >= 0)
        {
            ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(value->m28, ((value2 & 0x3fffffff) + (value2 & 0x3fffffff) * 2) * 8);
        }
        value->m28 = 0;
        value->m34 = 0x80000000;
        Object4* result2 = (Object4*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(value, 0x40);
        apArg1->m48 = 0;
        return;
    }
    apArg1->m48 = 0;
}
}   // namespace f4m_14171d490

// @f4 0x14171d520
// hkbNode::getActiveEvents   hkbnode.h:367
namespace f4m_14171d530 {
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const;
};

// src: PC_PDB_2019 0x14171d530
void hkbNode::getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const
{
}
}   // namespace f4m_14171d530

// @f4 0x14171d530
// hkbNode::getActiveVariablesSpecial   hkbnode.h:374
namespace f4m_14171d540 {
struct hkbContext;
struct hkbEvent { void* m_payload; int m_id; void* m_sender; };
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d540
void hkbNode::getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const
{
}
}   // namespace f4m_14171d540

// @f4 0x14171d540
// hkbNode::getChildren   hkbnode.h:311
namespace f4m_14171d550 {
// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// src: PC_PDB_2019 0x14171d550
void hkbNode::getChildren(int flags, ChildrenInfo& childrenInfo)
{
}
}   // namespace f4m_14171d550

// @f4 0x14171d550
// hkbNode::getInternalState   hkbnode.h:349
namespace f4m_14171d560 {
struct hkbContext;
struct hkbEvent { void* m_payload; int m_id; void* m_sender; };
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d560
void hkbNode::getInternalState(hkReferencedObject& internalState) const
{
}
}   // namespace f4m_14171d560

// @f4 0x14171d560
// hkbNode::getInternalStateUser   hkbnode.h:353
namespace f4m_14171d570 {
class hkbBehaviorGraph;
class hkReferencedObject;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const;
};

// src: PC_PDB_2019 0x14171d570
void hkbNode::getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const
{
}
}   // namespace f4m_14171d570

// @f4 0x14171d570
// hkbNode::getMaxNumChildren   hkbnode.h:291
namespace f4m_14171d580 {
// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual int getMaxNumChildren(int flags);
};

// src: PC_PDB_2019 0x14171d580
int hkbNode::getMaxNumChildren(int flags)
{
    return 2;
}
}   // namespace f4m_14171d580

// @f4 0x14171d580
// hkbNode::handleEvent   hkbnode.h:245
namespace f4m_14171d590 {
class hkbContext;
class hkbEventPayload;
class hkbNode;

// src: PC_PDB_2019 (hkbEventBase), 16 bytes
class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

// src: PC_PDB_2019 (hkbEvent), 24 bytes
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;
};

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void handleEvent(const hkbContext& context, const hkbEvent e);
};

// src: PC_PDB_2019 0x14171d590
void hkbNode::handleEvent(const hkbContext& context, const hkbEvent e)
{
}
}   // namespace f4m_14171d590

// @f4 0x14171d590
// hkbNode::hasNodeInfo   hkbnode.inl:97
namespace f4m_14171d5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};


bool hkbNode_hasNodeInfo(Object* apArg1)
{
    return (apArg1->m48 != 0);
}
}   // namespace f4m_14171d5a0

// @f4 0x14171d5a0
// hkbStateListener::onEnterImplementation   hkbstatelistener.h:39
namespace f4m_14171d5b0 {
class hkbContext;
class hkbStateMachine;

// src: PC_PDB_2019 (hkbStateListener), 16 bytes
class hkbStateListener
{
public:
    virtual void onEnterImplementation(const hkbContext& context, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d5b0
void hkbStateListener::onEnterImplementation(const hkbContext& context, hkbStateMachine& sm)
{
}
}   // namespace f4m_14171d5b0

// @f4 0x14171d5b0
// hkbStateListener::onExitImplementation   hkbstatelistener.h:49
namespace f4m_14171d5c0 {
class hkbContext;
class hkbStateMachine;

class hkbStateListener
{
public:
    virtual void onExitImplementation(hkbContext const& context, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d5c0
void hkbStateListener::onExitImplementation(hkbContext const& context, hkbStateMachine& sm)
{
}
}   // namespace f4m_14171d5c0

// @f4 0x14171d5c0
// hkbStateListener::onUpdateImplementation   hkbstatelistener.h:44
namespace f4m_14171d5d0 {
class hkbContext;
class hkbStateMachine;

// src: PC_PDB_2019 (hkbStateListener), 16 bytes
class hkbStateListener
{
public:
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d5d0
void hkbStateListener::onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm)
{
}
}   // namespace f4m_14171d5d0

// @f4 0x14171d5d0
// hkbGenerator::preUpdate   hkbgenerator.h:79
namespace f4m_14171d5e0 {
class hkbContext;

class hkbGenerator
{
public:
    virtual void preUpdate(hkbContext const& context, float timestep);
};

// src: PC_PDB_2019 0x14171d5e0
void hkbGenerator::preUpdate(hkbContext const& context, float timestep)
{
}
}   // namespace f4m_14171d5e0

// @f4 0x14171d5e0
// hkbNode::precompute   hkbnode.h:336
namespace f4m_14171d5f0 {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void precompute(const hkbContext& context);
};

// src: PC_PDB_2019 0x14171d5f0
void hkbNode::precompute(const hkbContext& context)
{
}
}   // namespace f4m_14171d5f0

// @f4 0x14171d5f0
// hkbNode::setInternalState   hkbnode.h:357
namespace f4m_14171d600 {
class hkReferencedObject;

class hkbNode
{
public:
    virtual void setInternalState(hkReferencedObject const& internalState);
};

// src: PC_PDB_2019 0x14171d600
void hkbNode::setInternalState(hkReferencedObject const& internalState)
{
}
}   // namespace f4m_14171d600

// @f4 0x14171d600
// hkbNode::setInternalStateUser   hkbnode.h:363
namespace f4m_14171d610 {
class hkbContext;
class hkReferencedObject;
class hkbNodeInternalStateInfo;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& internalState,
        hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap);
};

// The base node stores no user state.
// src: PC_PDB_2019 0x14171d610
void hkbNode::setInternalStateUser(const hkbContext& context, const hkReferencedObject& internalState,
    hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap)
{
}
}   // namespace f4m_14171d610

// @f4 0x14171d610
// hkArray<hkbNodeChildInfo,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_14171d620 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkBool
{
public:
    hkBool() : m_bool(0) {}

private:
    char m_bool;
};

class hkbNode;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0) {}

    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x14171d620
template <>
void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkbNodeChildInfo));
    }
    int count = size - m_size;
    hkbNodeChildInfo* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkbNodeChildInfo();
    }
    m_size = size;
}
}   // namespace f4m_14171d620

// @f4 0x14171d6a0
// hkbGenerator::startEcho   hkbgenerator.h:66
namespace f4m_14171d6b0 {
// src: PC_PDB_2019 (hkbGenerator), 136 bytes
class hkbGenerator
{
public:
    virtual void startEcho(float echoDuration);
};

// src: PC_PDB_2019 0x14171d6b0
void hkbGenerator::startEcho(float echoDuration)
{
}
}   // namespace f4m_14171d6b0

// @f4 0x14171d6b0
// hkbNode::update   hkbnode.h:237
namespace f4m_14171d6c0 {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void update(const hkbContext& context, float timestep);
};

// src: PC_PDB_2019 0x14171d6c0
void hkbNode::update(const hkbContext& context, float timestep)
{
}
}   // namespace f4m_14171d6c0
