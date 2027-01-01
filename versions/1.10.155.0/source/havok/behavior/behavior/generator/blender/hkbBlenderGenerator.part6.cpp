#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418cb3d0
// hkbBlenderGenerator::hkbBlenderGenerator   hkbblendergenerator.cpp:37
namespace f4m_1418cb3e0 {
extern "C" void* DAT_142dc2218;
extern "C" void* DAT_142dd0378;
void hkbNode_ctor(void*, int);
void hkbGeneratorPartitionInfo_ctor(void*);

struct hkbNode {
    void* vftable;
    uint8_t pad08[0x48];

    hkbNode(int type)
    {
        hkbNode_ctor(this, type);
    }
};

struct hkbGeneratorPartitionInfo {
    uint8_t data[0x28];

    hkbGeneratorPartitionInfo(int)
    {
        hkbGeneratorPartitionInfo_ctor(this);
    }
};

struct hkbGenerator : hkbNode {
    hkbGeneratorPartitionInfo m_partitionInfo;
    void* m78;
    uint8_t pad80[0x8];

    hkbGenerator(int type)
        : hkbNode(type)
        , m_partitionInfo((vftable = &DAT_142dc2218, 0))
    {
        m78 = 0;
    }
};

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct M9C {
    uint8_t v;
    M9C() : v(0) {}
};

struct MDC {
    uint16_t v;
    MDC() : v(0) {}
};

struct hkbBlenderGenerator_ctor : hkbGenerator {
    void* m88;
    int32_t m90;
    float m94;
    int16_t m98;
    uint16_t m9a;
    M9C m9c;
    hkArray ma0;
    hkArray mb0;
    hkArray mc0;
    void* md0;
    int32_t md8;
    MDC mdc;

    hkbBlenderGenerator_ctor();
};

hkbBlenderGenerator_ctor::hkbBlenderGenerator_ctor()
    : hkbGenerator(3)
    , m88((vftable = &DAT_142dd0378, (void*)0))
    , m90(0)
    , m94(1.0f)
    , m98(-1)
    , m9a(0)
    , m9c()
    , md0(0)
    , md8(0)
    , mdc()
{
}
}   // namespace f4m_1418cb3e0

// @f4 0x1418cb870
// hkbBlenderGenerator::collectBindables   hkbblendergenerator.cpp:97
namespace f4m_1418cb880 {
class hkbBindable;

class hkbBindableCollector {
public:
    virtual void collectBindable(hkbBindable* bindable) = 0;
};

class hkbBindable {
public:
    virtual ~hkbBindable();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void collectBindables(hkbBindableCollector& collector);

    uint8_t bindableData[0x28];
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    int32_t getSize() const { return m_size; }
    T& operator[](int32_t i) { return m_data[i]; }
};

class hkbBlenderGeneratorChild : public hkbBindable {
};

class hkbGenerator : public hkbBindable {
public:
    uint8_t generatorData[0x88 - 0x30];
};

// src: PC_PDB_2019 0x1418cb880
class hkbBlenderGenerator : public hkbGenerator {
public:
    virtual void collectBindables(hkbBindableCollector& collector);

    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter;
    float m_maxCyclicBlendParameter;
    int16_t m_indexOfSyncMasterChild;
    int16_t m_flags;
    bool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*> m_children;
};

void hkbBlenderGenerator::collectBindables(hkbBindableCollector& collector)
{
    collector.collectBindable(this);
    int32_t numChildren = m_children.getSize();
    for (int32_t i = 0; i < numChildren; i++) {
        m_children[i]->collectBindables(collector);
    }
}
}   // namespace f4m_1418cb880

// @f4 0x1418cb8f0
// hkbBlenderGenerator::activate   hkbblendergenerator.cpp:111
namespace f4m_1418cb900 {
// src: PC_PDB_2019 0x1418cb900 (hkbBlenderGenerator::activate, Havok/Behavior/Behavior/Generator/Blender/hkbBlenderGenerator.cpp)
// Resets the blend interval, sizes the per-child internal states to the child count and clears them, then asks the
// behavior graph to update its active nodes if the children's active flags changed.

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: Havok (hkString::memSet), called by placeholder: the shared map binds another name here
void hkString_memSet(void* dst, int c, int n);

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* begin() { return m_data; }

