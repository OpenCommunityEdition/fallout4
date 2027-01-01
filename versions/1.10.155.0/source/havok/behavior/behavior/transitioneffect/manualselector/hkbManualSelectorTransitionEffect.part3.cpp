#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "hkbContext.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141eee890
// hkbManualSelectorTransitionEffect::getMaxNumChildren   hkbmanualselectortransitioneffect.cpp:103
namespace f4m_141eee8a0 {
// src: PC_PDB_2019 0x141eee8a0

// The selector transition effect is not part of the shared headers, so only what this accessor
// touches is declared here.

template <typename T>
class hkArray
{
public:
    T* m_data;               // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

class hkbManualSelectorTransitionEffect
{
public:
    virtual int getMaxNumChildren(int flags);

    unsigned char m_unk000[0xa0];        // 0x08
    hkArray<void*> m_transitionEffects;  // 0xa8
};

int hkbManualSelectorTransitionEffect::getMaxNumChildren(int flags)
{
    if (flags & 1)
        return 1;
    return m_transitionEffects.m_size;
}
}   // namespace f4m_141eee8a0

// @f4 0x141eee8b0
// hkbManualSelectorTransitionEffect::getChildren   hkbmanualselectortransitioneffect.cpp:115
namespace f4m_141eee8c0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getChildren@hkbManualSelectorTransitionEffect@@UEAAXHAEAUChildrenInfo@hkbNode@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/TransitionEffect/ManualSelector/hkbManualSelectorTransitionEffect.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkClass;
struct hkJob;
class hkPseudoRandomGenerator;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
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
class hkbManualSelectorTransitionEffect;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbTransitionEffect;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
enum hkJobSpuType {};
enum hkJobType {};
enum hkbNodeType {};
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
class hkbGeneratorPartitionInfo
{
public:
	unsigned int m_boneMask[8];
	unsigned int m_partitionMask[1];
	short m_numBones;
	short m_numMaxPartitions;
};
class hkbGenerator : public hkbNode
{
public:
	hkbGeneratorPartitionInfo m_partitionInfo;
	hkbGeneratorSyncInfo* m_syncInfo;
	char m_pad[4];
};
class hkbTransitionEffect : public hkbGenerator
{
public:
	enum EventMode {};
	enum SelfTransitionMode {};
	hkEnum<hkbTransitionEffect::SelfTransitionMode,signed char> m_selfTransitionMode;
	hkEnum<hkbTransitionEffect::EventMode,signed char> m_eventMode;
	hkEnum<hkbTransitionEffect::EventMode,signed char> m_defaultEventMode;
	hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
	hkbGenerator* m_fromGenerator;
	hkbGenerator* m_toGenerator;
};
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect
{
public:
	virtual void getChildren(int flags, hkbNode::ChildrenInfo & childrenInfo);
	hkArray<hkbTransitionEffect *,hkContainerHeapAllocator> m_transitionEffects;
	unsigned char m_selectedIndex;
	hkRefPtr<hkbCustomIdSelector> m_indexSelector;
	unsigned char m_currentTransitionEffectIndex;
	hkbTransitionEffect* m_currentTransitionEffect;
	const hkbStateMachine* m_parentStateMachine;
	const hkbBehaviorGraph* m_referenceBehavior;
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
void hkbManualSelectorTransitionEffect::getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo)
{
    if (flags & 1)
    {
        if (m_currentTransitionEffect)
        {
            childrenInfo.m_childInfos.setSize(1);
            childrenInfo.m_childInfos[0].m_node = m_currentTransitionEffect;
        }
    }
    else
    {
        childrenInfo.m_childInfos.setSize(m_transitionEffects.getSize());
        for (int i = 0; i < m_transitionEffects.getSize(); i++)
        {
            childrenInfo.m_childInfos[i].m_node = m_transitionEffects[i];
        }
    }
}
}   // namespace f4m_141eee8c0

