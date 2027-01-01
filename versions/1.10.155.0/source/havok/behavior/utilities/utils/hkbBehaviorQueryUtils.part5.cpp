#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <windows.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a7f5e0
// hkbBehaviorQueryUtils::getLoadedAnimations   hkbbehaviorqueryutils.cpp:56
namespace f4m_141a7f5f0 {
class hkaAnimationBinding;
class hkbAnimationBindingWithTriggers:public hkReferencedObject {public:hkRefPtr<hkaAnimationBinding> m_binding;};
class hkbAssetBundle;
class hkbAnimationBindingSet:public hkReferencedObject {public:
 hkArray<hkbAnimationBindingWithTriggers*,hkContainerHeapAllocator> m_bindings;
 hkArray<hkRefPtr<hkbAssetBundle>,hkContainerHeapAllocator> m_assetBundles;
};
class hkbBehaviorQueryUtils {public:static int getLoadedAnimations(hkbAnimationBindingSet const*,hkArray<hkbAnimationBindingWithTriggers const*,hkContainerHeapAllocator>&);};
// src: PC_PDB_2019 0x141a7f5f0
int hkbBehaviorQueryUtils::getLoadedAnimations(hkbAnimationBindingSet const* abs,hkArray<hkbAnimationBindingWithTriggers const*,hkContainerHeapAllocator>& loadedAnimationsOut){
 int i=0;
 loadedAnimationsOut.clear();
 if(abs){
  loadedAnimationsOut.reserveExactly(abs->m_bindings.getSize());
  for(;i<abs->m_bindings.getSize();++i){
   hkbAnimationBindingWithTriggers const* const* bindings=abs->m_bindings.begin();
   if(bindings[i]->m_binding)loadedAnimationsOut.pushBack(bindings[i]);
  }
  
 }
 return loadedAnimationsOut.getSize();
}
}   // namespace f4m_141a7f5f0

// @f4 0x141a7f6d0
// hkbBehaviorQueryUtils::getLoadedBundles   hkbbehaviorqueryutils.cpp:77
namespace f4m_141a7f6e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, Object*, int, int);
void* hkArrayUtil_reserveMore(void*, void*, int);

int hkbBehaviorQueryUtils_getLoadedBundles(Object2* apArg1, Object* apArg2)
{
    __int64 tmp;
    int result = 0;
    apArg2->m8 = 0;
    if (apArg1 != 0)
    {
        if (((int)(apArg2->mc & 0x3fffffff)) < apArg1->m28)
        {
            hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg2, apArg1->m28, 8);
        }
        if (apArg1->m28 > 0)
        {
            int cur = 0;
            __int64 cur2 = 0;
            do
            {
                void* value = (*(void**)((uint8_t*)apArg1->m20 + cur2));
                if (value != 0)
                {
                    if (apArg2->m8 == (apArg2->mc & 0x3fffffff))
                    {
                        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg2, 8);
                    }
                    ((void**)apArg2->m0)[(__int64)apArg2->m8] = value;
                    ++apArg2->m8;
                }
                cur = cur + 1;
                cur2 = cur2 + 8;
            } while ((cur) < apArg1->m28);
            result = apArg2->m8;
        }
        else
        {
            result = apArg2->m8;
        }
    }
    else
    {
        result = 0;
    }
    return result;
}
}   // namespace f4m_141a7f6e0