    void reserveExactly(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, sizeof(T));
    }

    void reserve(int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newCapacity = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(T));
        }
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

class hkbContext;

// src: Havok (hkBool)
class hkBool
{
public:
    hkBool& operator=(bool b) { m_bool = b ? 1 : 0; return *this; }

    char m_bool;
};

// src: Havok (hkbNode)
class hkbNode
{
public:
    virtual ~hkbNode();
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    char unk08[0xa0 - 0x08];
};

// src: Havok (hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool activeNodesChanged);
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    char unk00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;   // 80
};

// src: Havok (hkbContext)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }

    hkbCharacter* m_character;           // 00
    hkbBehaviorGraph* m_rootBehavior;    // 08
    hkbBehaviorGraph* m_behavior;        // 10
};

class hkbBlenderGeneratorChild;

// src: PC_PDB_2019 (hkbBlenderGenerator)
class hkbBlenderGenerator : public hkbGenerator
{
public:
    // src: Havok (hkbBlenderGenerator::ChildInternalState)
    struct ChildInternalState
    {
        bool m_isActive;
        bool m_syncNextFrame;
    };

    virtual void activate(const hkbContext& context);

private:
    bool updateChildrenActiveFlags();

public:

    hkArray<hkbBlenderGeneratorChild*> m_children;                // a0
    hkArray<ChildInternalState> m_childrenInternalStates;         // b0
    hkArray<short> m_sortedChildren;                              // c0
    float m_endIntervalWeight;                                    // d0
    int m_numActiveChildren;                                      // d4
    short m_beginIntervalIndex;                                   // d8
    short m_endIntervalIndex;                                     // da
    hkBool m_initSync;                                              // dc
    hkBool m_doSubtractiveBlend;                                    // dd
};

void hkbBlenderGenerator::activate(const hkbContext& context)
{
    m_beginIntervalIndex = 0;
    m_endIntervalIndex = 0;
    m_endIntervalWeight = 0.0f;
    m_initSync = true;

    int numChildren = m_children.getSize();
    m_childrenInternalStates.reserveExactly(numChildren);
    m_childrenInternalStates.setSize(numChildren);
    hkString_memSet(m_childrenInternalStates.begin(), 0, numChildren * sizeof(ChildInternalState));

    if (updateChildrenActiveFlags())
        context.getRootBehavior()->requestUpdateActiveNodes(context, this, true);
}
}   // namespace f4m_1418cb900

// @f4 0x1418cbb40
// hkbBlenderGenerator::deactivate   hkbblendergenerator.cpp:141
namespace f4m_1418cbb50 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void releaseMemory() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    void clearAndDeallocate() {
        m_size = 0;
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBool {
public:
    char m_bool;

    hkBool& operator=(bool b) {
        m_bool = static_cast<char>(b);
        return *this;
    }
};

class hkbContext;
class hkbBlenderGeneratorChild;

class hkbGenerator {
public:
    virtual ~hkbGenerator();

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
};

class hkbBlenderGenerator : public hkbGenerator {
public:
    struct ChildInternalState {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };

    virtual void deactivate(const hkbContext& context);

    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter;
    float m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild;
    short m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*, hkContainerHeapAllocator> m_children;
    hkArray<ChildInternalState, hkContainerHeapAllocator> m_childrenInternalStates;
    hkArray<short, hkContainerHeapAllocator> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
};

// src: PC_PDB_2019 0x1418cbb50
void hkbBlenderGenerator::deactivate(const hkbContext& context) {
    m_sortedChildren.clearAndDeallocate();
    const int numChildren = m_childrenInternalStates.getSize();
    for (int i = 0; i < numChildren; i++) {
        m_childrenInternalStates[i].m_isActive = false;
    }
    m_numActiveChildren = 0;
}
}   // namespace f4m_1418cbb50

// @f4 0x1418cbbe0
// hkbBlenderGenerator::getMaxNumChildren   hkbblendergenerator.cpp:349
namespace f4m_1418cbbf0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    int ma8; // +0xa8
    uint8_t padac[0x28];
    int md4; // +0xd4
};


