#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x1416fcb60
// BSBehaviorGraphSwapUtils::InitSDM   bsbehaviorgraphswaputils.cpp:124
namespace f4m_1416fcb70 {
extern unsigned char DAT_145b04550[];
extern void* DAT_145b04548;
void* StateMachineDefaultConstruction_ctor(void*);

void BSBehaviorGraphSwapUtils_InitSDM()
{
    if (DAT_145b04548 == 0)
    {
        DAT_145b04548 = StateMachineDefaultConstruction_ctor(DAT_145b04550);
    }
}
}   // namespace f4m_1416fcb70

// @f4 0x1416fcb90
// BSBehaviorGraphSwapUtils::KillSDM   bsbehaviorgraphswaputils.cpp:129
namespace f4m_1416fcba0 {
uint64_t hkbGenerator_dtor(uint64_t);
uint64_t hkbStateMachine_dtor(uint64_t);

extern uint64_t DAT_145b04548;

void BSBehaviorGraphSwapUtils_KillSDM()
{
    const uint64_t value1 = DAT_145b04548;
    if (value1 == 0) {
        return;
    }
    hkbGenerator_dtor(value1 + 0x150);
    hkbStateMachine_dtor(value1 + 0x8);
    DAT_145b04548 = 0;
    return;
}
}   // namespace f4m_1416fcba0

// @f4 0x1416fcbd0
// BSBehaviorGraphSwapUtils::GetTemplateStateMachine   bsbehaviorgraphswaputils.cpp:135
namespace f4m_1416fcbe0 {
extern unsigned __int64 DAT_145b04548;

unsigned __int64 BSBehaviorGraphSwapUtils_GetTemplateStateMachine()
{

	return DAT_145b04548 + 8;
}
}   // namespace f4m_1416fcbe0

// @f4 0x1416fcbf0
// BSBehaviorGraphSwapUtils::OncePerLoadSetUpBehaviorGraphSwap   bsbehaviorgraphswaputils.cpp:142
namespace f4m_1416fcc00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct StackObj20
{
    float m0; // +0x0
    int m4; // +0x4
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    unsigned char ma; // +0xa
    uint8_t mb;
    uint8_t mb_hi; // +0xb
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern Object* DAT_145b04548;
extern unsigned char DAT_142dc19a8[];
void BShkbUtils_GraphInspection(void*, void*, void*);

void BSBehaviorGraphSwapUtils_OncePerLoadSetUpBehaviorGraphSwap(void* apArg1)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    tmp.m0 = DAT_142dc19a8;
    tmp2.m0 = 0.0f;
    tmp2.m4 = 0x1010100;
    tmp2.m8 = 0x0; tmp2.m8_hi = 0x1;
    tmp2.mb = 0x0; tmp2.mb_hi = 0x0;
    tmp2.ma = 1;
    tmp.m8 = &DAT_145b04548->m8;
    tmp.m10 = 0;
    BShkbUtils_GraphInspection(&tmp2, apArg1, &tmp);
}
}   // namespace f4m_1416fcc00

// @f4 0x1416fcc60
// BSBehaviorGraphSwapUtils::InitializeBehaviorSwapForInstance   bsbehaviorgraphswaputils.cpp:155
namespace f4m_1416fcc70 {
struct StackObj20
{
    float m0; // +0x0
    int m4; // +0x4
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    unsigned char ma; // +0xa
    uint8_t mb;
    uint8_t mb_hi; // +0xb
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142dc19e8[];
void BShkbUtils_GraphInspection(void*, void*, void*);

int BSBehaviorGraphSwapUtils_InitializeBehaviorSwapForInstance(void* apArg1, void* apArg2)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    tmp.m8 = apArg2;
    tmp2.m0 = 0.0f;
    tmp2.m4 = 0x1010100;
    tmp2.m8 = 0x0; tmp2.m8_hi = 0x1;
    tmp2.mb = 0x0; tmp2.mb_hi = 0x0;
    tmp2.ma = 1;
    tmp.m0 = DAT_142dc19e8;
    tmp.m10 = 0;
    BShkbUtils_GraphInspection(&tmp2, apArg1, &tmp);
    return tmp.m10;
}
}   // namespace f4m_1416fcc70