// @f4 0x141eeea60
// hkbManualSelectorTransitionEffect::isValid   hkbmanualselectortransitioneffect.cpp:140
namespace f4m_141eeea70 {
// src: PC_PDB_2019 0x141eeea70

extern "C" void hkStringPtr_op_assign(void* self, const char* str);
extern "C" const char DAT_142e9fdf0[];
extern "C" const char DAT_142e9fdc0[];
extern "C" const char DAT_142e9fd90[];

// src: modding community
struct Validator {
    uint8_t pad[0xa8];
    void** effects;
    int count;
    uint8_t pad2[4];
    uint8_t max;
};

bool Validate(Validator* self, void* dummy, void* out) {
    int n = self->count;
    int64_t i = 0;
    if (n > 0) {
        void** p = self->effects;
        while (i < n) {
            if (!*p) { hkStringPtr_op_assign(out, DAT_142e9fd90); return false; }
            ++p; ++i;
        }
    }
    if (n == 0) { hkStringPtr_op_assign(out, DAT_142e9fdc0); return false; }
    if ((int)self->max >= n) { hkStringPtr_op_assign(out, DAT_142e9fdf0); return false; }
    return true;
}
}   // namespace f4m_141eeea70

// @f4 0x141eeeb00
// hkbManualSelectorTransitionEffect::cloneNode   hkbmanualselectortransitioneffect.cpp:166
namespace f4m_141eeeb10 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbManualSelectorTransitionEffect_ctor(uint64_t, uint64_t);

void hkbManualSelectorTransitionEffect_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe8));
  if (value1 == 0) {
    return;
  }
  hkbManualSelectorTransitionEffect_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141eeeb10

// @f4 0x141eeeb70
// hkbManualSelectorTransitionEffect::updateSync   hkbmanualselectortransitioneffect.cpp:183
namespace f4m_141eeeb80 {
extern DWORD hkMemoryRouter_s_memoryRouter;
void* hkbGeneratorSyncInfo_ctor(void* mem);
void hkString_memCpy(void* dest, void* src, uint32_t size);

struct Allocator_141eeeb80 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsBlock_141eeeb80 {
    char unk00[0x58];
    Allocator_141eeeb80* allocator;
};

struct Owner_141eeeb80 {
    char unk00[0x78];
    void* cached;
    char unk80[0x50];
    void* source;
};

struct Cached_141eeeb80 {
    char unk00[0x8e];
    uint8_t flag;
};

void hkbManualSelectorTransitionEffect_updateSync(Owner_141eeeb80* owner)
{
    void* source = *(void**)((char*)owner->source + 0x78);

    if (owner->cached == 0) {
        TlsBlock_141eeeb80* tls = (TlsBlock_141eeeb80*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* mem = tls->allocator->unk08(0xa8);
        if (mem)
            mem = hkbGeneratorSyncInfo_ctor(mem);
        owner->cached = mem;
    }

    Cached_141eeeb80* cached = (Cached_141eeeb80*)owner->cached;
    hkString_memCpy(cached, source, 0xa8);
    cached->flag = 0;
}
}   // namespace f4m_141eeeb80

// @f4 0x141eeee70
// hkbCustomIdSelector::computeId<unsigned char>   hkbcustomidselector.inl:17
namespace f4m_141eeee80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;
class hkbNode;

struct hkbCustomIdSelector
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(const hkbContext& context, const hkbNode& node, int value);
};

uint8_t hkbCustomIdSelector_computeId(hkbCustomIdSelector* object, const hkbContext& context, const hkbNode& node, int index, uint8_t defaultId, int flags)
{
    uint8_t result = defaultId;
    if (object != NULL)
    {
        int selected = object->unknown028(context, node, -1);
        if (selected >= 0)
            result = (uint8_t)selected;
    }
    uint8_t limit = (uint8_t)flags;
    if (result > limit)
        result = limit;
    return result;
}
}   // namespace f4m_141eeee80