int hkbBlenderGenerator_getMaxNumChildren(Object* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        return apArg1->md4;
    }
    return apArg1->ma8;
}
}   // namespace f4m_1418cbbf0

// @f4 0x1418cbc00
// hkbBlenderGenerator::getChildren   hkbblendergenerator.cpp:361
namespace f4m_1418cbc10 {
class hkbNode;
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
};

class hkbBlenderGeneratorChild
{
public:
    char m_childPad[0x30];
    hkbNode* m_generator;
};

class hkbBlenderGenerator : public hkbNode
{
public:
    struct ChildInternalState
    {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);

    char m_pad0[0x98 - 8];
    hkInt16 m_indexOfSyncMasterChild;
    hkInt16 m_flags;
    char m_pad1[0xa0 - 0x9c];
    hkArray<hkbBlenderGeneratorChild*> m_children;
    hkArray<ChildInternalState> m_childrenInternalStates;
};

// src: PC_PDB_2019 0x1418cbc10
void hkbBlenderGenerator::getChildren(int flags, ChildrenInfo& childrenInfo)
{
    const bool syncAll = (m_flags & 1) && (flags & 1);
    const int n = m_children.getSize();
    int count = 0;
    unsigned int activeOnly = flags & 1;
    if (activeOnly && m_childrenInternalStates.getSize() != m_children.getSize())
    {
        return;
    }
    for (int i = 0; i < n; ++i)
    {
        if (activeOnly && !m_childrenInternalStates.begin()[i].m_isActive)
        {
            continue;
        }
        if (!m_children.begin()[i]->m_generator)
        {
            continue;
        }
        childrenInfo.m_childInfos.setSize(count + 1);
        childrenInfo.m_childInfos[count].m_node = m_children.begin()[i]->m_generator;
        bool sync;
        if (syncAll)
        {
            sync = true;
        }
        else
        {
            sync = (i == m_indexOfSyncMasterChild);
        }
        childrenInfo.m_childInfos[count].m_syncToParent = sync;
        count++;
    }
}
}   // namespace f4m_1418cbc10

// @f4 0x1418cbe90
// hkbBlenderGenerator::cloneNode   hkbblendergenerator.cpp:442
namespace f4m_1418cbea0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbBlenderGenerator_ctor_2(uint64_t, uint64_t);

void hkbBlenderGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe0));
  if (value1 == 0) {
    return;
  }
  hkbBlenderGenerator_ctor_2((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1418cbea0

// @f4 0x1418cbee0
// hkbBlenderGenerator::generate   hkbblendergenerator.cpp:462
namespace f4m_1418cbef0 {
// addr: 0x1418cbef0
// src: reasoned; forwards a blender generator's generate call to the shared blending routine

class hkbBlenderGenerator;
class hkbGeneratorOutput;
class hkQsTransformf;
class hkaSkeleton;

struct TrackHeader_1418cbef0 {
    char pad00[0x14];
    int16_t dataOffset;
};

struct Tracks_1418cbef0 {
    TrackHeader_1418cbef0* header;
};

struct Rig_1418cbef0 {
    char pad00[0x38];
    const hkQsTransformf* referencePose;
};

struct Setup_1418cbef0 {
    char pad00[0x20];
    Rig_1418cbef0* skeleton;
};

struct ContextData_1418cbef0 {
    char pad00[0x30];
    Tracks_1418cbef0* tracks;
    char pad38[0x40];
    Setup_1418cbef0* setup;
};

struct Context_1418cbef0 {
    ContextData_1418cbef0* data;
};

class UtilsBase_1418cbef0 {
};

class hkbBlenderGeneratorUtils : public UtilsBase_1418cbef0
{
public:
    static void generateInternal(const hkbBlenderGenerator& gen, const hkbGeneratorOutput** childOutputs, hkbGeneratorOutput& output, const hkQsTransformf& worldFromModel, const hkaSkeleton* skeleton, const hkQsTransformf* referencePose);
};

void hkbBlenderGenerator_generate(const hkbBlenderGenerator& gen, const Context_1418cbef0& context, const hkbGeneratorOutput** childOutputs, hkbGeneratorOutput& output)
{
    ContextData_1418cbef0* data = context.data;
    Tracks_1418cbef0* tracks = data->tracks;
    Rig_1418cbef0* skeleton = data->setup->skeleton;
    hkbBlenderGeneratorUtils::generateInternal(gen, childOutputs, output, *(const hkQsTransformf*)((char*)tracks->header + tracks->header->dataOffset), (const hkaSkeleton*)skeleton, skeleton->referencePose);
}
}   // namespace f4m_1418cbef0

// @f4 0x1418ccc70
// hkbBlenderGenerator::setLocalTime   hkbblendergenerator.cpp:313
namespace f4m_1418ccc80 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
};


void hkbBlenderGenerator_setLocalTime(Object* apArg1)
{
    apArg1->vf25();
}
}   // namespace f4m_1418ccc80