// @f4 0x1416fccc0
// BSBehaviorGraphSwapUtils::IsCharacterInReferencePoseState   bsbehaviorgraphswaputils.cpp:169
namespace f4m_1416fccd0 {
struct Target;
struct Registry;

// What the registry holds about a target.
struct Entry;

Entry* hkbBehaviorGraph_getNodeClone(Target* target, Registry* registry);

// The registry sits 0x150 bytes into the object the global points to.
struct RegistryOwner {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    Registry* GetRegistry() { return reinterpret_cast<Registry*>(&registry); }
    uint64_t registry;
};

extern RegistryOwner* DAT_145b04548;

// Something with a target that may be registered.
struct TargetHolder {
    bool BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState() const;

    Entry* FindEntry() const
    {
        if (target) {
            return hkbBehaviorGraph_getNodeClone(target, DAT_145b04548->GetRegistry());
        }
        return 0;
    }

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Target* target;
};

// Whether the holder has a target that the registry knows.
bool TargetHolder::BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState() const
{
    return FindEntry() != 0;
}
}   // namespace f4m_1416fccd0

// @f4 0x1416fcd10
// BSBehaviorGraphSwapUtils::GetIDForContext   bsbehaviorgraphswaputils.cpp:180
namespace f4m_1416fcd20 {
struct SubgraphIdentifier // src: PC_PDB_2019 0x1416fcd20
{
    unsigned __int64 ulIdentifier; // 0x0
};

struct BehaviorGraphProjectData // src: PDB 1.10.155
{
    char pad00[0x138];
    SubgraphIdentifier Identifier; // 0x138
};

struct hkbBehaviorGraphInfo
{
    char pad00[0x30];
    unsigned __int64 m_userData; // 0x30
};

struct AnimationGraph : hkbBehaviorGraphInfo
{
    char pad38[0x338];
    BehaviorGraphProjectData* pProjectDBData; // 0x370
};

struct hkbCharacterInfo
{
    char pad00[0x80];
    hkbBehaviorGraphInfo* rootBehavior; // 0x80
};

struct hkbContext
{
    hkbCharacterInfo* m_character;          // 0x0
    hkbBehaviorGraphInfo* m_rootBehavior;   // 0x8
    hkbBehaviorGraphInfo* m_behavior;       // 0x10
};

extern "C" void* DAT_145a58600;
extern "C" SubgraphIdentifier EmptyIdentifierSC_f;

hkbBehaviorGraphInfo* BShkbAnimationGraphHelpers_GetGraphFromContext(const hkbContext& arContext);
bool BSBehaviorGraphSwapSingleton_GetSubGraphID(void* instance, AnimationGraph* graph, void* userData, SubgraphIdentifier& out);

namespace BSBehaviorGraphSwapUtils
{
bool GetIDForContext(const hkbContext& arContext, SubgraphIdentifier& arIdentifier) // src: PC_PDB_2019 0x1416fcd20
{
    hkbBehaviorGraphInfo* graphFromContext = BShkbAnimationGraphHelpers_GetGraphFromContext(arContext);
    AnimationGraph* v5 = static_cast<AnimationGraph*>(graphFromContext);

    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (graphFromContext)
    {
        hkbBehaviorGraphInfo* m_behavior = arContext.m_behavior;
        hkbBehaviorGraphInfo* m_rootBehavior = arContext.m_rootBehavior;
        BehaviorGraphProjectData*& pProjectDBData = v5->pProjectDBData;

        if (!m_rootBehavior)
            m_rootBehavior = arContext.m_character->rootBehavior;

        if (m_behavior != m_rootBehavior && m_behavior)
        {
            if (m_behavior->m_userData)
            {
                std::atomic_signal_fence(std::memory_order_seq_cst);
                AnimationGraph*& t0 = v5;
                AnimationGraph*& t2 = t0;
                return BSBehaviorGraphSwapSingleton_GetSubGraphID(DAT_145a58600, t2, (void*)m_behavior->m_userData, arIdentifier);
            }
        }

        arIdentifier = pProjectDBData ? pProjectDBData->Identifier : EmptyIdentifierSC_f;
        return true;
    }
    return false;
}

}
}   // namespace f4m_1416fcd20

