#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ed55e0
// hkbExtrapolatingTransitionEffect::activate   hkbextrapolatingtransitioneffect.cpp:48
namespace f4m_141ed55f0 {
class hkbContext;

class hkbBlendingTransitionEffect
{
public:
    virtual void activate(hkbContext const& context);
    unsigned char m_pad[0x2a0 - 8];
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect
{
public:
    virtual void activate(hkbContext const& context);

    float m_toGeneratorDuration;
    bool m_isFromGeneratorActive;
    bool m_gotPose;
    bool m_gotAdditivePose;
};

// src: PC_PDB_2019 0x141ed55f0
void hkbExtrapolatingTransitionEffect::activate(hkbContext const& context)
{
    hkbBlendingTransitionEffect::activate(context);
    m_toGeneratorDuration = 0.0f;
    m_isFromGeneratorActive = true;
    m_gotPose = false;
    m_gotAdditivePose = false;
}
}   // namespace f4m_141ed55f0

// @f4 0x141ed5690
// hkbExtrapolatingTransitionEffect::deactivate   hkbextrapolatingtransitioneffect.cpp:330
namespace f4m_141ed56a0 {
struct Elem {
    uint8_t data[0x30];
};

struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkbBlendingTransitionEffect_deactivate(void*, void*);

struct hkArray {
    Elem* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clear()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Elem));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object {
    uint8_t pad0[0x270];
    hkArray arr1;
    hkArray arr2;

    void hkbExtrapolatingTransitionEffect_deactivate(void* ctx);
};

void Object::hkbExtrapolatingTransitionEffect_deactivate(void* ctx)
{
    arr1.clear();
    arr2.clear();
    hkbBlendingTransitionEffect_deactivate(this, ctx);
}
}   // namespace f4m_141ed56a0

// @f4 0x141ed5940
// hkbExtrapolatingTransitionEffect::cloneNode   hkbextrapolatingtransitioneffect.cpp:415
namespace f4m_141ed5950 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbExtrapolatingTransitionEffect_ctor(uint64_t, uint64_t);

void hkbExtrapolatingTransitionEffect_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x2b0));
  if (value1 == 0) {
    return;
  }
  hkbExtrapolatingTransitionEffect_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed5950

// @f4 0x141ed6ae0
// hkbExtrapolatingTransitionEffect::computePartitionInfo   hkbextrapolatingtransitioneffect.cpp:278
namespace f4m_141ed6af0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x47];
    void* m98; // +0x98
    void* ma0; // +0xa0
    uint8_t pada8[0x140];
    unsigned char m1e8; // +0x1e8
    uint8_t pad1e9[0x9f];
    int m288; // +0x288
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x78];
    Object4* m78; // +0x78
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkbGeneratorPartitionInfo_mergePartitionInfos(void*, void*, void*);
void hkbGenerator_computePartitionInfo(void*, void*, void*);

void hkbExtrapolatingTransitionEffect_computePartitionInfo(Object* apArg1, void* apArg2, Object2* apArg3)
{
    hkbGenerator_computePartitionInfo(apArg1, apArg2, apArg3);
    if (apArg1->m98 != apArg1->ma0)
    {
        if (apArg1->m288 > 0)
        {
            hkbGeneratorPartitionInfo_mergePartitionInfos(&apArg1->m50, apArg3->m0->m78->m20, &apArg1->m1e8);
        }
    }
}
}   // namespace f4m_141ed6af0

// @f4 0x141ed6cb0
// hkbExtrapolatingTransitionEffect::getFromGeneratorSyncInfo   hkbextrapolatingtransitioneffect.cpp:314
namespace f4m_141ed6cc0 {
// src: PC_PDB_2019 0x141ed6cc0

namespace hkString {
void memCpy(void* dst, const void* value, int count);
}

struct hkbGeneratorSyncInfo {
    char m_storage[168];
};

class hkbNode;

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbNode {
    char m_pad[0x43];
public:
    char m_tag;
    char m_pad2[0x34];
    hkbGeneratorSyncInfo* m_syncInfo;
};

class hkbExtrapolatingTransitionEffect {
    char m_padBeforeFromGenerator[0x98 - 8];
    hkbNode* m_fromGenerator;
    char m_padBeforeSyncInfo[0x140 - 0xa0];
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    char m_padBeforeActive[0x2a4 - 0x1e8];
    char m_isFromGeneratorActive;
    char m_padAfterActive[688 - 0x2a5];
protected:
    virtual hkbGeneratorSyncInfo const& getFromGeneratorSyncInfo(hkbBehaviorGraph& behaviorGraph);
};

// src: PC_PDB_2019 0x141ed6cc0
hkbGeneratorSyncInfo const& hkbExtrapolatingTransitionEffect::getFromGeneratorSyncInfo(hkbBehaviorGraph& behaviorGraph)
{
    if (m_isFromGeneratorActive != 0) {
        hkbNode* node = m_fromGenerator;
        unsigned char tag = static_cast<unsigned char>(node->m_tag - '0');
        hkbGeneratorSyncInfo* syncInfo;
        if (tag <= 15)
            syncInfo = node->m_syncInfo;
        else
            syncInfo = behaviorGraph.getNodeClone(node)->m_syncInfo;

        typedef void (*MemSetFn)(void*, const void*, int);
        ((MemSetFn)&hkString::memCpy)(&m_fromGeneratorSyncInfo, syncInfo, sizeof(m_fromGeneratorSyncInfo));
    }
    return m_fromGeneratorSyncInfo;
}
}   // namespace f4m_141ed6cc0
