#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1418a99d0
// hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator   hkbbehaviorreferencegenerator.cpp:20
namespace f4m_1418a99e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    unsigned char m88; // +0x88
};

extern unsigned char DAT_142dc2218[];
extern unsigned char DAT_142dce0f8[];
void hkStringPtr_ctor(void*);
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor(void*, int);

void* hkbBehaviorReferenceGenerator_ctor(Object* apArg1)
{
    hkbNode_ctor(apArg1, 2);
    apArg1->m0 = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    apArg1->m0 = DAT_142dce0f8;
    apArg1->m78 = 0;
    hkStringPtr_ctor(&apArg1->m88);
    return apArg1;
}
}   // namespace f4m_1418a99e0

// @f4 0x1418a9a30
// hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator   hkbbehaviorreferencegenerator.cpp:27
namespace f4m_1418a9a40 {
class hkReferencedObject_1418a9a40
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a

    void addReference() throw()
    {
        if (m_memSizeAndFlags)
        {
            long old, desired;
            do
            {
                old = *(long*)&m_referenceCount;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, desired, old) != old);
        }
    }
};

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& other) throw();
    const char* m_stringAndFlag;
};

class hkbNode_FUN_1418bb5a0
{
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0& other) throw();
    virtual void Update();

    uint8_t pad08[0x30 - 0x08];
    void* m_variableBindingSet;     // 0x30
    uint8_t pad38[0x50 - 0x38];
};

class hkbGeneratorPartitionInfo_FUN_141872490
{
public:
    hkbGeneratorPartitionInfo_FUN_141872490() throw();
    unsigned char info[0x28];
    void* m_partition78;    // 0x78
    unsigned char tail[0x8];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb5a0
{
public:
    hkbGenerator(const hkbGenerator& other) throw() : hkbNode_FUN_1418bb5a0(other) { m_partitionInfo.m_partition78 = 0; }
    virtual void Update();
public:
    hkbGeneratorPartitionInfo_FUN_141872490 m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    hkbBehaviorReferenceGenerator(const hkbBehaviorReferenceGenerator& that) throw();
    virtual void Update();

    hkStringPtr m_behaviorName;                 // 0x88
    hkReferencedObject_1418a9a40* m_behavior;   // 0x90
};

// src: PC_PDB_2019 0x1418a9a40
hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator(const hkbBehaviorReferenceGenerator& that) throw()
    : hkbGenerator(that), m_behaviorName(that.m_behaviorName)
{
    m_behavior = that.m_behavior;
    if (m_behavior && !m_variableBindingSet)
        m_behavior->addReference();
}
}   // namespace f4m_1418a9a40

// @f4 0x1418a9ae0
// hkbBehaviorReferenceGenerator::~hkbBehaviorReferenceGenerator   hkbbehaviorreferencegenerator.cpp:38
namespace f4m_1418a9af0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    uint8_t pad38[0x50];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    void* m90; // +0x90
};


extern unsigned char DAT_142dce0f8[];
void hkStringPtr_dtor(void*);
void hkbGenerator_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbBehaviorReferenceGenerator_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dce0f8;
    if (apArg1->m90 != 0 && apArg1->m30 == 0)
    {
        HkRemoveReference(apArg1->m90);
    }
    hkStringPtr_dtor(&apArg1->m88);
    hkbGenerator_dtor(apArg1);
}
}   // namespace f4m_1418a9af0

// @f4 0x1418a9b60
// hkbBehaviorReferenceGenerator::getChildren   hkbbehaviorreferencegenerator.cpp:58
namespace f4m_1418a9b70 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getChildren@hkbBehaviorReferenceGenerator@@UEAAXHAEAUChildrenInfo@hkbNode@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/BehaviorReference/hkbBehaviorReferenceGenerator.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkClass;
struct hkJob;
class hkPseudoRandomGenerator;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBehaviorReferenceGenerator;
class hkbBindable;
class hkbCustomIdSelector;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
enum hkJobSpuType {};
enum hkJobType {};
enum hkbNodeType {};
class hkbGeneratorPartitionInfo
{
public:
	uint32_t m_boneMask[8];
	unsigned int m_partitionMask[1];
	short m_numBones;
	short m_numMaxPartitions;
};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	struct ChildrenInfo;
	enum CloneState {};
	struct ChildrenInfo
	{
		hkArray<hkbNodeChildInfo,hkContainerHeapAllocator>& m_childInfos;
	};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};