// @f4 0x1416fcdd0
// BSBehaviorGraphSwapUtils::ConvertFromSubGraphIDToHandle   bsbehaviorgraphswaputils.cpp:201
namespace f4m_1416fcde0 {
struct SubgraphIdentifier
{
    uint64_t ulIdentifier;
};

struct SubgraphHandle
{
    uint64_t ulHandle;
};

extern SubgraphHandle* SubgraphHandle_ctor(SubgraphHandle* result, uint64_t value);

class BSBehaviorGraphSwapUtils
{
public:
    static bool ConvertFromSubGraphIDToHandle(SubgraphIdentifier const& arulIdentifier, SubgraphHandle& arHandle);
};

// src: PC_PDB_2019 0x1416fcde0
bool BSBehaviorGraphSwapUtils::ConvertFromSubGraphIDToHandle(SubgraphIdentifier const& arulIdentifier, SubgraphHandle& arHandle)
{
    uint64_t value = arulIdentifier.ulIdentifier;
    bool valid = value != 0;
    uint64_t converted = valid ? ~value : 0;
    SubgraphHandle handle;
    SubgraphHandle* result = SubgraphHandle_ctor(&handle, converted);
    uint64_t resultValue = result->ulHandle;
    arHandle.ulHandle = resultValue;
    return resultValue != 0;
}
}   // namespace f4m_1416fcde0

// @f4 0x1416fce20
// BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID   bsbehaviorgraphswaputils.cpp:210
namespace f4m_1416fce30 {
struct Handle_1416fce30 {
    uint64_t value;
};

Handle_1416fce30* SubgraphIdentifier_ctor(Handle_1416fce30* result, uint64_t key);

bool BSBehaviorGraphSwapUtils_ConvertFromSubGraphHandleToID(const uint64_t* self, uint64_t* out)
{
    uint64_t key = *self;
    Handle_1416fce30 handle;
    uint64_t arg = key ? ~key : 0;
    uint64_t value = SubgraphIdentifier_ctor(&handle, arg)->value;
    *out = value;
    return value != 0;
}
}   // namespace f4m_1416fce30

// @f4 0x1416fce80
// <lambda_037d895b252bccf7232e2204a7e61bce>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1416fce90 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_037d895b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1416fce90

// @f4 0x1416fcf10
// <lambda_d3ba6af6c1b353422280cb32230abd38>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1416fcf20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d3ba6af6_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416fcf20

// @f4 0x1416fcf60
// <lambda_d3ba6af6c1b353422280cb32230abd38>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1416fcf70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d3ba6af6(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416fcf70

// @f4 0x1416fd040
// `anonymous namespace'::StateMachineDefaultConstruction::StateMachineDefaultConstruction   bsbehaviorgraphswaputils.cpp:106
namespace f4m_1416fd050 {
void hkbStateMachine_ctor(void* self) throw();
void hkbReferencePoseGenerator_ctor(void* self) throw();
void hkbStateMachine_addState(void* self, void* a, void* b, void* c) throw();
void hkStringPtr_set(void* self, const char* name, int value) throw();

struct Machine_1416fd050
{
    char pad00[8];
    char graph[0x38];       // 0x08
    char name[8];           // 0x40
    uint16_t id;            // 0x48
    char pad4a[0xcf - 0x4a];
    uint8_t flag;           // 0xcf
    char padd0[0x150 - 0xd0];
    char state[8];          // 0x150
};

extern Machine_1416fd050* DAT_145b04548;

Machine_1416fd050* StateMachineDefaultConstruction_ctor(Machine_1416fd050* self)
{
    DAT_145b04548 = self;
    hkbStateMachine_ctor(self->graph);
    hkbReferencePoseGenerator_ctor(self->state);
    self->flag = 0;
    hkbStateMachine_addState(self->graph, 0, self->state, 0);
    self->id = 0x7f;
    hkStringPtr_set(self->name, "SwapTemplateState", -1);
    return self;
}
}   // namespace f4m_1416fd050

// @f4 0x1416fd120
// `anonymous namespace'::StateMachineDefaultConstruction::~StateMachineDefaultConstruction
namespace f4m_1416fd130 {
struct Object;

struct Member8_Object
{
	char data[0x148];
};

struct Member150_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member150_Object k150;
};

extern unsigned __int64 DAT_145b04548;
unsigned __int64 hkbGenerator_dtor(void*);
unsigned __int64 hkbStateMachine_dtor(void*);