// @f4 0x1418ccc80
// hkbBlenderGenerator::startEcho   hkbblendergenerator.cpp:452
namespace f4m_1418ccc90 {
class hkbBlenderGenerator
{
public:
    virtual void startEcho(float echoDuration);

    char m_generatorBase[0xCC];
    int m_numActiveChildren;
    short m_beginIntervalIndex;
    short m_endIntervalIndex;
    bool m_initSync;
    bool m_doSubtractiveBlend;
};

// Echoes are not blended: just resync the children on the next update.
// src: PC_PDB_2019 0x1418ccc90
void hkbBlenderGenerator::startEcho(float echoDuration)
{
    m_initSync = true;
}
}   // namespace f4m_1418ccc90

// @f4 0x1418ccc90
// hkbBlenderGenerator::setGenerator   hkbblendergenerator.cpp:473
namespace f4m_1418ccca0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setGenerator@hkbBlenderGenerator@@QEAAXHPEAVhkbGenerator@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Blender/hkbBlenderGenerator.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkClass;
class hkPseudoRandomGenerator;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbBindableCollector;
class hkbBlenderGenerator;
class hkbBlenderGeneratorChild;
class hkbBoneWeightArray;
class hkbContext;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableBindingSet;
class hkbVariableValueSet;
enum hkbNodeType {};
class hkbGeneratorPartitionInfo
{
public:
	unsigned int m_boneMask[8];
	unsigned int m_partitionMask[1];
	short m_numBones;
	short m_numMaxPartitions;
};
class hkbBindable : public hkReferencedObject
{
public:
	hkbBindable() throw() : m_variableBindingSet(0), m_areBindablesCached(false), m_hasEnableChanged(false) {}
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	enum CloneState {};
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
class hkbBlenderGenerator : public hkbGenerator
{
public:
	struct ChildInternalState;
	void setGenerator(int index, hkbGenerator * generator);
	float m_referencePoseWeightThreshold;
	float m_blendParameter;
	float m_minCyclicBlendParameter;
	float m_maxCyclicBlendParameter;
	short m_indexOfSyncMasterChild;
	short m_flags;
	hkBool m_subtractLastChild;
	hkArray<hkbBlenderGeneratorChild *,hkContainerHeapAllocator> m_children;
	hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator> m_childrenInternalStates;
	hkArray<short,hkContainerHeapAllocator> m_sortedChildren;
	float m_endIntervalWeight;
	int m_numActiveChildren;
	short m_beginIntervalIndex;
	short m_endIntervalIndex;
	hkBool m_initSync;
	hkBool m_doSubtractiveBlend;
};
class hkbVariableBindingSet : public hkReferencedObject
{
public:
	struct Binding;
	hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator> m_bindings;
	int m_indexOfBindingToEnable;
	hkBool m_hasOutputBinding;
	hkBool m_initializedOffsets;
};
class hkbBlenderGeneratorChild : public hkbBindable
{
public:
	hkbBlenderGeneratorChild() throw() : m_generator(0), m_boneWeights(0), m_weight(1.0f), m_worldFromModelWeight(1.0f) {}
	hkbGenerator* m_generator;
	hkRefPtr<hkbBoneWeightArray> m_boneWeights;
	float m_weight;
	float m_worldFromModelWeight;
	unsigned char pad_0048[0x8];
};
class hkbBoneWeightArray : public hkbBindable
{
public:
	hkArray<float,hkContainerHeapAllocator> m_boneWeights;
};
typedef hkbVariableBindingSet hkbVariableBindingSet_t;
typedef hkbBoneWeightArray hkbBoneWeightArray_t;
void hkbBlenderGenerator::setGenerator(int index, hkbGenerator* generator)
{
    if (generator)
    {
        generator->addReference();
    }
    if (m_children.getSize() <= index)
    {
        m_children.setSize(index + 1, 0);
        m_children[index] = new hkbBlenderGeneratorChild();
    }
    else
    {
        hkbGenerator* old = m_children[index]->m_generator;
        if (old)
        {
            old->removeReference();
        }
    }
    m_children[index]->m_generator = generator;
}
}   // namespace f4m_1418ccca0

