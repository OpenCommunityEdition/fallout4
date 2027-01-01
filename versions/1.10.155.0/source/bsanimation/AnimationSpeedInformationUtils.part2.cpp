#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x141883f60
// AnimationSpeedInformationUtils::SetupGraphForSpeedInformation   animationspeedinformationutils.cpp:57
namespace f4m_141883f70 {
struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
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

extern unsigned char DAT_142dcc998[];
void hkbContext_ctor(void*, void*, int, int);
void hkbContext_dtor(void*);
void BShkbUtils_GraphInspectionFromNode(void*, void*, void*, void*);
void hkbCharacter_ctor(void*, void*);
void hkbCharacter_dtor(void*);
void hkbCharacter_setBehavior(void*, void*);

void AnimationSpeedInformationUtils_SetupGraphForSpeedInformation(void* apArg1, void* apArg2)
{
    unsigned char tmp[224];
    StackObj20 tmp2;
    StackObj30 tmp3;
    unsigned char tmp4[96];
    tmp2.m4 = 0x1010100;
    tmp2.m8 = 0x0; tmp2.m8_hi = 0x1;
    tmp2.m0 = 0.0f;
    tmp3.m0 = DAT_142dcc998;
    tmp2.mb = 0x0; tmp2.mb_hi = 0x0;
    tmp2.ma = 1;
    tmp3.m8 = apArg2;
    hkbCharacter_ctor(tmp, apArg2);
    hkbCharacter_setBehavior(tmp, apArg1);
    hkbContext_ctor(tmp4, tmp, 0, 0);
    BShkbUtils_GraphInspectionFromNode(&tmp2, &tmp3, tmp4, apArg1);
    hkbContext_dtor(tmp4);
    hkbCharacter_dtor(tmp);
}
}   // namespace f4m_141883f70

// @f4 0x141884020
// AnimationSpeedInformationUtils::CleanUpSubgraphFromSpeedInformation   animationspeedinformationutils.cpp:71
namespace f4m_141884030 {
class hkbNode
{
public:
    uint8_t pad00[0x30];
    uint64_t m_flags;
    uint8_t pad38[0xb];
    uint8_t m_type;
};

class hkbGenerator
{
public:
    uint8_t pad00[0x100];
};

class hkbBehaviorGraph : public hkbGenerator
{
};

struct BSTObjectArenaScrapAlloc;
template <class T> struct BSTScrapSet { struct Entry; };

template <class K, class V, class E, class A, int N, int M> class BSTBTreePolicy
{
public:
    uint64_t data[6];
};

template <class T, class A, int N> class BSTObjectArena
{
public:
    uint64_t data[8];
};

namespace BShkbUtils {
class GraphTraverser
{
public:
    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> arena;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> visited;
};
}

extern "C" void BShkbUtils_GraphTraverser_ctor(BShkbUtils::GraphTraverser* traverser, int flags, hkbNode* root);
extern "C" hkbNode* BShkbUtils_GraphTraverser_Next(BShkbUtils::GraphTraverser* traverser);
extern "C" void BSTBTreePolicy_dtor(BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>* policy);
extern "C" void BSTObjectArena_dtor(BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32>* arena);

namespace AnimationSpeedInformationUtils {
void CleanUpSubgraphFromSpeedInformation(hkbBehaviorGraph& arSubGraphRoot);

// src: PC_PDB_2019 0x141884030
void CleanUpSubgraphFromSpeedInformation(hkbBehaviorGraph& arSubGraphRoot)
{
    BShkbUtils::GraphTraverser traverser;
    BShkbUtils_GraphTraverser_ctor(&traverser, 4, (hkbNode*)&arSubGraphRoot);
    for (hkbNode* node = BShkbUtils_GraphTraverser_Next(&traverser); node; node = BShkbUtils_GraphTraverser_Next(&traverser))
    {
        if (node->m_type == 8)
            node->m_flags &= ~4ULL;
    }
    BSTBTreePolicy_dtor(&traverser.visited);
    BSTObjectArena_dtor(&traverser.arena);
}
}
}   // namespace f4m_141884030