void StateMachineDefaultConstruction_dtor(Object* apThis)
{
	unsigned __int64 r0 = hkbGenerator_dtor(&apThis->k150);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = hkbStateMachine_dtor(&apThis->k8);
	unsigned __int64 v1 = r1;
	DAT_145b04548 = 0;
}
}   // namespace f4m_1416fd130

// @f4 0x1416fd180
// `anonymous namespace'::BehaviorGraphSwapInstanceInitializationFunctor::operator()   bsbehaviorgraphswaputils.cpp:82
namespace f4m_1416fd190 {
struct BehaviorGraph;
struct BehaviorGraphManager;
struct BehaviorGraphContext;
struct BehaviorGraphInstance;

struct BehaviorGraphSwapInstanceInitializationFunctor
{
    const void* dispatch;
    BehaviorGraphInstance* instance;
    bool initialized;
};

struct GraphNode
{
    uint8_t nodeState[0x43];
    uint8_t type;
};

extern BehaviorGraphManager* DAT_145a58600;
BehaviorGraph* BShkbAnimationGraphHelpers_GetGraphFromContext(BehaviorGraphContext* context);
void BSBehaviorGraphSwapSingleton_InitializeGraphSwapData(BehaviorGraphManager* manager, BehaviorGraph* graph,
                   BehaviorGraphInstance* instance, BehaviorGraphContext* context);

void BehaviorGraphSwapInstanceInitializationFunctor_op_call(BehaviorGraphSwapInstanceInitializationFunctor* functor,
                   BehaviorGraphContext* context, const GraphNode* node)
{
    if (!functor->initialized && node->type == 0x16) {
        functor->initialized = true;
        BehaviorGraph* graph = BShkbAnimationGraphHelpers_GetGraphFromContext(context);
        if (graph)
            BSBehaviorGraphSwapSingleton_InitializeGraphSwapData(DAT_145a58600, graph, functor->instance, context);
    }
}
}   // namespace f4m_1416fd190

// @f4 0x1416fd1d0
// `anonymous namespace'::BehaviorGraphSwapSetupFunctor::operator()   bsbehaviorgraphswaputils.cpp:36
namespace f4m_1416fd1e0 {
void BehaviorGraphSwapSetupFunctor_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg3 + 0x43);
    if (!(value1 != 0x16)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(arg3 + 0x90) = value2;
        *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
    }
}
}   // namespace f4m_1416fd1e0

// @f4 0x1416fd1f0
// `anonymous namespace'::BehaviorGraphSwapInstanceInitializationFunctor::`scalar deleting destructor'
namespace f4m_1416fd200 {
// Globals bound by address in the shared data map.
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* registry, void* state);
void MemoryManager_Deallocate(void* registry, void* instance, uint32_t flags);

namespace BShkbUtils {

// Graph inspection callback functor.  src: RTTI (class key and vtable)
struct GraphInspectionFunctor {
    virtual void Inspect() = 0;

    GraphInspectionFunctor(uint32_t flags);
};

GraphInspectionFunctor::GraphInspectionFunctor(uint32_t flags) {
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}

} // namespace BShkbUtils
}   // namespace f4m_1416fd200

// @f4 0x1416fd240
// `anonymous namespace'::BehaviorGraphSwapSetupFunctor::`scalar deleting destructor'
namespace f4m_1416fd250 {
// `anonymous namespace'::BehaviorGraphSwapSetupFunctor::`scalar deleting destructor'  // src: PDB 1.10.155

extern const unsigned char DAT_142d447b0[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* param1, void* param2);
extern "C" void MemoryManager_Deallocate(void* param1, void* param2, bool param3);

struct BehaviorGraphSwapSetupFunctor {
  const unsigned char* vftable;
};

BehaviorGraphSwapSetupFunctor* BehaviorGraphSwapSetupFunctor_scalar_deleting_destructor(BehaviorGraphSwapSetupFunctor* thisObj, char deleteFlag) {
  thisObj->vftable = DAT_142d447b0;
  if ((deleteFlag & 1) != 0) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, thisObj, false);
  }
  return thisObj;
}
}   // namespace f4m_1416fd250

// @f4 0x1416fd290
// BShkbUtils::SearchAllStateMachineChildrenFunctor::`scalar deleting destructor'
namespace f4m_1416fd2a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVSearchAllStateMachineChildrenFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class SearchAllStateMachineChildrenFunctor : public BShkbUtils::GraphInspectionFunctor {
    public:
        virtual ~SearchAllStateMachineChildrenFunctor() {}
    };
}