class hkbGenerator : public hkbNode
{
public:
	hkbGeneratorPartitionInfo m_partitionInfo;
	hkbGeneratorSyncInfo* m_syncInfo;
	char m_pad[4];
};
class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
	hkStringPtr m_behaviorName;
	virtual void getChildren(int flags, hkbNode::ChildrenInfo & childrenInfo);
	hkbBehaviorGraph* m_behavior;
};
class hkbBehaviorGraph : public hkbGenerator
{
public:
	class GenerateWorkingData;
	class GlobalTransitionData;
	struct StateMachineInfo;
	enum VariableMode {};
	hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;
	hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;
	hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;
	hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;
	hkRefPtr<hkbGenerator> m_rootGenerator;
	hkRefPtr<hkbBehaviorGraphData> m_data;
	hkPseudoRandomGenerator* m_pseudoRandomGenerator;
	hkRefPtr<hkbBehaviorGraph> m_template;
	hkbGenerator* m_rootGeneratorClone;
	hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;
	hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;
	hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
	hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
	hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
	hkbVariableValueSet* m_variableValueSet;
	hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
	hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;
	hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;
	hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;
	hkbNodePartitionInfo* m_nodePartitionInfo;
	int m_numIntermediateOutputs;
	hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;
	hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;
	hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;
	hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;
	hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;
	hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;
	unsigned short m_nextUniqueId;
	hkBool m_isActive;
	hkBool m_isLinked;
	hkBool m_updateActiveNodes;
	hkBool m_updateActiveNodesForEnable;
	hkBool m_checkNodeValidity;
	hkBool m_stateOrTransitionChanged;
};
struct hkbNodeChildInfo
{
	hkbNodeChildInfo() throw() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
	hkbNode* m_node;
	hkbNode* m_nodeClone;
	hkBool m_ignoreEvents;
	hkBool m_reset;
	hkBool m_syncToParent;
	hkBool m_stopped;
};
void hkbBehaviorReferenceGenerator::getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo)
{
    if (m_behavior && 0 == (8 & flags))
    {
        childrenInfo.m_childInfos.setSize(1);
        childrenInfo.m_childInfos[0].m_node = m_behavior;
        if (1 & flags)
        {
            childrenInfo.m_childInfos[0].m_syncToParent = true;
        }
    }
}
}   // namespace f4m_1418a9b70

// @f4 0x1418a9c60
// hkbBehaviorReferenceGenerator::isValid   hkbbehaviorreferencegenerator.cpp:76
namespace f4m_1418a9c70 {
extern void hkStringPtr_op_assign(uint64_t, uint64_t);

uint8_t hkbBehaviorReferenceGenerator_isValid(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  if (*(int64_t *)(argument1 + 0x90) == 0) {
    hkStringPtr_op_assign((uint64_t)(argument3), (uint64_t)("You must provide a behavior."));
    return 0;
  }
  return 1;
}
}   // namespace f4m_1418a9c70

// @f4 0x1418a9ca0
// hkbBehaviorReferenceGenerator::cloneNode   hkbbehaviorreferencegenerator.cpp:87
namespace f4m_1418a9cb0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbBehaviorReferenceGenerator_ctor_2(uint64_t, uint64_t);

void hkbBehaviorReferenceGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  if (value1 == 0) {
    return;
  }
  hkbBehaviorReferenceGenerator_ctor_2((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1418a9cb0

// @f4 0x1418a9cf0
// hkbBehaviorReferenceGenerator::generate   hkbbehaviorreferencegenerator.cpp:95
namespace f4m_1418a9d00 {
class hkbContext;
class hkbGeneratorOutput;

class hkbGeneratorOutputUtils {
public:
    static void copyGeneratorOutput(const hkbGeneratorOutput& input, hkbGeneratorOutput& output);
};

class hkbBehaviorReferenceGenerator {
public:
    virtual void generate(
        const hkbContext& context,
        const hkbGeneratorOutput** activeChildrenOutput,
        hkbGeneratorOutput& output,
        float timeOffset) const;
};

// src: PC_PDB_2019 0x1418a9d00
void hkbBehaviorReferenceGenerator::generate(
    const hkbContext&,
    const hkbGeneratorOutput** activeChildrenOutput,
    hkbGeneratorOutput& output,
    float) const {
    if (&output != activeChildrenOutput[0]) {
        hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
    }
}
}   // namespace f4m_1418a9d00

// @f4 0x1418a9d10
// hkbBehaviorReferenceGenerator::canRecycleOutput   hkbbehaviorreferencegenerator.cpp:106
namespace f4m_1418a9d20 {
struct Obj_1418a9d20
{
    bool hkbBehaviorReferenceGenerator_canRecycleOutput();
};

bool Obj_1418a9d20::hkbBehaviorReferenceGenerator_canRecycleOutput()
{
    return true;
}
}   // namespace f4m_1418a9d20

// @f4 0x1418a9d20
// hkbBehaviorReferenceGenerator::updateSync   hkbbehaviorreferencegenerator.cpp:111
namespace f4m_1418a9d30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x78];
    Object7* m78; // +0x78
    uint8_t pad80[0x10];
    void* m90; // +0x90
};