// @f4 0x141a7f7b0
// hkbBehaviorQueryUtils::getReferencedAssetsToLoad   hkbbehaviorqueryutils.cpp:98
namespace f4m_141a7f7c0 {
struct NodeBehaviorPair {
    void* volatile m_node;
    void* m_behavior;
    NodeBehaviorPair(const NodeBehaviorPair& rhs_) : m_behavior(rhs_.m_behavior) {  }
    NodeBehaviorPair() {}
};

struct NodeInfoArray {
    NodeBehaviorPair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Node {
    uint8_t pad0[0x43];
    uint8_t m43;
    uint8_t pad44[0x43];
    uint64_t m88;
    uint64_t m90;
};

struct BehaviorGraph {
    uint8_t pad0[0xc0];
    void* m_c0;
};

struct OutArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct StringMapOperations {};

struct CachedHashMap {
    uint8_t m_data[0x20];
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern unsigned char hkContainerTempAllocator_s_alloc[];

void hkbUtils_collectNodesLeafFirst(void*, void*, int, void*);
void hkCachedHashMap_ctor(void*, StringMapOperations);
void* hkCachedHashMap_findKey(void*, void*);
__declspec(noalias) void hkCachedHashMap_isValid(void*, void*, void*);
__declspec(noalias) void hkArrayUtil_reserveMore(void*, OutArray*, int);
void hkCachedHashMap_insert(void*, void*, void*);
void hkCachedHashMap_dtor(void*);

int hkbBehaviorQueryUtils_getReferencedAssetsToLoad(BehaviorGraph* behavior, OutArray* out)
{
    int ret_p2;
    out->m_size = 0;
    if (behavior) {
      NodeInfoArray nodeInfos;
      nodeInfos.m_data = 0;
      nodeInfos.m_size = 0;
      (&nodeInfos.m_capacityAndFlags)[0] = 0x80000000;
      hkbUtils_collectNodesLeafFirst(behavior->m_c0, behavior, 0, &nodeInfos);
    
    CachedHashMap assetLoadedMap;
    
    
    
    hkCachedHashMap_ctor(&assetLoadedMap, StringMapOperations());
    
        int i = 0;
        if (i < nodeInfos.m_size)
        {
            do
            {
                Node* node = (Node*)nodeInfos.m_data[i].m_node;
                if ((*(decltype(node->m43)*)((char*)node + 0x43)) == 4) {
                    uint64_t name = node->m88 & 0xfffffffffffffffe;
                    if (name != 0) {
                          unsigned char valid;
                          void* d = hkCachedHashMap_findKey(&assetLoadedMap, (void *)(name));
                
                          hkCachedHashMap_isValid(&assetLoadedMap, &valid, d);
                          if (valid == 0) {
                              int64_t name2 = (&node->m88)[0] & 0xfffffffffffffffe;
                              if ((&out->m_size)[0] == (out->m_capacityAndFlags & 0x3fffffff)) {
                                  hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, out, 8);
                              }
                              ((uint64_t*)out->m_data)[(&out->m_size)[0]] = name2;
                              out->m_size++;
                              hkCachedHashMap_insert(&assetLoadedMap, (void *)((&node->m88)[0] & 0xfffffffffffffffe), (void*)1);
                          }
                      } else {
                          uint64_t name = node->m90 & 0xfffffffffffffffe;
                        void* d = hkCachedHashMap_findKey(&assetLoadedMap, (void *)(name));
                        unsigned char valid;
                        hkCachedHashMap_isValid(&assetLoadedMap, &valid, d);
                        if (valid == 0) {
                            {
                                uint64_t name2 = node->m90 & 0xfffffffffffffffe;
                            if (out->m_size == (out->m_capacityAndFlags & 0x3fffffff)) {
                                hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, out, 8);
                            }
                            ((uint64_t*)out->m_data)[(&out->m_size)[0]] = name2;
                        }
                    (&out->m_size)[0]++;
                            hkCachedHashMap_insert(&assetLoadedMap, (void *)(node->m90 & 0xfffffffffffffffe), (void*)1);
                        }
                    }
                }
                i++;
            } while (i < (&nodeInfos.m_size)[0]);
    }
    hkCachedHashMap_dtor(&assetLoadedMap);
    nodeInfos.m_size = 0;
    if (nodeInfos.m_capacityAndFlags >= 0) {
        void** vtable = *(void***)hkContainerTempAllocator_s_alloc;
        auto t4 = nodeInfos.m_capacityAndFlags;
        ((void (*)(void*, void*, int))vtable[4])(hkContainerTempAllocator_s_alloc, nodeInfos.m_data, (t4 & 0x3fffffff) * 16);
    }
    auto t1 = out->m_size;
      { ret_p2 = (uint32_t)(t1); goto exit_p2;
}
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_141a7f7c0

// @f4 0x141a7f9d0
// hkbBehaviorQueryUtils::getReferencedAnimations   hkbbehaviorqueryutils.cpp:140
namespace f4m_141a7f9e0 {
struct Object;
struct Object2;
struct Object3;
struct NodeBehaviorPair;
struct Object4;
struct StackObj20;
struct hkStringMapOperations {};

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    uint8_t pad0[0xc0];
    void* mc0;
};

struct Object3
{
    uint8_t pad0[0x43];
    unsigned char m43;
    uint8_t pad44[0x4c];
    void* m90;
};

struct NodeBehaviorPair
{
    void* node;
    void* behavior;
};

struct StackObj20
{
    NodeBehaviorPair* m0;
    int m8;
    int mc;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);
void hkCachedHashMap_ctor(void*, hkStringMapOperations);
void hkCachedHashMap_dtor(void*);
void* hkCachedHashMap_findKey(void*, unsigned __int64);
void hkCachedHashMap_insert(void*, unsigned __int64, unsigned __int64);
void hkCachedHashMap_isValid(void*, unsigned char*, void*);
void hkbUtils_collectNodesLeafFirst(void*, void*, int, void*);

int hkbBehaviorQueryUtils_getReferencedAnimations(Object2* behavior, Object* referencedAnimationsOut)
{
    StackObj20 nodeInfos;
    unsigned char animationNameMap[32];
    unsigned char isValidResult;
    Object3* node;
    unsigned __int64 animationName;
    int i;
    int cap;

    referencedAnimationsOut->m8 = 0;
    if (behavior != 0)
    {
        nodeInfos.m0 = 0;
        nodeInfos.m8 = 0;
        nodeInfos.mc = (int)0x80000000;
        hkbUtils_collectNodesLeafFirst(behavior->mc0, behavior, 0, &nodeInfos);

        hkCachedHashMap_ctor(animationNameMap, hkStringMapOperations());

        for (i = 0; i < nodeInfos.m8; i++)
        {
            node = (Object3*)nodeInfos.m0[i].node;
            if (node->m43 == 4)
            {
                void* found = hkCachedHashMap_findKey(animationNameMap, ((unsigned __int64)node->m90) & 0xfffffffffffffffe);
                hkCachedHashMap_isValid(animationNameMap, &isValidResult, found);
                if (isValidResult == 0)
                {
                    cap = referencedAnimationsOut->mc & 0x3fffffff;
                    animationName = ((unsigned __int64)node->m90) & 0xfffffffffffffffe;
                    if (referencedAnimationsOut->m8 == cap)
                    {
                        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, referencedAnimationsOut, 8);
                    }
                    ((void**)referencedAnimationsOut->m0)[referencedAnimationsOut->m8] = (void*)animationName;
                    referencedAnimationsOut->m8 = referencedAnimationsOut->m8 + 1;
                    hkCachedHashMap_insert(animationNameMap, ((unsigned __int64)node->m90) & 0xfffffffffffffffe, (unsigned __int64)1);
                }
            }
        }

        hkCachedHashMap_dtor(animationNameMap);
        cap = nodeInfos.mc;
        nodeInfos.m8 = 0;
        if (cap >= 0)
        {
            ((Object4*)hkContainerTempAllocator_s_alloc)->vf4(nodeInfos.m0, (cap & 0x3fffffff) * 0x10);
        }
    }
    return referencedAnimationsOut->m8;
}
}   // namespace f4m_141a7f9e0

// @f4 0x141a7ffa0
// hkbBehaviorQueryUtils::isNodeActive   hkbbehaviorqueryutils.cpp:224
namespace f4m_141a7ffb0 {
// hkbBehaviorQueryUtils::isNodeActive
// src: PC_PDB_2019 0x141a7ffb0

class hkbNode {
public:
    char pad00[0x38];    // 00
    hkStringPtr m_name;  // 38
};

struct hkbNodeInfo {
    void* m_unk00;    // 00
    hkbNode* m_node;  // 08
};

class hkbBehaviorGraph {
public:
    char pad000[0xE0];                    // 000
    hkArray<hkbNodeInfo*>* m_activeNodes; // 0E0
    char pad0E8[0xC2];                    // 0E8
    hkBool m_isActive;                    // 1AA
};

class hkbBehaviorQueryUtils {
public:
    static bool isNodeActive(const hkbBehaviorGraph* behavior, const char* nodeName);
};

bool hkbBehaviorQueryUtils::isNodeActive(const hkbBehaviorGraph* behavior, const char* nodeName)
{
    if (behavior != 0 && behavior->m_isActive) {
        const hkArray<hkbNodeInfo*>& activeNodes = *behavior->m_activeNodes;
        for (int i = 0; i < activeNodes.getSize(); ++i) {
            hkbNode* node = activeNodes[i]->m_node;
            if (node->m_name == nodeName) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141a7ffb0

// @f4 0x141a80040
// hkbBehaviorQueryUtils::isStateActive   hkbbehaviorqueryutils.cpp:343
namespace f4m_141a80050 {
// hkbBehaviorQueryUtils::isStateActive
// src: PC_PDB_2019 0x141a80050

class hkbNode {
public:
    char pad00[0x38];    // 00
    hkStringPtr m_name;  // 38
    hkUint16 m_id;       // 40
    hkInt8 m_cloneState; // 42
    hkUint8 m_type;      // 43
};

struct hkbNodeInfo {
    void* m_unk00;    // 00
    hkbNode* m_node;  // 08
};

class hkbStateInfo {
public:
    char pad00[0x60];    // 00
    hkStringPtr m_name;  // 60
};

class hkbStateMachine : public hkbNode {
public:
    struct ActiveTransitionInfo {
        char pad00[0x1C];   // 00
        int m_fromStateId;  // 1C
        int m_toStateId;    // 20
        int m_pad24;        // 24
    };

    int getStateIndex(int stateId) const;

    char pad48[0x78];                                  // 48
    int m_currentStateId;                              // C0
    char padC4[0x0C];                                  // C4
    hkArray<hkbStateInfo*> m_states;                   // D0
    char padE0[0x10];                                  // E0
    hkArray<ActiveTransitionInfo> m_activeTransitions; // F0
};

class hkbBehaviorGraph {
public:
    char pad000[0xE0];                    // 000
    hkArray<hkbNodeInfo*>* m_activeNodes; // 0E0
    char pad0E8[0xC2];                    // 0E8
    hkBool m_isActive;                    // 1AA
};

class hkbBehaviorQueryUtils {
public:
    static bool isStateActive(const hkbBehaviorGraph* behavior, const char* stateName, bool checkTransitions);
};

bool hkbBehaviorQueryUtils::isStateActive(const hkbBehaviorGraph* behavior, const char* stateName, bool checkTransitions)
{
    if (behavior != 0 && behavior->m_isActive) {
        const hkArray<hkbNodeInfo*>& activeNodes = *behavior->m_activeNodes;
        for (int i = 0; i < activeNodes.getSize(); ++i) {
            hkbNodeInfo* info = activeNodes[i];
            if (info->m_node->m_type == 8) {
                hkbStateMachine* sm = static_cast<hkbStateMachine*>(info->m_node);
                int currentStateId = sm->m_currentStateId;
                int index = sm->getStateIndex(currentStateId);
                if (index >= 0 && sm->m_states[index]->m_name == stateName) {
                    return true;
                }
                if (checkTransitions) {
                    int numTransitions = sm->m_activeTransitions.getSize();
                    hkbStateMachine::ActiveTransitionInfo* t = 0;
                    if (numTransitions > 0) {
                        t = &sm->m_activeTransitions[numTransitions - 1];
                    }
                    if (t != 0) {
                        if (t->m_fromStateId != currentStateId) {
                            index = sm->getStateIndex(t->m_fromStateId);
                            if (index >= 0 && sm->m_states[index]->m_name == stateName) {
                                return true;
                            }
                        }
                        if (t->m_toStateId != currentStateId) {
                            index = sm->getStateIndex(t->m_toStateId);
                            if (index >= 0 && sm->m_states[index]->m_name == stateName) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_141a80050

// @f4 0x141a80c70
// hkbBehaviorQueryUtils::getActiveEventsAndVariables   hkbbehaviorqueryutils.cpp:532
namespace f4m_141a80c80 {
class hkbSymbolIdMap;
class hkbBehaviorGraph;

class hkbNode {
public:
    virtual ~hkbNode();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool isValid(const void* character, hkStringPtr& errorString) const;
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void getActiveEvents(hkPointerMap<int, bool>& activeEvents) const;

    void getActiveVariables(hkPointerMap<int, bool>& activeVariables) const;
};

struct ActiveNodeInfo {
    hkbNode* m_nodeTemplate;
    void* m_pad8;
    const hkbBehaviorGraph* m_behavior;
};

struct VariableValueSet {
    hkUint8 m_pad0[0x28];
    int m_numVars;
};

struct EventIdMapData {
    hkUint8 m_pad0[0x18];
    int m_numEvents;
};

class hkbBehaviorGraph {
public:
    hkUint8 m_pad0[0xc8];
    const VariableValueSet* m_variableValueSet;
    hkUint8 m_padD0[0x10];
    const hkArray<ActiveNodeInfo*>* m_activeNodes;
    hkUint8 m_padE8[8];
    const EventIdMapData* m_eventIdMap;
    hkUint8 m_padF8[8];
    const hkbSymbolIdMap* m_variableIdMap;
    hkUint8 m_pad108[0xa2];
    hkUint8 m_isActive;
    hkUint8 m_pad1AB[3];
    hkUint8 m_isLinked;

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

class hkbUtils {
public:
    static void applyIdMap(const hkbSymbolIdMap* idMap, const hkPointerMap<int, bool>& inMap, hkPointerMap<int, bool>& outMap, bool invert);
    static void copyMapToArray(const hkPointerMap<int, bool>& inMap, hkArray<hkInt16>& outArr);
};

struct LocalPointerMap : public hkPointerMap<int, bool> {
    void* m_buf;
    int m_bufSize;

    __forceinline LocalPointerMap(int numElems) : hkPointerMap<int, bool>(UNINITIALIZED) {
        int sz = hkMapBase<hkUlong, hkUlong>::getSizeInBytesFor(numElems);
        m_bufSize = sz;
        m_buf = hkMemoryRouter::getInstance().stack().fastBlockAlloc((sz + 0x7f) & ~0x7f);
        init(m_buf, m_bufSize);
    }
    __forceinline ~LocalPointerMap() {
        m_map.clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
        void* p = m_buf;
        int sz = (m_bufSize + 0x7f) & ~0x7f;
        hkMemoryRouter::getInstance().stack().fastBlockFree(p, sz);
    }
};

extern "C" void hkbBehaviorQueryUtils_getActiveEventsAndVariables(const hkbBehaviorGraph* behavior, hkArray<hkInt16>* outEvents, hkArray<hkInt16>* outVars, bool useInternalIds) {
    outEvents->clear();
    outVars->clear();
    if (!behavior || !behavior->m_isActive) {
        return;
    }
    const hkArray<ActiveNodeInfo*>* activeNodes = behavior->m_activeNodes;
    if (activeNodes->getSize() == 0) {
        return;
    }

    int numEvents = behavior->m_eventIdMap->m_numEvents;
    int numVars = 0;
    if (behavior->m_variableValueSet) {
        numVars = behavior->m_variableValueSet->m_numVars;
    }

    hkPointerMap<int, bool> eventMap;
    eventMap.reserve(numEvents);
    outEvents->reserve(numEvents);

    LocalPointerMap varMap(numVars);
    outVars->reserveExactly(numVars);

    hkPointerMap<int, bool> tempMap;
    tempMap.reserve(numEvents > numVars ? numEvents : numVars);

    int numActiveNodes = activeNodes->getSize();
    for (int i = 0; i < numActiveNodes; ++i) {
        ActiveNodeInfo* info = (*activeNodes)[i];
        const hkbBehaviorGraph* subBehavior = info->m_behavior;
        hkbNode* clone = behavior->getNodeClone(info->m_nodeTemplate);
        hkStringPtr err;
        if (!behavior->m_isLinked || clone->isValid(0, err)) {
            tempMap.clear();
            clone->getActiveEvents(tempMap);
            hkbUtils::applyIdMap((const hkbSymbolIdMap*)subBehavior->m_eventIdMap, tempMap, eventMap, false);
            tempMap.clear();
            clone->getActiveVariables(tempMap);
            hkbUtils::applyIdMap(subBehavior->m_variableIdMap, tempMap, varMap, false);
        }
    }

    hkbUtils::copyMapToArray(eventMap, *outEvents);
    if (!useInternalIds) {
        tempMap.clear();
        hkbUtils::applyIdMap(behavior->m_variableIdMap, varMap, tempMap, true);
        hkbUtils::copyMapToArray(tempMap, *outVars);
    } else {
        hkbUtils::copyMapToArray(varMap, *outVars);
    }
}
}   // namespace f4m_141a80c80

// @f4 0x141a81480
// hkbAssetBundleStringData::hkbAssetBundleStringData   hkbassetloader.h:27
namespace f4m_141a81490 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

void hkStringPtr_ctor(void*);

void* hkbAssetBundleStringData_ctor(Object* apArg1)
{
    hkStringPtr_ctor(apArg1);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m14 = 0x80000000;
    return apArg1;
}
}   // namespace f4m_141a81490

// @f4 0x141a81760
// hkArrayBase<hkbAnimationBindingWithTriggers const *>::_pushBack   hkarray.inl:274
namespace f4m_141a81770 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbAnimationBindingWithTriggers;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a81770
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkbAnimationBindingWithTriggers*>::_pushBack(hkMemoryAllocator& alloc, const hkbAnimationBindingWithTriggers* const& t);
}   // namespace f4m_141a81770

// @f4 0x141a818f0
// hkArrayBase<hkbAnimationBindingWithTriggers const *>::_reserveExactly   hkarray.inl:65
namespace f4m_141a81900 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
class hkbAnimationBindingWithTriggers;

struct hkResult
{
    hkResult() throw() {}
    hkResult(int e) throw() : m_enum(e) {}
    int m_enum;
};

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize);
};

template <typename T>
class hkArrayBase {
public:
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a81900
template <>
hkResult hkArrayBase<const hkbAnimationBindingWithTriggers*>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if ((m_capacityAndFlags & 0x3fffffff) < n)
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(m_data[0]));
    return hkResult(0);
}
}   // namespace f4m_141a81900

// @f4 0x141a81d70
// hkArray<hkbAnimationBindingWithTriggers const *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a81d80 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141a81d80

// @f4 0x141a82060
// hkArray<hkbAnimationBindingWithTriggers const *,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141a82070 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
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
    hkResult reserveExactly(int size);
};

class hkbAnimationBindingWithTriggers;

// src: PC_PDB_2019 0x141a82070
template <>
hkResult hkArray<const hkbAnimationBindingWithTriggers*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(const hkbAnimationBindingWithTriggers*));
    return HK_SUCCESS;
}
}   // namespace f4m_141a82070