// src: RTTI (slot 0 of BShkbUtils::SearchAllStateMachineChildrenFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BShkbUtils::SearchAllStateMachineChildrenFunctor* object, unsigned int flags)
{
    object->BShkbUtils::SearchAllStateMachineChildrenFunctor::~SearchAllStateMachineChildrenFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1416fd2a0

// @f4 0x1416fd2e0
// `anonymous namespace'::StateMachineDefaultConstruction::`scalar deleting destructor'
namespace f4m_1416fd2f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x147];
    unsigned char m150; // +0x150
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b04548;
void* hkbStateMachine_dtor(void*);
void* hkbGenerator_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* StateMachineDefaultConstruction_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    hkbGenerator_dtor(&apArg1->m150, apArg2);
    hkbStateMachine_dtor(&apArg1->m8);
    DAT_145b04548 = 0;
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
}   // namespace f4m_1416fd2f0

// @f4 0x1416fd360
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::StateMachineDefaultConstruction>::Destroy   bstsingleton.h:225
namespace f4m_1416fd370 {
struct Object;

struct Member8_Object
{
	char data[0x148];
};

struct Member150_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member150_Object k150;
};

extern unsigned __int64 DAT_145b04548;
unsigned __int64 hkbGenerator_dtor(void*);
unsigned __int64 hkbStateMachine_dtor(void*);

void BSTSingletonSDMOpStaticBuffer_Destroy(Object* apThis)
{
	unsigned __int64 r0 = hkbGenerator_dtor(&apThis->k150);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = hkbStateMachine_dtor(&apThis->k8);
	unsigned __int64 v1 = r1;
	DAT_145b04548 = 0;
}
}   // namespace f4m_1416fd370

// @f4 0x1416fd390
// BSTSingletonSDM<`anonymous namespace'::StateMachineDefaultConstruction,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1416fd3a0 {
extern unsigned char DAT_145b04550[];
extern void* DAT_145b04548;
void* StateMachineDefaultConstruction_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145b04548 == 0)
    {
        DAT_145b04548 = StateMachineDefaultConstruction_ctor(DAT_145b04550);
    }
}
}   // namespace f4m_1416fd3a0

// @f4 0x1416fd3c0
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::StateMachineDefaultConstruction,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::StateMachineDefaultConstruction> > >::InitSDM   bstsingleton.h:101
namespace f4m_1416fd3d0 {
extern unsigned char DAT_145b04550[];
extern void* DAT_145b04548;
void* StateMachineDefaultConstruction_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145b04548 == 0)
    {
        DAT_145b04548 = StateMachineDefaultConstruction_ctor(DAT_145b04550);
    }
}
}   // namespace f4m_1416fd3d0

// @f4 0x1416fd3f0
// BSTSingletonSDM<`anonymous namespace'::StateMachineDefaultConstruction,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1416fd400 {
uint64_t hkbGenerator_dtor(uint64_t);
uint64_t hkbStateMachine_dtor(uint64_t);

extern uint64_t DAT_145b04548;

void BSTSingletonSDM_KillSDM()
{
    const uint64_t value1 = DAT_145b04548;
    if (value1 == 0) {
        return;
    }
    hkbGenerator_dtor(value1 + 0x150);
    hkbStateMachine_dtor(value1 + 0x8);
    DAT_145b04548 = 0;
    return;
}
}   // namespace f4m_1416fd400

// @f4 0x1416fd430
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::StateMachineDefaultConstruction,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::StateMachineDefaultConstruction> > >::KillSDM   bstsingleton.h:128
namespace f4m_1416fd440 {
uint64_t hkbGenerator_dtor(uint64_t);
uint64_t hkbStateMachine_dtor(uint64_t);

extern uint64_t DAT_145b04548;

void BSTSingletonSDMBase_KillSDM()
{
    const uint64_t value1 = DAT_145b04548;
    if (value1 == 0) {
        return;
    }
    hkbGenerator_dtor(value1 + 0x150);
    hkbStateMachine_dtor(value1 + 0x8);
    DAT_145b04548 = 0;
    return;
}
}   // namespace f4m_1416fd440

// @f4 0x142ae0fc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ae0fd0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ae0fd0

// @f4 0x142ae0fd0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae0fe0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae0fe0

// @f4 0x142bfc870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfc880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfc880