struct Object4
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct Object5
{
    uint8_t pad0[0x58];
    Object6* m58; // +0x58
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object7
{
    uint8_t pad0[0x8e];
    unsigned char m8e; // +0x8e
};

extern int hkMemoryRouter_s_memoryRouter;
void hkString_memCpy(void*, void*, int);
Object4* hkbBehaviorGraph_getNodeClone(void*, void*);
void* hkbGeneratorSyncInfo_ctor(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

void hkbBehaviorReferenceGenerator_updateSync(Object3* apArg1, Object* apArg2)
{
    void* value = apArg2->m8;
    if (apArg2->m8 == 0)
    {
        value = apArg2->m0->m80;
    }
    Object4* result = (Object4*)(hkbBehaviorGraph_getNodeClone(value, apArg1->m90));
    void* value8 = result->m78;
    if (apArg1->m78 == 0)
    {
        void* value3 = result->m78;
        Object5* result2 = (Object5*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* result3 = result2->m58->vf1(0xa8);
        void* value7 = result3;
        if (result3 != 0)
        {
            void* result4 = hkbGeneratorSyncInfo_ctor(result3);
            value7 = result4;
        }
        apArg1->m78 = (Object7*)value7;
        value8 = value3;
    }
    Object7* value9 = apArg1->m78;
    hkString_memCpy(apArg1->m78, value8, 0xa8);
    value9->m8e = 0;
}
}   // namespace f4m_1418a9d30

// @f4 0x1418a9db0
// hkbBehaviorReferenceGenerator::setBehavior   hkbbehaviorreferencegenerator.cpp:119
namespace f4m_1418a9dc0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkbBehaviorGraph
{
public:
    uint8_t unknown000[8];
    uint32_t referenceCount;
};

class hkbBehaviorReferenceGenerator
{
public:
    void hkbBehaviorReferenceGenerator_setBehavior(hkbBehaviorGraph* behavior);

    uint8_t unknown000[0x30];
    uint64_t unknown030;
    uint8_t unknown038[0x58];
    hkbBehaviorGraph* behaviorReference;
};

void hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator_setBehavior(hkbBehaviorGraph* behavior)
{
    behaviorReference = behavior;
    if (behavior != 0 && unknown030 == 0 && ((behavior->referenceCount >> 16) & 0xFFFF) != 0)
    {
        uint32_t current;
        uint32_t updated;
        do
        {
            current = behavior->referenceCount;
            updated = (current + 1) ^ current;
            updated = (updated & 0xffff) ^ current;
        } while (_InterlockedCompareExchange((long*)&behavior->referenceCount, (long)updated, (long)current) != (long)current);
    }
}
}   // namespace f4m_1418a9dc0

// @f4 0x1418a9e50
// hkbBehaviorReferenceGenerator::operator new   hkbbehaviorreferencegenerator.h:32
namespace f4m_1418a9e60 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbBehaviorReferenceGenerator_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418a9e60

// @f4 0x1418a9e80
// hkbBehaviorReferenceGenerator::operator delete   hkbbehaviorreferencegenerator.h:32
namespace f4m_1418a9e90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbBehaviorReferenceGenerator_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418a9e90

// @f4 0x1418a9ed0
// hkbBehaviorReferenceGenerator::`scalar deleting destructor'
namespace f4m_1418a9ee0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorReferenceGenerator_dtor(void* self);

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

hkObj* target_1418a9ee0(hkObj* self, uint32_t flags) {
    hkbBehaviorReferenceGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418a9ee0