// @f4 0x1418cd530
// hkbBlenderGenerator::hkbBlenderGenerator   hkbblendergenerator.cpp:69
namespace f4m_1418cd540 {
struct Node;
struct Binding;

// src: Havok hkFinishLoadedObjectFlag note
struct FinishFlag {
    int32_t finishing;
};

void hkbNode_ctor_2(Node* node, FinishFlag flag) throw();
void hkbGeneratorPartitionInfo_ctor(Binding* binding) throw();

// src: RTTI hkbGenerator
extern void* DAT_142dc2218[];
// src: RTTI hkbBlenderGenerator
extern void* DAT_142dd0378[];

// src: Havok hkArray note
struct HkArray {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
    HkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

// src: reasoned name
struct Node {
    void** vtable;
    char unknown008[0x3b];
    uint8_t type;
    char unknown044[0xc];
    Node(FinishFlag flag) { hkbNode_ctor_2(this, flag); }
};

// src: RTTI hkbGenerator
struct GeneratorHead : Node {
    GeneratorHead(FinishFlag flag) : Node(flag) { vtable = DAT_142dc2218; }
};

// src: reasoned name
struct Binding {
    char unknown000[0x60];
    Binding() { hkbGeneratorPartitionInfo_ctor(this); }
};

// src: RTTI hkbGenerator
struct Generator : GeneratorHead {
    Binding binding;
    Generator(FinishFlag flag) : GeneratorHead(flag) {}
};

// src: RTTI hkbBlenderGenerator
struct BlenderHead : Generator {
    BlenderHead(FinishFlag flag) : Generator(flag) { vtable = DAT_142dd0378; }
};

// src: RTTI hkbBlenderGenerator
struct BlenderGenerator : BlenderHead {
    HkArray children;
    HkArray weights;

    BlenderGenerator(FinishFlag flag);
};

BlenderGenerator::BlenderGenerator(FinishFlag flag)
    : BlenderHead(flag)
{
    if (flag.finishing)
        type = 3;
}
}   // namespace f4m_1418cd540

// @f4 0x1418cd5b0
// hkbBehaviorGraph::accessSyncInfo<0>   hkbbehaviorgraph.inl:246
namespace f4m_1418cd5c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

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
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char pad00[0xa8];
};

class hkbNode
{
public:
    char pad00[0x78];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char pad80[8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbNode* getNodeClone(hkbNode* node) const throw();

    template <int N>
    hkbGeneratorSyncInfo& accessSyncInfo(const hkbGenerator* gen);

    char pad88[0x1b0 - 0x88];
};

// src: PC_PDB_2019 0x1418cd5c0
template <>
hkbGeneratorSyncInfo& hkbBehaviorGraph::accessSyncInfo<0>(const hkbGenerator* gen)
{
    hkbGenerator* clone = static_cast<hkbGenerator*>(getNodeClone(const_cast<hkbGenerator*>(gen)));
    if (!clone->m_syncInfo)
        clone->m_syncInfo = new hkbGeneratorSyncInfo();
    return *clone->m_syncInfo;
}
}   // namespace f4m_1418cd5c0