// @f4 0x1418840a0
// <lambda_86f5e395ba552d579696358db0923117>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1418840b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_86f5e395_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1418840b0

// @f4 0x141884130
// <lambda_a71363211b0d4271b24d2b2ceff9f562>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141884140 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141884140 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141884140 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141884140* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141884140* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_a7136321_op_call(void* context, Entry141884140** item)
{
    EntryManager141884140* manager = DAT_1438ccfd0;
    Entry141884140* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141884140

// @f4 0x141884180
// <lambda_a71363211b0d4271b24d2b2ceff9f562>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141884190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a7136321(ManagedObject* const& object)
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
}   // namespace f4m_141884190

// @f4 0x141884210
// `anonymous namespace'::StateMachineSpeedInformationInitializationFunctor::operator()   animationspeedinformationutils.cpp:34
namespace f4m_141884220 {
bool AnimationSpeedInformation_GetContourForStateMachine(uint8_t *, uint8_t *, uint8_t *);
void BShkbUtils_CreateBehaviorPrependedName(uint8_t *, uint8_t *, uint8_t *);
bool BShkbUtils_SearchAllStateMachineChildrenFunctor_op_call(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
uint64_t BSFixedString_ctor(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

inline void decref_25(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

bool StateMachineSpeedInformationInitializationFunctor_op_call(uint8_t *a1,uint8_t *a2, uint8_t *a3,uint8_t *a4, uint8_t *a5)
{
    int *v1;
    bool v2;
    uint8_t *v3;
    char *v4;
    uint64_t *home_8;
    uint64_t home_10;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s138;

    m_s138.f1 = (char *)0x0;
    m_s138.f2 = 0;
    BShkbUtils_CreateBehaviorPrependedName (*(uint8_t **)(a2 + 0x10),(uint8_t *)(a3 + 0x38),m_s138.f0);
    v4 = "";
    if (m_s138.f1 != (char *)0x0) {
        v4 = m_s138.f1;
    }
    home_8 = (uint64_t *)0x0;
    v3 = (uint8_t *)BSFixedString_ctor((uint8_t *)(&home_10),v4);
    v2 = AnimationSpeedInformation_GetContourForStateMachine (*(uint8_t **)(a1 + 8),v3, (uint8_t *) &home_8);
    BSFixedString_dtor((uint8_t *)(&home_10));
    if (v2) {
        *(uint64_t *)(a3 + 0x30) = *(uint64_t *)(a3 + 0x30) | 4;
    }
    v2 = BShkbUtils_SearchAllStateMachineChildrenFunctor_op_call(a1,a2,a3,a4,a5);
    if (home_8 != (uint64_t *)0x0) {
        v1 = (int *)(home_8 + 1);
        decref_25(v1, home_8);
    }
    return v2;
}
}   // namespace f4m_141884220

// @f4 0x141884300
// `anonymous namespace'::StateMachineSpeedInformationInitializationFunctor::`scalar deleting destructor'
namespace f4m_141884310 {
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

// src: RTTI (.?AVStateMachineSpeedInformationInitializationFunctor@?A0xbf325e0c@@; in an anonymous namespace in the original)
class StateMachineSpeedInformationInitializationFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
public:
    virtual ~StateMachineSpeedInformationInitializationFunctor() {}
};

// src: RTTI (slot 0 of StateMachineSpeedInformationInitializationFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StateMachineSpeedInformationInitializationFunctor* object, unsigned int flags)
{
    object->StateMachineSpeedInformationInitializationFunctor::~StateMachineSpeedInformationInitializationFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141884310

// @f4 0x142ae1f40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ae1f50 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ae1f50

// @f4 0x142ae1f50
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ae1f60 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ae1f60

// @f4 0x142ae1f70
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ae1f80 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ae1f80

// @f4 0x142ae1f90
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae1fa0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae1fa0

// @f4 0x142ae1fa0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ae1fb0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ae1fb0

// @f4 0x142bfcac0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfcad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfcad0