// @f4 0x1418cd610
// hkAlgorithm::bubbleSort<short,LessThan>   hksort.inl:250
namespace f4m_1418cd620 {
// src: PC_PDB_2019 0x1418cd620
// hkAlgorithm::bubbleSort<short, LessThan>  (Havok/Behavior/Behavior/Generator/Blender/hkbBlenderGenerator.cpp)

struct hkbBlenderGeneratorChild {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    void* m_generator;
    void* m_boneWeights;
    float m_weight;
    float m_worldFromModelWeight;
};

struct LessThan {
    hkbBlenderGeneratorChild** m_children;
    bool operator()(short a, short b) const {
        return m_children[a]->m_weight < m_children[b]->m_weight;
    }
};

namespace hkAlgorithm {
template <typename T, typename L>
void bubbleSort(T* pArr, int iSize, L cmpLess)
{
    bool swapped = true;
    for (int i = 1; i < iSize && swapped; i++) {
        swapped = false;
        for (int j = 0; j < iSize - i; j++) {
            T a = pArr[j];
            T b = pArr[j + 1];
            if (cmpLess(b, a)) {
                pArr[j + 1] = a;
                swapped = true;
                pArr[j] = b;
            }
        }
    }
}
template void bubbleSort<short, LessThan>(short*, int, LessThan);
}
}   // namespace f4m_1418cd620

// @f4 0x1418ce120
// hkbBoneWeightArray::~hkbBoneWeightArray
namespace f4m_1418ce130 {
class Allocator_1418ce130 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct ValueBufferOwner_1418ce130 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* data;
    uint32_t unk38;
    int32_t count;
};

void hkbBindable_dtor(ValueBufferOwner_1418ce130* buffer);

void hkbBoneWeightArray_dtor(ValueBufferOwner_1418ce130* buffer)
{
    int32_t count = buffer->count;
    buffer->unk38 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_1418ce130* allocator = reinterpret_cast<Allocator_1418ce130*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    hkbBindable_dtor(buffer);
}
}   // namespace f4m_1418ce130

// @f4 0x1418ce180
// hkbBlenderGenerator::operator new   hkbblendergenerator.h:51
namespace f4m_1418ce190 {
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

void hkbBlenderGenerator_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418ce190

// @f4 0x1418ce1b0
// hkbBlenderGeneratorChild::operator new   hkbblendergeneratorchild.h:26
namespace f4m_1418ce1c0 {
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

void hkbBlenderGeneratorChild_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418ce1c0

// @f4 0x1418ce1e0
// hkbBoneWeightArray::operator new   hkbboneweightarray.h:23
namespace f4m_1418ce1f0 {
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

void hkbBoneWeightArray_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418ce1f0

// @f4 0x1418ce210
// hkbBlenderGenerator::operator delete   hkbblendergenerator.h:51
namespace f4m_1418ce220 {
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

void hkbBlenderGenerator_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418ce220

// @f4 0x1418ce260
// hkbBlenderGeneratorChild::operator delete   hkbblendergeneratorchild.h:26
namespace f4m_1418ce270 {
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

void hkbBlenderGeneratorChild_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418ce270

// @f4 0x1418ce2b0
// hkbBoneWeightArray::operator delete   hkbboneweightarray.h:23
namespace f4m_1418ce2c0 {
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

void hkbBoneWeightArray_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418ce2c0

// @f4 0x1418ce370
// hkbBlenderGenerator::`scalar deleting destructor'
namespace f4m_1418ce380 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBlenderGenerator_dtor(void* self);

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

hkObj* target_1418ce380(hkObj* self, uint32_t flags) {
    hkbBlenderGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418ce380

// @f4 0x1418ce3d0
// hkbBlenderGeneratorChild::`scalar deleting destructor'
namespace f4m_1418ce3e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBlenderGeneratorChild_dtor(void* self);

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

hkObj* target_1418ce3e0(hkObj* self, uint32_t flags) {
    hkbBlenderGeneratorChild_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418ce3e0

// @f4 0x1418ce430
// hkbBoneWeightArray::`scalar deleting destructor'
namespace f4m_1418ce440 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
    uint8_t padc[0x24];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkbBindable_dtor(Object*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkbBoneWeightArray_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    int value = apArg1->m3c;
    apArg1->m38 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m30, (value & 0x3fffffff) * 4);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    hkbBindable_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* result3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->vf2(apArg1, value4);
    }
    return apArg1;
}
}   // namespace f4m_1418ce440
