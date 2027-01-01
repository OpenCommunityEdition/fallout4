#include "f4_common.h"
#include <string.h>
#include <type_traits>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <math.h>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <new>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <atomic>

// @f4 0x140198ca0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140198cb0 {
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
}   // namespace f4m_140198cb0

// @f4 0x140198cf0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140198d00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140198d00

// @f4 0x140198d60
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140198d70 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140198d70

// @f4 0x140198dc0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140198dd0 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140198dd0;

class Checker_140198dd0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140198dd0* a_item);  // 20
};

struct Callback_140198dd0 {
    bool*              result;   // 00
    Checker_140198dd0* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140198dd0* a_item);
};

uint32_t Callback_140198dd0::lambda_8070c6ed_op_call(void* a_key, Item_140198dd0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140198dd0

// @f4 0x140198e00
// InteractionUtils::InteractionData::InteractionData   bgsinteractionutils.cpp:360
namespace f4m_140198e10 {
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSFixedString_ctor(uint64_t, uint64_t);

uint64_t InteractionUtils_InteractionData_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x8) = 0;
    BSTArrayBase_ctor((arg1 + 0x18));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value5;
    BSFixedString_ctor(arg1 + 0x28, arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = arg2;
    return arg1;
}
}   // namespace f4m_140198e10

// @f4 0x140199d60
// InteractionUtils::InteractionCombatData::InteractionCombatData   bgsinteractionutils.cpp:600
namespace f4m_140199d70 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct FUN_140199d70_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" FUN_140199d70_Struct* InteractionUtils_InteractionCombatData_ctor(FUN_140199d70_Struct* self, const uint64_t* src, const uint64_t* src2, const void* str, uint8_t flag)
{
    self->unk00 = src[0];
    self->unk08 = src[1];
    self->unk10 = src2[0];
    BSFixedString_ctor(&self->unk18, str);
    self->unk20 = flag;
    return self;
}
}   // namespace f4m_140199d70

// @f4 0x140199db0
// InteractionUtils::CollectCombatData   bgsinteractionutils.cpp:611
namespace f4m_140199dc0 {
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t) throw();
void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t, uint32_t) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSScrapArrayAllocator_Deallocate(void*) throw();
void CollectQualifyingSubgraphsForRaceHelper_f(uint32_t, int, int, void*, void*, void*) throw();
bool CreateIdleRootArray(void*, uint32_t, void*, void*) throw();
void AnimationEventLookupSingleton_ForEachImportantEventData(void*, void*) throw();
void IAnimationEventDataForEachFunctor_dtor(void*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

template <typename T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t initialCapacity) {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(static_cast<BSTArrayBase*>(this));
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(this), &functor, initialCapacity, sizeof(T));
    }

    ~BSScrapArray() throw() {
        if (data) {
            T* p = static_cast<T*>(data);
            if (size) {
                uint64_t count = size;
                do {
                    p->~T();
                    ++p;
                    --count;
                } while (count);
            }
            BSScrapArrayAllocator_Deallocate(static_cast<BSScrapArrayAllocator*>(this));
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
    }

    void Reserve(uint32_t newCapacity) {
        if (newCapacity > capacity) {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            BSTArrayBase_SetAllocSize(static_cast<BSTArrayBase*>(this), &functor, capacity, newCapacity, sizeof(T));
        }
    }
};

struct Entry {
    BSFixedString str1;
    BSFixedString str2;
    void* ptr;
    uint64_t unk18;
};

struct OutEntry {
    uint64_t data[5];
};

struct InteractionCombatDataCollectFunctor {
    virtual void Run() {}
    void* ptr;
    void* out;
    bool found;
};

struct Context {
    uint8_t pad0[0x14];
    uint32_t id;
};

bool InteractionUtils_CollectCombatData(Context* ctx, uint32_t arg2, void* arg3, void* arg4, BSScrapArray<OutEntry>* outArray)
{
    bool result = false;
    BSScrapArray<void*> arr1(0x10);
    BSScrapArray<Entry> arr2(0x10);

    CollectQualifyingSubgraphsForRaceHelper_f(ctx->id, 1, 0, arg3, arg4, &arr1);
    if (CreateIdleRootArray(ctx, arg2, &arr1, &arr2)) {
        outArray->Reserve(outArray->size + 0x20);
        for (uint32_t i = 0; i < arr2.size; ++i) {
            Entry& entry = static_cast<Entry*>(arr2.data)[i];
            InteractionCombatDataCollectFunctor functor;
            functor.ptr = entry.ptr;
            functor.out = outArray;
            functor.found = false;
            AnimationEventLookupSingleton_ForEachImportantEventData(&entry.str2, &functor);
            result = functor.found || result;
            IAnimationEventDataForEachFunctor_dtor(&functor);
        }
    }
    return result;
}
}   // namespace f4m_140199dc0

// @f4 0x14019b1b0
// InteractionUtils::GetAllAvailableEntryPoints   bgsinteractionutils.cpp:980
namespace f4m_14019b1c0 {
struct StopEntry32
{
    char bytes[0x20];
};

struct StopFormPart
{
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[0x188 - 0x1b];
    StopEntry32* entries;
    unsigned int capacity;
    unsigned int pad194;
    unsigned int count;
};

struct StopOwnerObj
{
    char pad00[0xe0];
    StopFormPart* form;
};

struct StopResultInfo
{
    char pad00[0x18];
    int found;
};

struct StopVisitContext
{
    void* first;
    StopOwnerObj* owner;
    void* second;
    int value;
    StopResultInfo* result;
    bool active;
    bool option;
    bool stop;
};

bool TESObjectREFR_IsFurniture(StopOwnerObj* owner);
bool TESFurniture_IsFirstOnly(StopOwnerObj* owner);
bool TESFurniture_GetMarkerEnabled(StopFormPart* form, unsigned int index);
int CollectMarkerDataFunctor_op_call(StopVisitContext* ctx, unsigned int index, StopEntry32* entry);

static inline StopFormPart* GetForm(StopOwnerObj* owner)
{
    return TESObjectREFR_IsFurniture(owner) ? owner->form : 0;
}

static inline bool HasType(StopFormPart* form, unsigned char type)
{
    return form && form->formType == type;
}

bool InteractionUtils_GetAllAvailableEntryPoints(void* first, void* second, int value, bool check, bool option, StopOwnerObj* owner, StopResultInfo* result)
{
    StopVisitContext ctx;
    ctx.first = first;
    ctx.owner = owner;
    ctx.second = second;
    ctx.value = value;
    ctx.result = result;
    ctx.option = option;
    ctx.stop = true;
    StopFormPart* current = GetForm(owner);
    ctx.active = check && current && TESFurniture_IsFirstOnly(owner);

    StopFormPart* form = owner->form;
    if (!HasType(owner->form, 0x2a) && !HasType(owner->form, 0x37))
        return false;

    // Visit each enabled entry until the visitor stops returning 1.
    int status = 1;
    unsigned int i = 0;
    while (status == 1 && i < form->count)
    {
        if (TESFurniture_GetMarkerEnabled(form, i))
            status = CollectMarkerDataFunctor_op_call(&ctx, i, &form->entries[i]);
        ++i;
    }
    return result->found ? true : false;
}
}   // namespace f4m_14019b1c0

// @f4 0x14019b2c0
// InteractionUtils::GetAllAvailableExitPoints   bgsinteractionutils.cpp:1006
namespace f4m_14019b2d0 {
struct Entry32
{
    char bytes[0x20];
};

struct FormPart
{
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[0x188 - 0x1b];
    Entry32* entries;
    unsigned int capacity;
    unsigned int pad194;
    unsigned int count;
};

struct OwnerObj
{
    char pad00[0xe0];
    FormPart* form;
};

struct ResultInfo
{
    char pad00[0x18];
    int found;
};

struct VisitContext
{
    void* first;
    OwnerObj* owner;
    void* second;
    int value;
    ResultInfo* result;
    bool active;
    bool option;
    bool stop;
};

bool TESObjectREFR_IsFurniture(OwnerObj* owner);
bool TESFurniture_IsFirstOnly(OwnerObj* owner);
bool TESFurniture_GetMarkerEnabled(FormPart* form, unsigned int index);
int CollectMarkerDataFunctor_op_call(VisitContext* ctx, unsigned int index, Entry32* entry);

static inline FormPart* GetForm(OwnerObj* owner)
{
    return TESObjectREFR_IsFurniture(owner) ? owner->form : 0;
}

static inline bool HasType(FormPart* form, unsigned char type)
{
    return form && form->formType == type;
}

bool InteractionUtils_GetAllAvailableExitPoints(void* first, void* second, int value, bool check, bool option, OwnerObj* owner, ResultInfo* result)
{
    VisitContext ctx;
    ctx.first = first;
    ctx.owner = owner;
    ctx.second = second;
    ctx.value = value;
    ctx.result = result;
    ctx.option = option;
    ctx.stop = false;
    FormPart* current = GetForm(owner);
    ctx.active = check && current && TESFurniture_IsFirstOnly(owner);

    FormPart* form = owner->form;
    if (!HasType(owner->form, 0x2a) && !HasType(owner->form, 0x37))
        return false;

    // Visit each enabled entry until the visitor stops returning 1.
    int status = 1;
    unsigned int i = 0;
    while (status == 1 && i < form->count)
    {
        if (TESFurniture_GetMarkerEnabled(form, i))
            status = CollectMarkerDataFunctor_op_call(&ctx, i, &form->entries[i]);
        ++i;
    }
    return result->found ? true : false;
}
}   // namespace f4m_14019b2d0

// @f4 0x14019b3d0
// InteractionUtils::CollectQualifyingSubgraphsForRace   bgsinteractionutils.cpp:1393
namespace f4m_14019b3e0 {
struct Record_14019b3e0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int unk10;
    unsigned int value;
};

extern unsigned char CollectQualifyingSubgraphsForRaceHelper_f(unsigned int, unsigned int, unsigned char,
                                  const void*, const void*, const void*);

unsigned char InteractionUtils_CollectQualifyingSubgraphsForRace(const Record_14019b3e0* record, unsigned int argument,
                          unsigned char option, const void* data,
                          const void* context, const void* extra)
{
    return CollectQualifyingSubgraphsForRaceHelper_f(record->value, argument, option, data, context, extra);
}
}   // namespace f4m_14019b3e0

// @f4 0x14019bed0
// InteractionUtils::GetPassengerMountKeyword   bgsinteractionutils.cpp:1399
namespace f4m_14019bee0 {
extern void* DAT_1458d4788;

void* InteractionUtils_GetPassengerMountKeyword()
{
    return DAT_1458d4788;
}
}   // namespace f4m_14019bee0

// @f4 0x14019bee0
// InteractionUtils::GetGunnerSeatKeyword   bgsinteractionutils.cpp:1405
namespace f4m_14019bef0 {
extern void* DAT_1458d47c0;

void* InteractionUtils_GetGunnerSeatKeyword()
{
    return DAT_1458d47c0;
}
}   // namespace f4m_14019bef0

// @f4 0x14019bef0
// InteractionUtils::GetPassengerSeatKeyword   bgsinteractionutils.cpp:1411
namespace f4m_14019bf00 {
extern void* DAT_1458d47f8;

void* InteractionUtils_GetPassengerSeatKeyword()
{
    return DAT_1458d47f8;
}
}   // namespace f4m_14019bf00

// @f4 0x14019bf00
// InteractionUtils::GetVehicleLinkedRefKeyword   bgsinteractionutils.cpp:1417
namespace f4m_14019bf10 {
// A global singleton pointer.
extern void* DAT_1458d4830;

// Returns the singleton stored at DAT_1458d4830.
void* InteractionUtils_GetVehicleLinkedRefKeyword()
{
    return DAT_1458d4830;
}
}   // namespace f4m_14019bf10

// @f4 0x14019bf10
// InteractionUtils::GetFurnitureAllowExitThroughGeometryKeyword   bgsinteractionutils.cpp:1423
namespace f4m_14019bf20 {
extern void* DAT_1458d4868;

void* InteractionUtils_GetFurnitureAllowExitThroughGeometryKeyword()
{
    return DAT_1458d4868;
}
}   // namespace f4m_14019bf20

// @f4 0x14019bf20
// InteractionUtils::GetFurnitureAllowEnterThroughGeometryKeyword   bgsinteractionutils.cpp:1429
namespace f4m_14019bf30 {
struct UnknownData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

extern UnknownData* DAT_1458d48a0;

UnknownData* InteractionUtils_GetFurnitureAllowEnterThroughGeometryKeyword()
{
    UnknownData* object = DAT_1458d48a0;
    if (object != NULL && object->unknown01a == 4)
        return object;
    return NULL;
}
}   // namespace f4m_14019bf30

// @f4 0x14019bf40
// InteractionUtils::GetCutNavmeshWhenLandedKeyword   bgsinteractionutils.cpp:1435
namespace f4m_14019bf50 {
extern void* DAT_1458d48d8;

void* InteractionUtils_GetCutNavmeshWhenLandedKeyword()
{
    return DAT_1458d48d8;
}
}   // namespace f4m_14019bf50

// @f4 0x14019bf50
// InteractionUtils::GetStayInFurnitureOnDeathKeyword   bgsinteractionutils.cpp:1441
namespace f4m_14019bf60 {
extern char* DAT_1458d4910;

char* InteractionUtils_GetStayInFurnitureOnDeathKeyword()
{
	char* pObject = DAT_1458d4910;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_14019bf60

// @f4 0x14019bf70
// InteractionUtils::QUprightAngleCosine   bgsinteractionutils.cpp:1448
namespace f4m_14019bf80 {
extern float DAT_1458d4740;

float InteractionUtils_QUprightAngleCosine()
{
    return DAT_1458d4740;
}
}   // namespace f4m_14019bf80

// @f4 0x14019bf80
// InteractionUtils::InitSDM   bgsinteractionutils.cpp:1458
namespace f4m_14019bf90 {
extern float DAT_1436d8d90;
extern float DAT_1458d4740;
void BSFurnitureMarkerUtils_InitSDM();

// src: the fFurnitureUprightAngle setting supplies the angle in degrees.
void InitializeFurnitureAngleAndNames()
{
    const float degreesToRadians = 0.01745329252f;
    DAT_1458d4740 = cosf((DAT_1436d8d90 + 0.001f) * degreesToRadians);
    BSFurnitureMarkerUtils_InitSDM();
}
}   // namespace f4m_14019bf90

// @f4 0x14019bfc0
// InteractionUtils::KillSDM   bgsinteractionutils.cpp:1465
namespace f4m_14019bfd0 {
// Does nothing (an empty override or callback).
void InteractionUtils_KillSDM()
{
}
}   // namespace f4m_14019bfd0

// @f4 0x14019bfd0
// `anonymous namespace'::CalculateUprightAngleCosine   bgsinteractionutils.cpp:107
namespace f4m_14019bfe0 {
extern float DAT_1436d8d90;
extern float DAT_1458d4740;

// src: the fFurnitureUprightAngle setting supplies the angle in degrees.
void UpdateFurnitureUprightCosine()
{
    const float degreesToRadians = 0.01745329252f;
    DAT_1458d4740 = cosf((DAT_1436d8d90 + 0.001f) * degreesToRadians);
}
}   // namespace f4m_14019bfe0

// @f4 0x14019c010
// `anonymous namespace'::CollectEqualityCheckFunctor   bgsinteractionutils.cpp:115
namespace f4m_14019c020 {
void CompareArraysIgnoreOrder();

void CollectEqualityCheckFunctor_f(void)
{
    CompareArraysIgnoreOrder();
    return;
}
}   // namespace f4m_14019c020

// @f4 0x14019c020
// `anonymous namespace'::CollectQualifyingSubgraphsForRaceHelper   bgsinteractionutils.cpp:205
namespace f4m_14019c030 {
struct AnimationGraphManager;
struct SubgraphFilter;
struct SubgraphProperties;
struct ScrapHeap;
struct FixedString
{
    const char* text;
};

template <class Entry>
struct ScrapAllocator
{
    ScrapHeap* heap;
    Entry* entries;
    uint32_t capacity;
};

template <class Entry>
struct ScrapArray
{
    ScrapAllocator<Entry> allocator;
    uint32_t count;
};

struct CollectedSubgraph
{
    ScrapArray<FixedString> conditions;
    FixedString name;
    SubgraphProperties* properties;
};

struct CollectSubgraphs
{
    const void* vtable;
    SubgraphFilter* filter;
    ScrapArray<FixedString> names;
    SubgraphProperties* properties;
    ScrapArray<FixedString>* output;
    ScrapArray<CollectedSubgraph> collected;
    uint32_t matchedGraphs;
    bool found;
};

extern AnimationGraphManager* DAT_1458ced70;

void CollectQualifyingSubgraphsFunctor_ctor(CollectSubgraphs* collector, SubgraphFilter* filter,
                   SubgraphProperties* properties, ScrapArray<FixedString>* output);
void BGSAnimationSubGraphDataSingleton_ForEachDataOfRace(AnimationGraphManager* manager, uint32_t graphId, uint32_t* flags,
                   bool includeInactive, CollectSubgraphs* collector);
void AddUnique_f(ScrapArray<FixedString>* output, const FixedString& name);
void BSTArray_dtor(ScrapArray<CollectedSubgraph>* collected);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator<FixedString>* allocator);
void BSTArrayBase_dtor(uint32_t* count);

bool CollectQualifyingSubgraphsForRaceHelper_f(uint32_t graphId, uint32_t flags, bool includeInactive, SubgraphFilter* filter,
                   SubgraphProperties* properties, ScrapArray<FixedString>* output)
{
    CollectSubgraphs collector;
    CollectQualifyingSubgraphsFunctor_ctor(&collector, filter, properties, output);
    BGSAnimationSubGraphDataSingleton_ForEachDataOfRace(DAT_1458ced70, graphId, &flags, includeInactive, &collector);

    for (uint32_t index = 0; index < collector.collected.count; ++index)
        AddUnique_f(collector.output, collector.collected.allocator.entries[index].name);

    const bool found = collector.found;
    BSTArray_dtor(&collector.collected);
    if (collector.names.allocator.entries)
    {
        BSScrapArrayAllocator_Deallocate(&collector.names.allocator);
        collector.names.count = 0;
    }
    BSTArrayBase_dtor(&collector.names.count);
    return found;
}
}   // namespace f4m_14019c030

// @f4 0x14019c9c0
// `anonymous namespace'::CreateInteractionDataForIdles   bgsinteractionutils.cpp:312
namespace f4m_14019c9d0 {
// src: PC_PDB_2019 0x14019c9d0 (function name, parameters and locals)
// src: PDB 1.10.155 (stand-in types and their members)

// The empty string the string helpers fall back to.
extern const char DAT_142c4bb83[];

// src: PDB 1.10.155 - a subgraph is identified by the number at the end of its file name.
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

// src: PDB 1.10.155 - the animation event name of an idle form, at 0x50.
struct TESIdleForm
{
    unsigned char unknown[0x50];
    BSFixedString animationEventName;   // 0x50
};

// src: PDB 1.10.155 - one idle that qualified, with the pieces the interaction data needs.
struct CollectQualifyingIdlesHelperData
{
    SubgraphIdentifier subgraphIdentifier;   // 0x00
    BSFixedString eventName;                 // 0x08
    BSFixedString animationName;             // 0x10
    TESIdleForm* pIdleForm;                  // 0x18
};

// src: PDB 1.10.155 - the interaction data of one idle.
struct InteractionData
{
    unsigned char data[0x38];
};

// src: PDB 1.10.155 - BSScrapArray<T> = the scrap heap allocator plus the element count.
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    T* pBuffer() const { return static_cast<T*>(BSScrapArrayAllocator::data); }
    T& operator[](uint32_t auiIndex) { return pBuffer()[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return pBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 - the fixed-length string the path helpers fill in: a 260 character buffer,
// the pointer to the part in use and its length. 16 byte aligned, the way the helpers expect it.
struct __declspec(align(16)) BSStaticStringT_260;

// src: PC_PDB_2019 0x14003b0a0 - BSStringT<char,260,FixedLengthMemoryManagementPol>::Set
void BSStringT_Set(BSStaticStringT_260* apString, const char* apText, unsigned __int64 auiMaxLen);

struct __declspec(align(16)) BSStaticStringT_260
{
    char sBuffer[0x104];       // 0x000
    char* pString;            // 0x108
    unsigned short sLen;      // 0x110
    unsigned short sMaxLen;   // 0x112

    BSStaticStringT_260() : pString(nullptr), sLen(0), sMaxLen(0) {}
    void Clear()
    {
        pString = nullptr;
        sLen = 0;
        sMaxLen = 0;
    }
    void Set(const char* apText, unsigned __int64 auiMaxLen) { BSStringT_Set(this, apText, auiMaxLen); }
    const char* QString() const { return pString ? pString : DAT_142c4bb83; }
};

// src: PC_PDB_2019 0x141b41ca0 - BSFixedString::BSFixedString
void BSFixedString_ctor_2(BSFixedString* apString);
// src: PC_PDB_2019 0x141b41d40 - BSFixedString::BSFixedString(const char*)
BSFixedString* BSFixedString_ctor_3(BSFixedString* apString, const char* apText);
// src: PC_PDB_2019 0x141b41e60 - BSFixedString::~BSFixedString
void BSFixedString_dtor(BSFixedString* apString);
// src: PC_PDB_2019 0x141b41fe0 - BSFixedString::QString
const char* BSFixedString_QString(const BSFixedString* apString);
// src: PC_PDB_2019 0x14002aec0 - AnimationEventLookupSingleton::GetClipGeneratorForEvent
bool AnimationEventLookupSingleton_GetClipGeneratorForEvent(const BSFixedString* apEventName, const BSFixedString* apIdleName, BSFixedString* apClipGeneratorName);
// src: PC_PDB_2019 0x14019e3e0 - BSTArray<InteractionData,BSScrapArrayAllocator>::Add
uint32_t BSTArray_Add(BSScrapArray<InteractionData>* apArray, const TESIdleForm* apIdleForm,
                      const BSFixedString* apAnimationName, const SubgraphIdentifier* apSubgraphIdentifier);
// src: PC_PDB_2019 0x1401a23f0 - BSTArray<InteractionData,BSScrapArrayAllocator>::Remove
void BSTArray_Remove(BSScrapArray<InteractionData>* apArray, uint32_t auiIndex, uint32_t auiCount);
// src: PC_PDB_2019 0x140801950 - AnimationSystemUtils::CreateAnimationClipInfoFromStoredData
bool AnimationSystemUtils_CreateAnimationClipInfoFromStoredData(const SubgraphIdentifier* apSubgraphIdentifier, const BSFixedString* apClipGeneratorName,
                   const BSFixedString* apAnimationName, InteractionData* apInteractionData);
// src: PC_PDB_2019 0x141b458a0 - FilePathUtilities::SplitExt
bool FilePathUtilities_SplitExt(const char* apPath, BSStaticStringT_260* apFile, BSStaticStringT_260* apExt);

// src: PC_PDB_2019 0x14019c9d0
namespace
{
    bool CreateInteractionDataForIdles(const BSScrapArray<CollectQualifyingIdlesHelperData>& arIdleA,
                                       BSScrapArray<InteractionData>& arEntryDataA)
    {
        bool bResult = false;
        for (uint32_t i = 0; i < arIdleA.size; ++i)
        {
            BSFixedString clipGeneratorName;
            BSFixedString_ctor_2(&clipGeneratorName);
            const TESIdleForm* pIdleForm = arIdleA[i].pIdleForm;
            if (AnimationEventLookupSingleton_GetClipGeneratorForEvent(&arIdleA[i].eventName, &pIdleForm->animationEventName, &clipGeneratorName))
            {
                uint32_t uiIndex = BSTArray_Add(&arEntryDataA, arIdleA[i].pIdleForm, &arIdleA[i].animationName,
                                                 &arIdleA[i].subgraphIdentifier);

                const char* pAnimName = BSFixedString_QString(&arIdleA[i].animationName);
                BSStaticStringT_260 animName;
                animName.Set(pAnimName, 0);

                BSStaticStringT_260 temp;
                FilePathUtilities_SplitExt(animName.QString(), &animName, &temp);

                BSFixedString animClipName;
                bool bFailed = !AnimationSystemUtils_CreateAnimationClipInfoFromStoredData(&arIdleA[i].subgraphIdentifier, &clipGeneratorName,
                                              BSFixedString_ctor_3(&animClipName, animName.QString()),
                                              &arEntryDataA[uiIndex]);
                BSFixedString_dtor(&animClipName);
                if (bFailed)
                    BSTArray_Remove(&arEntryDataA, uiIndex, 1);
                else
                    bResult = true;
            }
            BSFixedString_dtor(&clipGeneratorName);
        }
        return bResult;
    }
}
}   // namespace f4m_14019c9d0

// @f4 0x14019cce0
// `anonymous namespace'::GetIdlesAndCreateInteractionData   bgsinteractionutils.cpp:375
namespace f4m_14019ccf0 {
extern unsigned char DAT_142c49db8[];
unsigned char CreateIdleRootArray(__int64, int, __int64, __int64);
unsigned char CollectQualifyingIdlesForBehaviors(__int64, __int64, int, __int64, __int64, __int64, unsigned char, __int64);
bool CreateInteractionDataForIdles_f(__int64, __int64);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_InitialReserve(__int64, __int64, int, int);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
void BSFixedString_dtor(__int64);

int GetIdlesAndCreateInteractionData_f(__int64 a0, int a1, int a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6, __int64 a7)
{
    struct { __int64 q[11]; } lframe;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1014;
    unsigned int v1015;
    bool v1016;
    __int64 v1030;
    __int64 v1031;
    unsigned int v1032;
    unsigned int v1033;
    __int64 v1034;
    __int64 v1035;
    __int64 v1049;
    __int64 v1063;
    unsigned int v1064;
    __int64 v1065;
    __int64 v1066;
    unsigned int v1067;
    __int64 v1081;
    __int64 v1082;
    unsigned int v1083;
    __int64 v1084;
    unsigned char v1089;
    unsigned int v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1102;
    __int64 v1103;
    __int64 v1104;
    unsigned int v1105;
    unsigned char v1110;
    __int64 v1119;
    __int64 v1120;
    bool v1125;
    __int64 v1134;
    unsigned int v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v1138;
    __int64 v1152;
    __int64 v1166;
    __int64 v1180;
    __int64 v1194;
    unsigned int v1195;
    __int64 v1196;
    __int64 v1197;
    __int64 v1211;
    __int64 v1225;
    __int64 v1239;
    __int64 v1253;
    __int64 v1255;
    __int64 v1256;
    __int64 v1257;
    __int64 v_l40;
    __int64 v_w_rsp;
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(a0));
    v1012 = (__int64)((__int64)&lframe + (__int64)80);
    v1013 = (__int64)((__int64)(a3));
    v1014 = (unsigned int)((unsigned int)(a2));
    v1015 = (unsigned int)((unsigned int)(a1));
    v1016 = false;
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1010);
    *(int*)((char*)((__int64)&lframe) + 72) = (int)((unsigned int)(v1010));
    BSTArrayBase_ctor((__int64)(v1012));
    v1030 = (__int64)((__int64)&lframe + (__int64)56);
    v1031 = (__int64)((__int64)DAT_142c49db8);
    v1032 = (unsigned int)((unsigned int)(v1010) + (unsigned int)32);
    v1033 = (unsigned int)((unsigned int)(v1010) + (unsigned int)16);
    v1034 = (__int64)((__int64)&lframe + (__int64)8);
    v1035 = (__int64)((__int64)&lframe + (__int64)80);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1030);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
    BSTArrayBase_InitialReserve((__int64)(v1035), (__int64)(v1034), (int)((int)(v1033)), (int)((int)(v1032)));
    v1049 = (__int64)((__int64)&lframe + (__int64)48);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1010);
    *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1010));
    BSTArrayBase_ctor((__int64)(v1049));
    v1063 = (__int64)((__int64)&lframe + (__int64)24);
    v1064 = (unsigned int)((int)32);
    v1065 = (__int64)((__int64)&lframe + (__int64)8);
    v1066 = (__int64)((__int64)&lframe + (__int64)48);
    v1067 = (unsigned int)(v1064);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1063);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
    BSTArrayBase_InitialReserve((__int64)(v1066), (__int64)(v1065), (int)((int)(v1067)), (int)((int)(v1064)));
    v1081 = (__int64)((__int64)(a6));
    v1082 = (__int64)((__int64)&lframe + (__int64)56);
    v1083 = (unsigned int)(v1015);
    v1084 = (__int64)(v1011);
    v1089 = (unsigned char)CreateIdleRootArray((__int64)(v1084), (int)((int)(v1083)), (__int64)(v1081), (__int64)(v1082));
    if (v1089 != (unsigned char)0) {
        v1098 = (unsigned int)(*(int*)((char*)(v1011) + 20));
        v1099 = (__int64)((__int64)&lframe);
        v1100 = (__int64)((__int64)&lframe + (__int64)56);
        *(int*)((char*)((__int64)&lframe)) = (int)(v1098);
        v1101 = (__int64)((__int64)&lframe + (__int64)24);
        v1102 = (__int64)(v1013);
        v1103 = (__int64)((__int64)(a5));
        v1104 = (__int64)((__int64)(a4));
        v1105 = (unsigned int)(v1014);
        v1110 = (unsigned char)CollectQualifyingIdlesForBehaviors((__int64)(v1100), (__int64)(v1099), (int)((int)(v1105)), (__int64)(v1102), (__int64)(v1104), (__int64)(v1103), (unsigned char)(false), (__int64)(v1101));
        if (v1110 != (unsigned char)0) {
            v1119 = (__int64)((__int64)(a7));
            v1120 = (__int64)((__int64)&lframe + (__int64)24);
            v1125 = CreateInteractionDataForIdles_f((__int64)(v1120), (__int64)(v1119));
            v1016 = v1125;
        }
    }
    v1134 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 32));
    if (v1134 != (__int64)0) {
        v1135 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 48));
        if (v1135 != (unsigned int)0) {
            v1136 = (__int64)(v1134 + (__int64)8);
            v1137 = (unsigned int)(v1135);
            do {
                v1138 = (__int64)(v1136 + (__int64)8);
                BSFixedString_dtor((__int64)(v1138));
                v1152 = (__int64)(v1136);
                BSFixedString_dtor((__int64)(v1152));
                v1136 = (__int64)(v1136 + (__int64)32);
                v1137 = (__int64)(v1137 - (__int64)1);
            } while (v1137 != (__int64)0);
        }
        v1166 = (__int64)((__int64)&lframe + (__int64)24);
        BSScrapArrayAllocator_Deallocate((__int64)(v1166));
        *(int*)((char*)((__int64)&lframe) + 48) = (int)((unsigned int)(v1010));
    }
    v1180 = (__int64)((__int64)&lframe + (__int64)48);
    BSTArrayBase_dtor((__int64)(v1180));
    v1194 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 64));
    if (v1194 != (__int64)0) {
        v1195 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 80));
        if (v1195 != (unsigned int)0) {
            v1196 = (unsigned int)(v1195);
            do {
                v1197 = (__int64)(v1194 + (__int64)8);
                BSFixedString_dtor((__int64)(v1197));
                v1211 = (__int64)(v1194);
                BSFixedString_dtor((__int64)(v1211));
                v1194 = (__int64)(v1194 + (__int64)32);
                v1196 = (__int64)(v1196 - (__int64)1);
            } while (v1196 != (__int64)0);
        }
        v1225 = (__int64)((__int64)&lframe + (__int64)56);
        BSScrapArrayAllocator_Deallocate((__int64)(v1225));
        *(int*)((char*)((__int64)&lframe) + 80) = (int)((unsigned int)(v1010));
    }
    v1239 = (__int64)((__int64)&lframe + (__int64)80);
    BSTArrayBase_dtor((__int64)(v1239));
    v1253 = (__int64)((__int64)&v_l40);
    v1255 = (__int64)(*(__int64*)((char*)(v1253) + 48));
    v1256 = (__int64)(*(__int64*)((char*)(v1253) + 56));
    v1257 = (__int64)(*(__int64*)((char*)(v1253) + 64));
    v_w_rsp = (__int64)(v1253);
    return (int)(v1016);
}
}   // namespace f4m_14019ccf0

// @f4 0x14019cec0
// <lambda_13c96be840036f936cf79dcb807c7859>::operator()   bgsinteractionutils.cpp:553
namespace f4m_14019ced0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Member8_Arg1
{
	char data[0x8];
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	Member10_Arg1 k10;
};

void BSTArray_Add_2(unsigned __int64, unsigned __int64, void*, unsigned __int64, void*);

unsigned int lambda_13c96be8_op_call(Object* apThis, Arg1* apArg1)
{
	BSTArray_Add_2(apThis->u0, apThis->u8, &apArg1->k8, apThis->u10, &apArg1->k10);
	return 1;
}
}   // namespace f4m_14019ced0

// @f4 0x14019dcc0
// <lambda_9b812512528fbdae2e68967be2e66af1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14019dcd0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9b812512_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14019dcd0

// @f4 0x14019dd40
// <lambda_afbb9b86bbcd343534848eb7f2a0c297>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14019dd50 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_afbb9b86_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14019dd50

// @f4 0x14019ddd0
// <lambda_5756ef478879bfc6ce39c9f57bff6b08>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14019dde0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_5756ef47_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14019dde0

// @f4 0x14019ddf0
// <lambda_5756ef478879bfc6ce39c9f57bff6b08>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14019de00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5756ef47(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14019de00

// @f4 0x14019de40
// <lambda_279274ac8bcf83307c9bea4381530711>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14019de50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_279274ac_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14019de50

// @f4 0x14019de90
// <lambda_279274ac8bcf83307c9bea4381530711>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14019dea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_279274ac(ManagedObject* const& object)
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
}   // namespace f4m_14019dea0

// @f4 0x14019df50
// BSScrapArray<BGSKeyword const *>::BSScrapArray<BGSKeyword const *><BGSKeyword const *,BSTSmallArrayHeapAllocator<8> >   bsscraparray.inl:84
namespace f4m_14019df60 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14019df60

// @f4 0x14019df70
// BSTArray<BGSKeyword const *,BSScrapArrayAllocator>::BSTArray<BGSKeyword const *,BSScrapArrayAllocator><BGSKeyword const *,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:121
namespace f4m_14019df80 {
class BGSKeyword;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14019df80Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown14019df80Functor& functor, uint32_t count, uint32_t itemSize);

// A position in an array of keywords.
class Unknown14019df80Iterator {
public:
    explicit Unknown14019df80Iterator(const BGSKeyword* const* item) : item(item) {}
    const BGSKeyword* const& operator*() const { return *item; }
    Unknown14019df80Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14019df80Iterator& other) const { return item != other.item; }

    const BGSKeyword* const* item;
};

// A BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >: one keyword in place; bit 31 of the capacity says
// the items are local.
class Unknown14019df80SmallArray {
public:
    const BGSKeyword* const* GetData() const
    {
        const BGSKeyword* const* pData;
        if (capacityAndFlag & 0x80000000) {
            pData = &local;
        } else {
            pData = heap;
        }
        return pData;
    }

    Unknown14019df80Iterator begin() const
    {
        const BGSKeyword* const* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown14019df80Iterator(first);
    }
    Unknown14019df80Iterator end() const
    {
        const BGSKeyword* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown14019df80Iterator(last);
    }

    uint32_t capacityAndFlag;
    union {
        const BGSKeyword** heap;
        const BGSKeyword* local;
    };
    BSTArrayBase base;
};

// A BSTArray<const BGSKeyword*, BSScrapArrayAllocator>.
class Unknown14019df80 {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown14019df80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(const BGSKeyword*));
    }

    void Add(const BGSKeyword* const& item)
    {
        Unknown14019df80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(const BGSKeyword*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<const BGSKeyword**>(allocator.data) + index) const BGSKeyword*(item);
        }
    }

    // Copies the keywords of a small array.
    Unknown14019df80* BSTArray_ctor(const Unknown14019df80SmallArray& aCopy);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x14019df80
Unknown14019df80* Unknown14019df80::BSTArray_ctor(const Unknown14019df80SmallArray& aCopy)
{
    allocator.heap = nullptr;
    allocator.data = nullptr;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_14019df80

// @f4 0x14019e080
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::Add<SubgraphIdentifier const &,BSTSmallArray<BGSKeyword const *,1> const &,unsigned int>   bstarray.inl:653
namespace f4m_14019e090 {
class ScrapHeap;  // src: PDB 1.10.155

extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

// CollectQualifyingSubgraphsHelperData: 0x30 bytes  // src: PDB 1.10.155
struct CollectQualifyingSubgraphsHelperData {
    char pad0[0x20];
    uint64_t identifier;
    uint32_t flags;
    uint32_t pad2c;
};

struct SubgraphIdentifier {  // src: PDB 1.10.155
    uint64_t identifier;
};

struct BSTSmallArray_BGSKeyword {
    char pad[1]; // opaque, passed by pointer
};

// BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTArray_CollectQualifyingSubgraphsHelperData {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

// Allocation functor for BSScrapArrayAllocator-backed arrays  // src: PDB 1.10.155
struct ScrapAllocatorFunctor {
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    ScrapAllocatorFunctor(BSScrapArrayAllocator* a)
        : vftable(DAT_142c49db8), pAllocator(a) {}
};

// BSTArray<BGSKeyword const *,BSScrapArrayAllocator>::BSTArray<BGSKeyword const *>  // src: PDB 1.10.155
void BSTArray_ctor(CollectQualifyingSubgraphsHelperData* record, const BSTSmallArray_BGSKeyword* keywords);

// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_3(
    BSTArray_CollectQualifyingSubgraphsHelperData* thisPtr,
    const SubgraphIdentifier* pIdentifier,
    const BSTSmallArray_BGSKeyword* pKeywords,
    uint32_t flags)
{
    ScrapAllocatorFunctor functor(&thisPtr->allocator);
    uint32_t capacity = thisPtr->allocator.capacity;
    uint32_t index = thisPtr->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0x30u);
    functor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFF) {
        CollectQualifyingSubgraphsHelperData* record =
            static_cast<CollectQualifyingSubgraphsHelperData*>(thisPtr->allocator.data) + index;
        if (record != nullptr) {
            BSTArray_ctor(record, pKeywords);
            record->identifier = pIdentifier->identifier;
            record->flags = flags;
        }
    }
    return index;
}
}   // namespace f4m_14019e090

// @f4 0x14019e290
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::Add<BSFixedString const &,BSFixedString const &,SubgraphIdentifier const &,bool>   bstarray.inl:665
namespace f4m_14019e2a0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void BGSBehaviorRootData_ctor(void* pDst, void* pArg2, void* pArg3, void* pArg4, uint8_t uArg5);

struct BSTArrayAllocatorFunctor_14019e2a0 {
    void* vftable;
    void* m_pArray;
};

struct Array_14019e2a0 {
    uint8_t m_o0[0x8];
    void* m_o8;
    uint32_t m_o10;
    uint8_t m_o14[0x4];
    uint8_t m_o18[0x8];
};

uint32_t BSTArray_Add_4(Array_14019e2a0* pThis, void* pArg2, void* pArg3, void* pArg4, uint8_t uArg5) {
    BSTArrayAllocatorFunctor_14019e2a0 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o18, &functor, pThis->m_o10, 0x20);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        void* pElem = reinterpret_cast<uint8_t*>(pThis->m_o8) + (static_cast<size_t>(idx) << 5);
        if (pElem != nullptr) {
            BGSBehaviorRootData_ctor(pElem, pArg2, pArg3, pArg4, uArg5);
        }
    }

    return idx;
}
}   // namespace f4m_14019e2a0

// @f4 0x14019e3d0
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::Add<TESIdleForm const &,BSFixedString const &,SubgraphIdentifier const &>   bstarray.inl:653
namespace f4m_14019e3e0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);
extern void BSTArrayBase_ctor(void* pObj);
extern void BSFixedString_ctor(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_Scrap_14019e3e0 {
    void* m_o00;
    void* m_o08;
};

struct Elem_14019e3e0 {
    uint64_t m_o00;
    uint64_t m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
};

struct Array_14019e3e0 {
    uint64_t m_o00;
    Elem_14019e3e0* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_Add(Array_14019e3e0* pThis, uint64_t arg2, const void* arg3, const uint64_t* arg4) {
    BSTArrayAllocatorFunctor_Scrap_14019e3e0 functor;
    functor.m_o00 = &DAT_142c49db8;
    functor.m_o08 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(pThis->m_o18, &functor, pThis->m_o10, 0x38);
    functor.m_o00 = &DAT_142c496c8;
    if (idx != (uint32_t)-1) {
        Elem_14019e3e0* pElem = &pThis->m_o08[(uint64_t)idx];
        if (pElem) {
            pElem->m_o00 = 0;
            pElem->m_o08 = 0;
            pElem->m_o10 = 0;
            BSTArrayBase_ctor(&pElem->m_o18);
            pElem->m_o20 = *arg4;
            BSFixedString_ctor(&pElem->m_o28, arg3);
            pElem->m_o30 = arg2;
        }
    }
    return idx;
}
}   // namespace f4m_14019e3e0

// @f4 0x14019e490
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::Add<TESIdleForm const &,BSFixedString const &,BSFixedString const &,SubgraphIdentifier const &>   bstarray.inl:665
namespace f4m_14019e4a0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

struct BSTArrayAllocatorFunctor_14019e4a0 {
    void* m_o0;
    void* m_o8;
};

struct Elem_14019e4a0 {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
};

struct Array_14019e4a0 {
    uint64_t m_o0;
    Elem_14019e4a0* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18;
};

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, BSTArrayAllocatorFunctor_14019e4a0* pFunctor, uint32_t uSize, uint32_t uElemSize);
extern void BSFixedString_ctor(void* pDst, const void* pSrc);

uint32_t BSTArray_Add_2(Array_14019e4a0* pThis, uint64_t a2, const void* a3, const void* a4, const uint64_t* a5) {
    BSTArrayAllocatorFunctor_14019e4a0 functor;
    functor.m_o0 = &DAT_142c49db8;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o18, &functor, pThis->m_o10, 0x20);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_14019e4a0* pDst = &pThis->m_o8[idx];
        if (pDst) {
            pDst->m_o0 = *a5;
            BSFixedString_ctor(&pDst->m_o8, a3);
            BSFixedString_ctor(&pDst->m_o10, a4);
            pDst->m_o18 = a2;
        }
    }
    return idx;
}
}   // namespace f4m_14019e4a0

// @f4 0x14019e550
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::Add<IDLE_ANIM_ROOT *,unsigned int>   bstarray.inl:641
namespace f4m_14019e560 {
// Scrap-array allocator state: a spin lock, the current block and its capacity.
// src: RTTI vtable name
class BSScrapArrayAllocator {
public:
    BSSpinLock lock;
    void* data;
    uint32_t capacity;
};

// A BSTArray whose storage comes from the process-wide scrap allocator.
// src: RTTI vtable name
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase array;
};

struct Entry {
    void* ptr;
    uint32_t value;
};

// Append an entry to the scrap-backed array.
void BSTArray_Add_5(BSScrapArray* self, void* value, uint32_t number)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    uint32_t index = self->array.AddUninitialized(functor, self->capacity, sizeof(Entry));
    if (index == static_cast<uint32_t>(-1))
        return;

    uint64_t wideIndex = *(uint64_t*)(void*)&index & 0xFFFFFFFFull;
    Entry* data = static_cast<Entry*>(self->data);
    Entry* entry = &data[wideIndex];
    if (!entry)
        return;

    entry->ptr = value;
    entry->value = number;
}
}   // namespace f4m_14019e560

// @f4 0x14019e5c0
// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<TESObjectREFR const *>   bstarray.inl:629
namespace f4m_14019e5d0 {
// addr: 0x14019e5d0
// src: reasoned name

class BSScrapArrayAllocator;

struct ScrapArray_14019e5d0 {
    void* heap;
    const void** data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

struct Obj_14019e5d0 {
    char pad[0x50];
    char sub;
};

uint32_t BSTArray_Add_6(ScrapArray_14019e5d0* array, const Obj_14019e5d0* obj)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
        reinterpret_cast<BSScrapArrayAllocator*>(array));
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(const void*));
    if (index != 0xffffffff) {
        new (array->data + index) const void*(obj ? &obj->sub : 0);
    }
    return index;
}
}   // namespace f4m_14019e5d0

// @f4 0x14019e640
// AddUnique<SubgraphIdentifier,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_14019e650 {
class ScrapHeap;

struct BSScrapArrayOfPointers_14019e650 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_14019e650::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_14019e650

// @f4 0x14019e6f0
// AddUnique<BSFixedString,BSTObjectArenaScrapAlloc,32>   bstarrayalg.h:364
namespace f4m_14019e700 {
void BSFixedString_ctor(void* dest, const void* source); // copies a name string

// src: reasoned (a name table)
struct NameTable_14019e700
{
    int32_t AddUnique_2(const void* name);
    int32_t Find_f(const void* name, uint32_t* hint);
    void*   BSTObjectArena_Reserve(); // adds an empty slot

    uint8_t unk00[0x38];
    int32_t count; // 0x38
};

// The index of the name, adding it when it is missing.
int32_t NameTable_14019e700::AddUnique_2(const void* name)
{
    uint32_t hint;
    int32_t index = Find_f(name, &hint);
    if (index == -1)
    {
        index = count;
        void* slot = BSTObjectArena_Reserve();
        if (slot)
            BSFixedString_ctor(slot, name);
    }
    return index;
}
}   // namespace f4m_14019e700

// @f4 0x14019e750
// AllocateSufficient<BGSBehaviorRootData,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_14019e760 {
struct ScrapHeap;

struct ScrapArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct ScrapAllocatorView {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

extern const void* const DAT_142c49db8[];
bool BSTArrayBase_SetAllocSize(uint32_t* size, ScrapAllocatorView* allocator,
                   uint32_t capacity, uint32_t requested, uint32_t elementSize);

void AllocateSufficient_f(ScrapArray* array, uint32_t additional)
{
    const uint32_t elementSize = 32;
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        ScrapAllocatorView allocator = { DAT_142c49db8, array };
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, elementSize);
    }
}
}   // namespace f4m_14019e760

// @f4 0x14019e790
// AllocateSufficient<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>   bstarrayalg.h:162
#pragma push_macro("F4_SCRAP_ARRAY_RESERVE_TYPES")
namespace f4m_14019e7a0 {
#ifndef F4_SCRAP_ARRAY_RESERVE_TYPES
#define F4_SCRAP_ARRAY_RESERVE_TYPES
namespace RE {
struct ScrapHeap;

struct ScrapAllocatorFunctor {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

struct BSTArrayBase {
    uint32_t size;
    bool BSTArrayBase_SetAllocSize(ScrapAllocatorFunctor& allocator, uint32_t capacity,
                       uint32_t requested, uint32_t elementSize);
};

struct ScrapArrayStorage {
    BSScrapArrayAllocator allocator;
    BSTArrayBase elements;
};
}
#endif

extern const void* const DAT_142c49db8[];

extern "C" void AllocateSufficient_2(RE::ScrapArrayStorage& array, uint32_t additional)
{
    const uint32_t requested = array.elements.size + additional;
    if (requested > array.allocator.capacity) {
        RE::ScrapAllocatorFunctor allocator = { DAT_142c49db8, &array.allocator };
        array.elements.BSTArrayBase_SetAllocSize(allocator, array.allocator.capacity, requested, 32);
    }
}
}   // namespace f4m_14019e7a0
#pragma pop_macro("F4_SCRAP_ARRAY_RESERVE_TYPES")

// @f4 0x14019e7d0
// AllocateSufficient<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_14019e7e0 {
// addr: 0x14019e7e0
// src: reasoned name

class BSScrapArrayAllocator;

extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct Array_14019e7e0 {
    uint64_t f0;
    uint64_t f8;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;

    void AllocateSufficient_3(uint32_t n);
};

void Array_14019e7e0::AllocateSufficient_3(uint32_t n)
{
    if (base.size + n > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)this);
        BSTArrayBase_SetAllocSize(&base, functor, capacity, base.size + n, 0x28);
    }
}
}   // namespace f4m_14019e7e0

// @f4 0x14019e810
// AllocateSufficient<InteractionUtils::InteractionData,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_14019e820 {
// addr: 0x14019e820
// src: reasoned name

class BSScrapArrayAllocator;

extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct Array_14019e820 {
    uint64_t f0;
    uint64_t f8;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;

    void AllocateSufficient_4(uint32_t n);
};

void Array_14019e820::AllocateSufficient_4(uint32_t n)
{
    if (base.size + n > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)this);
        BSTArrayBase_SetAllocSize(&base, functor, capacity, base.size + n, 0x38);
    }
}
}   // namespace f4m_14019e820

// @f4 0x14019e8b0
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::ConstructItems<InteractionUtils::EntryPoint const &>   bstarray.inl:1352
namespace f4m_14019e8c0 {
// src: PC_PDB_2019 0x14019e8c0
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::ConstructItems<InteractionUtils::EntryPoint const&>
// (Shared/misc/BGSInteractionUtils.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESIdleForm;

struct SubgraphIdentifier {
    unsigned __int64 uiId;
};

namespace InteractionUtils {
struct EntryPoint {
    NiPoint3 Position;
    const TESIdleForm* pIdle;
    SubgraphIdentifier SubGraphID;
    float fRotation;
    float fLeftFootAnimTime;
    float fRightFootAnimTime;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::ConstructItems<const InteractionUtils::EntryPoint&>(unsigned int, unsigned int, const InteractionUtils::EntryPoint&);
}   // namespace f4m_14019e8c0

// @f4 0x14019eaa0
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::ConstructItems<SubgraphIdentifier const &,BSTSmallArray<BGSKeyword const *,1> const &,unsigned int>   bstarray.inl:1380
namespace f4m_14019eab0 {
struct Item_14019eab0
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    void* boundPointer;          
    uint32_t boundValue;         
    uint32_t unk2c;              
};

struct Owner_14019eab0
{
    uint64_t unk00;              
    Item_14019eab0* items;       
};

void BSTArray_ctor(Item_14019eab0* item, void* context);

void BSTArray_ConstructItems(Owner_14019eab0* owner, uint32_t index, uint32_t count, void** source, void* context, uint32_t value)
{
    uint64_t wideIndex = index;
    Item_14019eab0* item = &owner->items[wideIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
        {
            BSTArray_ctor(item, context);
            void* pointer = *source;
            item->boundValue = value;
            item->boundPointer = pointer;
        }
        ++item;
    }
}
}   // namespace f4m_14019eab0

// @f4 0x14019ebc0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::ConstructItems<BSFixedString const &,BSFixedString const &,SubgraphIdentifier const &,bool const >   bstarray.inl:1394
namespace f4m_14019ebd0 {
void BGSBehaviorRootData_ctor(void* item, void* a2, void* a3, void* a4, uint8_t flag);

struct Item_14019ebd0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner_14019ebd0
{
    void* unk00;
    Item_14019ebd0* items;
};

void BSTArray_ConstructItems_2(Owner_14019ebd0* owner, uint32_t index, uint32_t count, void* a4, void* a5, void* a6, uint8_t flag)
{
    Item_14019ebd0* item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            BGSBehaviorRootData_ctor(item, a4, a5, a6, flag);
        ++item;
    }
}
}   // namespace f4m_14019ebd0

// @f4 0x14019ec50
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::ConstructItems<BSFixedString const &,BSFixedString const &,SubgraphIdentifier const &,bool>   bstarray.inl:1394
namespace f4m_14019ec60 {
void BGSBehaviorRootData_ctor(void* item, void* a2, void* a3, void* a4, uint8_t flag);

struct Item
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner
{
    void* unk00;
    Item* items;
};

void BSTArray_ConstructItems_3(Owner* owner, uint32_t index, uint32_t count, void* a4, void* a5, void* a6, uint8_t flag)
{
    Item* item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            BGSBehaviorRootData_ctor(item, a4, a5, a6, flag);
        ++item;
    }
}
}   // namespace f4m_14019ec60

// @f4 0x14019ece0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::ConstructItems<BSFixedString const &,BSFixedString const &,SubgraphIdentifier,bool const >   bstarray.inl:1394
namespace f4m_14019ecf0 {
class ScrapHeap;
class BSFixedString { const void* entry; };
struct SubgraphIdentifier { size_t identifier; };
struct BGSBehaviorRootData;
extern void BGSBehaviorRootData_ctor(BGSBehaviorRootData*, const BSFixedString&, const BSFixedString&,
                          const SubgraphIdentifier&, bool) throw();

struct BGSBehaviorRootData {
    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    SubgraphIdentifier identifier;
    bool firstPerson;

    BGSBehaviorRootData(const BSFixedString& root, const BSFixedString& filename,
                        const SubgraphIdentifier& id, bool first) {
        BGSBehaviorRootData_ctor(this, root, filename, id, first);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3);
};

template<> template<>
// src: PC_PDB_2019 0x14019ecf0
void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::ConstructItems<
    const BSFixedString&, const BSFixedString&, SubgraphIdentifier, const bool>(
    unsigned aiStartIndex, unsigned aiCount, const BSFixedString& aP0,
    const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3)
{
    BGSBehaviorRootData* next = static_cast<BGSBehaviorRootData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BGSBehaviorRootData(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_14019ecf0

// @f4 0x14019ed70
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::ConstructItems<TESIdleForm const &,BSFixedString const &,SubgraphIdentifier const &>   bstarray.inl:1380
namespace f4m_14019ed80 {
struct ScrapHeap;
struct RecordValue;
struct RecordContext;

struct FixedString
{
    const char* text;

    FixedString* BSFixedString_ctor(const FixedString* source);
};

struct ScrapAllocator
{
    ScrapHeap* heap;
    void* buffer;
    uint32_t capacity;
};

struct ScratchArray
{
    ScrapAllocator allocator;
    uint32_t count;

    void Initialize()
    {
        allocator.heap = 0;
        allocator.buffer = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&count);
    }

    static void BSTArrayBase_ctor(uint32_t* count);
};

struct ScratchRecord
{
    ScratchArray contents;
    RecordValue* value;
    FixedString name;
    RecordContext* context;

    void Initialize(RecordContext* owner, const FixedString& label, RecordValue* const& data)
    {
        contents.Initialize();
        value = data;
        name.BSFixedString_ctor(&label);
        context = owner;
    }
};

struct ScratchRecords
{
    ScrapHeap* heap;
    ScratchRecord* entries;
};

void BSTArray_ConstructItems_4(ScratchRecords* records, uint32_t first, uint32_t count,
                   RecordContext* context, const FixedString& name, RecordValue* const& value)
{

    ScratchRecord* record = records->entries + first;
    for (uint32_t index = 0; index < count; ++index, ++record)
    {
        if (record)
            record->Initialize(context, name, value);
    }
}
}   // namespace f4m_14019ed80

// @f4 0x14019ef10
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::CopyTo<TESIdleForm const *,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_14019ef20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14019ef20Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14019ef20Functor {
    const void* const* vtable;
    Unknown14019ef20Allocator* allocator;
};

class Unknown14019ef20Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown14019ef20Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_SetSize(Unknown14019ef20Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown14019ef20Iterator {
public:
    explicit Unknown14019ef20Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14019ef20Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14019ef20Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown14019ef20Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown14019ef20Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown14019ef20Iterator<void*>(first);
    }
    Unknown14019ef20Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown14019ef20Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown14019ef20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown14019ef20Array& other) const;

    Unknown14019ef20Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown14019ef20Array::CopyTo(Unknown14019ef20Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        BSTArray_SetSize(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown14019ef20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_14019ef20

// @f4 0x14019f090
// Find<CollectQualifyingSubgraphsHelperData,bool __cdecl(CollectQualifyingSubgraphsHelperData const &,BSTSmallArray<BGSKeyword const *,1> const &),BSScrapArrayAllocator,BSTSmallArray<BGSKeyword const *,   bstarrayalg.h:197
namespace f4m_14019f0a0 {
struct SearchEntry
{
    void* subject;
    void* owner;
    void* payload;
    void* context;
    uint64_t identifier;
    uint64_t flags;
};

struct SearchCollection
{
    const void* vtable;
    SearchEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

typedef bool (*EntryPredicate)(SearchEntry* entry, void* context);

uint32_t Find_2(SearchCollection* collection, void* context,
                       uint32_t startIndex, EntryPredicate predicate)
{
    const uint32_t count = collection->count;
    const uint32_t invalidIndex = static_cast<uint32_t>(-1);
    uint32_t found = invalidIndex;
    for (uint32_t index = startIndex; index < count && found == invalidIndex; ++index)
    {
        if (predicate(&collection->entries[index], context))
        {
            found = index;
        }
    }
    return found;
}
}   // namespace f4m_14019f0a0

// @f4 0x14019f100
// Find<SubgraphIdentifier,ArrayEqualFunctor<SubgraphIdentifier,SubgraphIdentifier>,BSScrapArrayAllocator,SubgraphIdentifier>   bstarrayalg.h:197
namespace f4m_14019f110 {
int32_t Find_3(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_14019f110

// @f4 0x14019f150
// Find<SubgraphIdentifier,BSScrapArrayAllocator,SubgraphIdentifier>   bstarrayalg.h:220
namespace f4m_14019f160 {
struct PointerArray
{
    const void* allocatorDispatch;
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_4(void* const& value) const;
};

int32_t PointerArray::Find_4(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex;
}
}   // namespace f4m_14019f160

// @f4 0x14019f1a0
// Find<BSFixedString,ArrayEqualFunctor<BSFixedString,BSFixedString>,BSTObjectArenaScrapAlloc,BSFixedString,32>   bstarrayalg.h:226
namespace f4m_14019f1b0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock14019f1b0 {
    void* items[32];
    PointerBlock14019f1b0* next;
};

struct SegmentIterator14019f1b0 {
    void** current;
    PointerBlock14019f1b0* block;

    SegmentIterator14019f1b0(void** position, PointerBlock14019f1b0* owner) : current(position), block(owner) {}
    SegmentIterator14019f1b0(const SegmentIterator14019f1b0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray14019f1b0 {
    void* unk00;
    PointerBlock14019f1b0* readBlock;
    void* unk10;
    PointerBlock14019f1b0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock14019f1b0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator14019f1b0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator14019f1b0(Normalize(writeCursor), 0)
                                         : SegmentIterator14019f1b0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_14019f1b0(SegmentedPointerArray14019f1b0* array, void* const* value)
{
    int index = 0;
    SegmentIterator14019f1b0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock14019f1b0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_14019f1b0

// @f4 0x14019f280
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::ForEach<<lambda_13c96be840036f936cf79dcb807c7859> >   bstarray.h:700
namespace f4m_14019f290 {
struct Entry_14019f290
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

struct Visitor_14019f290
{
    void* a;
    void* b;
    void* c;
};

struct EntryList_14019f290
{
    void* unknown00;            // 0x00
    Entry_14019f290* data;      // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    Entry_14019f290* begin() { return size == 0 ? 0 : data; }
    Entry_14019f290* end() { return size == 0 ? 0 : data + size; }
};

void BSTArray_Add_2(void* a, void* b, uint64_t* field08, void* c, uint64_t* field10);

int BSTArray_ForEach(EntryList_14019f290* list, Visitor_14019f290* visitor)
{
    Entry_14019f290* it = list->begin();
    Entry_14019f290* last = list->end();
    for (; it != last; ++it)
        BSTArray_Add_2(visitor->a, visitor->b, &it->field08, visitor->c, &it->field10);
    return 1;
}
}   // namespace f4m_14019f290

// @f4 0x14019f300
// TESFurniture::ForEachEnabledMarker<`anonymous namespace'::CollectMarkerDataFunctor>   tesfurniture.h:283
namespace f4m_14019f310 {
extern uint32_t CollectMarkerDataFunctor_op_call(uint64_t, uint32_t, uint64_t);
extern uint32_t TESFurniture_GetMarkerEnabled(uint64_t, uint32_t);

void TESFurniture_ForEachEnabledMarker(int64_t argument1,uint64_t argument2)
{
  char value1;
  uint32_t value2 = 1;
  uint32_t value3 = 0;

  do {
    if (value3 >= *(uint32_t *)(argument1 + 0x198)) {
      return;
    }
    value1 = TESFurniture_GetMarkerEnabled((uint64_t)(argument1), (uint32_t)(value3));
    if (value1 != '\0') {
      value2 = CollectMarkerDataFunctor_op_call((uint64_t)(argument2), (uint32_t)(value3), (uint64_t)((uint64_t)value3 * 0x20 + *(int64_t *)(argument1 + 0x188)));
    }
    value3 = value3 + 1;
  } while (value2 == 1);
  return;
}
}   // namespace f4m_14019f310

// @f4 0x14019f850
// BSScrapArray<TESIdleForm const *>::BSScrapArray<TESIdleForm const *>   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019f860 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_2(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14019f860
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019f8c0
// BSScrapArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int> >::BSScrapArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int> >   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019f8d0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_3(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14019f8d0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019f930
// BSScrapArray<BGSBehaviorRootData>::BSScrapArray<BGSBehaviorRootData>   bsscraparray.inl:35
namespace f4m_14019f940 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* BSScrapArray_ctor_4(RecordScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, capacity, 0x20);
    return array;
}
}   // namespace f4m_14019f940

// @f4 0x14019f9a0
// BSScrapArray<CollectQualifyingIdlesHelperData>::BSScrapArray<CollectQualifyingIdlesHelperData>   bsscraparray.inl:35
namespace f4m_14019f9b0 {
// BSScrapArray_ctor_5: sets up an empty scrap array of 32-byte entries and reserves room for
// a_capacity of them. Returns the array.

class BSTArrayBase
{
public:
    class IAllocatorFunctor
    {
    public:
        virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);
    };

    unsigned int size;
};

class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;
    unsigned int capacity;
};

template <class Allocator>
class BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
{
public:
    BSTArrayAllocatorFunctor(Allocator* a_allocator) : allocator(a_allocator) {}

    virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);

    Allocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor, unsigned int a_capacity,
                   unsigned int a_valueSize);

struct Entry32
{
    unsigned char pad00[0x20];
};

struct ScrapEntry32Array
{
    ScrapEntry32Array* BSScrapArray_ctor_5(unsigned int a_capacity);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapEntry32Array* ScrapEntry32Array::BSScrapArray_ctor_5(unsigned int a_capacity)
{
    allocator.allocator = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, &functor, a_capacity, sizeof(Entry32));
    return this;
}
}   // namespace f4m_14019f9b0

// @f4 0x14019fa10
// BSScrapArray<CollectQualifyingSubgraphsHelperData>::BSScrapArray<CollectQualifyingSubgraphsHelperData>   bsscraparray.inl:23
namespace f4m_14019fa20 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fa20 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fa20* BSScrapArray_ctor_6();
};

extern void BSTArrayBase_ctor(void*);

Cls14019fa20* Cls14019fa20::BSScrapArray_ctor_6()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14019fa20

// @f4 0x14019fa40
// BSScrapArray<InteractionUtils::EntryPoint>::BSScrapArray<InteractionUtils::EntryPoint>   bsscraparray.inl:23
namespace f4m_14019fa50 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fa50 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fa50* BSScrapArray_ctor_7();
};

extern void BSTArrayBase_ctor(void*);

Cls14019fa50* Cls14019fa50::BSScrapArray_ctor_7()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14019fa50

// @f4 0x14019fa70
// BSScrapArray<InteractionUtils::InteractionData>::BSScrapArray<InteractionUtils::InteractionData>   bsscraparray.inl:35
namespace f4m_14019fa80 {
struct ScrapHeap;

class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void* storage;
    uint32_t capacity;
};

struct BSTArrayCount
{
    uint32_t count;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor
{
    virtual bool Reserve(uint32_t count, uint32_t elementSize);
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* heap) : allocator(heap) {}
};

struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayCount count;
    ScrapArray* BSScrapArray_ctor_8(uint32_t capacity);
};

void BSTArrayBase_ctor(BSTArrayCount* count);
bool BSTArrayBase_InitialReserve(BSTArrayCount* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

ScrapArray* ScrapArray::BSScrapArray_ctor_8(uint32_t capacity)
{
    heap = 0;
    storage = 0;
    this->capacity = 0;
    BSTArrayBase_ctor(&count);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> reserve(this);
    const uint32_t elementSize = 56;
    BSTArrayBase_InitialReserve(&count, &reserve, capacity, elementSize);
    return this;
}
}   // namespace f4m_14019fa80

// @f4 0x14019fae0
// BSScrapArray<InteractionUtils::MarkerData>::BSScrapArray<InteractionUtils::MarkerData>   bsscraparray.inl:23
namespace f4m_14019faf0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019faf0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019faf0* BSScrapArray_ctor_9();
};

extern void BSTArrayBase_ctor(void*);

Cls14019faf0* Cls14019faf0::BSScrapArray_ctor_9()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14019faf0

// @f4 0x14019fb10
// BSScrapArray<AnimationSystemUtils::UtilsClipData>::BSScrapArray<AnimationSystemUtils::UtilsClipData>   bsscraparray.inl:23
namespace f4m_14019fb20 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fb20 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fb20* BSScrapArray_ctor_10();
};

extern void BSTArrayBase_ctor(void*);

Cls14019fb20* Cls14019fb20::BSScrapArray_ctor_10()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14019fb20

// @f4 0x14019fb40
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::BSTArray<TESIdleForm const *,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fb50 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_2(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14019fb50
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fbb0
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fbc0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_3(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14019fbc0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fc20
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fc30 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_4(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 32);
    return storage;
}
}   // namespace f4m_14019fc30
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fc90
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14019fca0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_5(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 32);
    return storage;
}
}   // namespace f4m_14019fca0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fd00
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14019fd10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fd10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fd10* BSTArray_ctor_6();
};

extern void BSTArrayBase_ctor(void*);

Cls14019fd10* Cls14019fd10::BSTArray_ctor_6()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14019fd10

// @f4 0x14019fd30
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14019fd40 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fd40 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fd40* BSTArray_ctor_7();
};

extern void BSTArrayBase_ctor(void*);

Cls14019fd40* Cls14019fd40::BSTArray_ctor_7()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14019fd40

// @f4 0x14019fd60
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14019fd70 {
void BSTArrayBase_ctor(void* base);
bool BSTArrayBase_InitialReserve(void* base, void* functor, uint32_t count, uint32_t elemSize);

class BSScrapArrayAllocator {  // src: RTTI
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    void Init() {
        allocator = nullptr;
        data = nullptr;
        capacity = 0;
    }
};

struct BSTArrayBase {  // src: RTTI
    struct IAllocatorFunctor {  // src: RTTI
        virtual bool Allocate(uint32_t count, uint32_t elemSize) = 0;
    };

    uint32_t size;

    void Init() {
        BSTArrayBase_ctor(this);
    }
};

template <typename Allocator>
struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor {  // src: RTTI
    Allocator* allocator;

    BSTArrayAllocatorFunctor(Allocator* alloc) : allocator(alloc) {}

    virtual bool Allocate(uint32_t, uint32_t) {
        return false;
    }
};

struct Entry56 {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct ScrapArray56 : BSScrapArrayAllocator, BSTArrayBase {  // src: reasoned
    ScrapArray56* BSTArray_ctor_8(uint32_t count);  // src: reasoned
};

ScrapArray56* ScrapArray56::BSTArray_ctor_8(uint32_t count) {
    BSScrapArrayAllocator::Init();
    BSTArrayBase::Init();
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(this), &functor, count, sizeof(Entry56));
    return this;
}
}   // namespace f4m_14019fd70

// @f4 0x14019fdd0
// BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>::BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14019fde0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fde0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fde0* BSTArray_ctor_9();
};

extern void BSTArrayBase_ctor(void*);

Cls14019fde0* Cls14019fde0::BSTArray_ctor_9()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14019fde0

// @f4 0x14019fe00
// BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>::BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14019fe10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14019fe10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14019fe10* BSTArray_ctor_10();
};

extern void BSTArrayBase_ctor(void*);

Cls14019fe10* Cls14019fe10::BSTArray_ctor_10()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14019fe10

// @f4 0x14019ffc0
// `anonymous namespace'::CollectMarkerDataFunctor::CollectMarkerDataFunctor   bgsinteractionutils.cpp:678
namespace f4m_14019ffd0 {
struct Target {
    uint8_t pad0[0xe0];
    void* handle;
};

struct Info {
    void* a;
    Target* target;
    void* c;
    uint32_t d;
    uint8_t pad1c[0x4];
    void* e;
    uint8_t flag28;
    uint8_t flag29;
    uint8_t flag2a;
};

extern "C" bool TESObjectREFR_IsFurniture(Target* t);
extern "C" bool TESFurniture_IsFirstOnly(Target* t);

Info* CollectMarkerDataFunctor_ctor(Info* self, void* a, void* c, uint32_t d, uint8_t f1, uint8_t f2, uint8_t f3, Target* target, void* e)
{
    self->e = e;
    self->a = a;
    self->flag29 = f3;
    self->target = target;
    self->c = c;
    self->d = d;
    self->flag28 = 0;
    self->flag2a = f1;
    void* handle = TESObjectREFR_IsFurniture(target) ? target->handle : 0;
    if (f2 && handle && TESFurniture_IsFirstOnly(target))
    {
        self->flag28 = 1;
        return self;
    }
    self->flag28 = 0;
    return self;
}
}   // namespace f4m_14019ffd0

// @f4 0x1401a0060
// CollectQualifyingIdlesHelperData::CollectQualifyingIdlesHelperData   bgsinteractionutils.cpp:71
namespace f4m_1401a0070 {
// src: reasoned name -- constructs an object holding one raw value slot and two
// intrusive pointer slots, copying the latter from the supplied sources.
extern "C" void* BSFixedString_ctor(void** destination, void* const* source);

struct SlotObject {
    void* value;        // +0x00
    void* firstRef;     // +0x08
    void* secondRef;    // +0x10
    void* tag;          // +0x18
};

extern "C" SlotObject* CollectQualifyingIdlesHelperData_ctor(SlotObject* self, void* tag,
                                     void* const* firstSource,
                                     void* const* secondSource,
                                     void* const* valueSource)
{
    void* value = *valueSource;
    self->value = value;
    BSFixedString_ctor(&self->firstRef, firstSource);
    BSFixedString_ctor(&self->secondRef, secondSource);
    self->tag = tag;
    return self;
}
}   // namespace f4m_1401a0070

// @f4 0x1401a00c0
// `anonymous namespace'::CollectQualifyingSubgraphsFunctor::CollectQualifyingSubgraphsFunctor   bgsinteractionutils.cpp:128
namespace f4m_1401a00d0 {
class BSScrapArrayAllocator;  // src: RTTI (class key)
void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

extern const void* const DAT_142c5c8b8[];

// An array of pointers taken from a scrap heap.
struct PointerScrapArray_1401a00d0
{
    void* heap;         // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
    BSTArrayBase base;  // 0x18
};

// Asks a visitor to fill the functor's list.
class Visitor_1401a00d0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(PointerScrapArray_1401a00d0* list, uint32_t flags);
};

// Gathers entries into a scrap array while its owner walks them.
struct Collector_1401a00d0
{
    const void* dispatch;                   // 0x00
    Visitor_1401a00d0* owner;               // 0x08
    PointerScrapArray_1401a00d0 entries;    // 0x10
    void* unk30;                            // 0x30
    void* unk38;                            // 0x38
    PointerScrapArray_1401a00d0 extra;      // 0x40
    uint32_t unk60;                         // 0x60
    uint8_t unk64;                          // 0x64
};

Collector_1401a00d0* CollectQualifyingSubgraphsFunctor_ctor(Collector_1401a00d0* collector, Visitor_1401a00d0* owner, void* first, void* second)
{
    PointerScrapArray_1401a00d0* entries = &collector->entries;
    collector->owner = owner;
    collector->dispatch = DAT_142c5c8b8;
    entries->heap = nullptr;
    entries->data = nullptr;
    entries->capacity = 0;
    BSTArrayBase_ctor(&entries->base.size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(entries));
    BSTArrayBase_InitialReserve(&entries->base.size, &functor, 0x20, 8);
    collector->unk30 = first;
    collector->unk38 = second;
    PointerScrapArray_1401a00d0* extra = &collector->extra;
    extra->heap = nullptr;
    extra->data = nullptr;
    extra->capacity = 0;
    BSTArrayBase_ctor(&extra->base.size);
    collector->unk60 = 0;
    collector->unk64 = 0;
    if (collector->owner)
        collector->owner->unk10(entries, 0);
    return collector;
}
}   // namespace f4m_1401a00d0

// @f4 0x1401a0190
// CollectQualifyingSubgraphsHelperData::CollectQualifyingSubgraphsHelperData   bgsinteractionutils.cpp:59
namespace f4m_1401a01a0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
	unsigned int u28;
};

void BSTArray_ctor(Object*, unsigned __int64);

Object* CollectQualifyingSubgraphsHelperData_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	BSTArray_ctor(apThis, auiArg2);
	unsigned __int64 v0 = apArg1->u0;
	apThis->u28 = (unsigned int)auiArg3;
	apThis->u20 = v0;
	return apThis;
}
}   // namespace f4m_1401a01a0

// @f4 0x1401a0210
// InteractionUtils::EntryPoint::EntryPoint
namespace f4m_1401a0220 {
// Shared string body: the constructor points this at the interned text.
struct InternedText
{
    void* data;   // +0x00
};

// Object whose name is the shared text at +0x18.
struct NamedTextOwner
{
    void*        unk00;   // +0x00
    void*        unk08;   // +0x08
    void*        unk10;   // +0x10
    InternedText name;    // +0x18
};

void SubgraphIdentifier_ctor(InternedText* text, const char* source);

// Names the object with the given text and hands it back.
NamedTextOwner* InteractionUtils_EntryPoint_ctor(NamedTextOwner* self, const char* name)
{
    SubgraphIdentifier_ctor(&self->name, name);
    return self;
}
}   // namespace f4m_1401a0220

// @f4 0x1401a0270
// InteractionUtils::MarkerData::MarkerData
namespace f4m_1401a0280 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	Member20_Object k20;
};

void BSTArrayBase_ctor(void*);

Object* InteractionUtils_MarkerData_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSTArrayBase_ctor(&apThis->k20);
	return apThis;
}
}   // namespace f4m_1401a0280

// @f4 0x1401a03f0
// BSScrapArray<TESIdleForm const *>::~BSScrapArray<TESIdleForm const *>
namespace f4m_1401a0400 {
struct TESIdleForm;  // TESIdleForm
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESIdleForm*, BSScrapArrayAllocator>
struct TESIdleFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESIdleFormPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1401a0400

// @f4 0x1401a0420
// BSScrapArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int> >::~BSScrapArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int> >
namespace f4m_1401a0430 {
struct BSTTupleIDLE_ANIM_ROOTUint;  // BSTTuple<IDLE_ANIM_ROOT*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<IDLE_ANIM_ROOT*,uint>, BSScrapArrayAllocator>
struct BSTTupleIDLE_ANIM_ROOTUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleIDLE_ANIM_ROOTUintArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1401a0430

// @f4 0x1401a0480
// BSScrapArray<InteractionUtils::EntryPoint>::~BSScrapArray<InteractionUtils::EntryPoint>
namespace f4m_1401a0490 {
struct InteractionUtils_EntryPoint;  // InteractionUtils::EntryPoint
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>
struct InteractionUtils_EntryPointArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_3();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void InteractionUtils_EntryPointArrayScrap::BSScrapArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1401a0490

// @f4 0x1401a04b0
// BSScrapArray<InteractionUtils::InteractionData>::~BSScrapArray<InteractionUtils::InteractionData>
namespace f4m_1401a04c0 {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

void BSTArray_Clear(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);

void BSScrapArray_dtor_4(Object* object)
{
    BSTArray_Clear(object, true);
    BSTArrayBase_dtor(&object->unknown018);
}
}   // namespace f4m_1401a04c0

// @f4 0x1401a04e0
// BSScrapArray<AnimationSystemUtils::UtilsClipData>::~BSScrapArray<AnimationSystemUtils::UtilsClipData>
namespace f4m_1401a04f0 {
extern void AnimationSystemUtils_UtilsClipData_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_dtor_5(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                AnimationSystemUtils_UtilsClipData_dtor(data);
                data += 0x20;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_1401a04f0

// @f4 0x1401a0540
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::~BSTArray<TESIdleForm const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a0550 {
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

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1401a0550

// @f4 0x1401a0570
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a0580 {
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
}   // namespace f4m_1401a0580

// @f4 0x1401a05a0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::~BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a05b0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Element_1401a05b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Array_1401a05b0 {
    uint64_t unk00;
    Element_1401a05b0* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" void BSTArray_dtor_4(Array_1401a05b0* self)
{
    Element_1401a05b0* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1401a05b0* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(p) + 8);
                BSFixedString_dtor(p);
                ++p;
            }
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
}
}   // namespace f4m_1401a05b0

// @f4 0x1401a0610
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::~BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a0620 {
void BSTArrayBase_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);
void BSFixedString_dtor(uint64_t);

void BSTArray_dtor_5(int64_t arg1)
{
  int64_t value1;
  uint64_t value2;
  
  if (*(int64_t *)(arg1 + 8) != 0) {
    if (*(uint32_t *)(arg1 + 0x18) != 0) {
      value1 = *(int64_t *)(arg1 + 8) + 8;
      value2 = (uint64_t)*(uint32_t *)(arg1 + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(arg1));
    *(uint32_t *)(arg1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(arg1 + 0x18));
  return;
}
}   // namespace f4m_1401a0620

// @f4 0x1401a0690
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::~BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a06a0 {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_dtor(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + 8) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 0x18) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 0x18));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_1401a06a0

// @f4 0x1401a0710
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::~BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a0720 {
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

    void BSTArray_dtor_6();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_6()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1401a0720

// @f4 0x1401a0740
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::~BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a0750 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_7(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_1401a0750

// @f4 0x1401a0760
// BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>::~BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a0770 {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_dtor_8(int64_t argument1)
{
  uint32_t *value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = (uint32_t *)(*(int64_t *)(argument1 + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + -4) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1 + -6));
          *value1 = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1));
        value1 = value1 + 10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_1401a0770

// @f4 0x1401a07e0
// BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>::~BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401a07f0 {
// One 32-byte element of the array; its destructor is not named yet.
struct Element1401a07f0 {
    void* first;
    void* second;
    uint64_t unk10;
    uint64_t unk18;
};

// The allocator in front of the array: an owning heap, the element block and its capacity.
struct ScrapAllocator1401a07f0 {
    void* heap;
    Element1401a07f0* data;
    uint32_t capacity;
};

struct Array1401a07f0 {
    ScrapAllocator1401a07f0 allocator;
    BSTArrayBase base;
};

void AnimationSystemUtils_UtilsClipData_dtor(Element1401a07f0* element);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator1401a07f0* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// Destroys every element, frees the block and tears down the array base.
void BSTArray_dtor_9(Array1401a07f0* array)
{
    Element1401a07f0* element = array->allocator.data;
    if (element) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            AnimationSystemUtils_UtilsClipData_dtor(&element[i]);
        }
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_1401a07f0

// @f4 0x1401a0900
// BGSBehaviorRootData::~BGSBehaviorRootData
namespace f4m_1401a0910 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BGSBehaviorRootData_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_1401a0910

// @f4 0x1401a0920
// CollectQualifyingIdlesHelperData::~CollectQualifyingIdlesHelperData
namespace f4m_1401a0930 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};
void BSFixedString_dtor(void*);

// Releases both held references, the second one in tail position.
void CollectQualifyingIdlesHelperData_dtor(RefSlotHolder* self)
{
    BSFixedString_dtor((void*)&self->second);
    return BSFixedString_dtor((void*)&self->first);
}
}   // namespace f4m_1401a0930

// @f4 0x1401a0940
// `anonymous namespace'::CollectQualifyingSubgraphsFunctor::~CollectQualifyingSubgraphsFunctor
namespace f4m_1401a0950 {
extern "C" void BSTArray_dtor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Obj_1401a0950 {
    uint8_t unk00[0x10];
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

extern "C" void CollectQualifyingSubgraphsFunctor_dtor(Obj_1401a0950* self)
{
    BSTArray_dtor(reinterpret_cast<uint8_t*>(self) + 0x40);
    if (self->unk18 != 0) {
        BSScrapArrayAllocator_Deallocate(&self->unk10);
        self->unk28 = 0;
    }
    BSTArrayBase_dtor(&self->unk28);
}
}   // namespace f4m_1401a0950

// @f4 0x1401a0980
// CollectQualifyingSubgraphsHelperData::~CollectQualifyingSubgraphsHelperData
namespace f4m_1401a0990 {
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

    void CollectQualifyingSubgraphsHelperData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::CollectQualifyingSubgraphsHelperData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1401a0990

// @f4 0x1401a09c0
// InteractionUtils::InteractionData::~InteractionData
namespace f4m_1401a09d0 {
// The scrap-heap block of a BSTArray.
struct ScrapArrayBlock {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A 32-byte element of the list.
struct NamedListEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct NamedEntryList {
    ScrapArrayBlock allocator;
    BSTArrayBase base;
    uint64_t unk20;
    void* name;
};

void BSFixedString_dtor(void* name);
void AnimationSystemUtils_UtilsClipData_dtor(NamedListEntry* entry);
void BSScrapArrayAllocator_Deallocate(ScrapArrayBlock* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: reasoned name (releases the name, destroys every 32-byte entry, then frees the array)
void NamedEntryList_Destroy(NamedEntryList* list)
{
    BSFixedString_dtor(&list->name);
    NamedListEntry* entry = (NamedListEntry*)list->allocator.data;
    if (entry) {
        if (list->base.size) {
            uint64_t remaining = list->base.size;
            do {
                AnimationSystemUtils_UtilsClipData_dtor(entry);
                ++entry;
            } while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(&list->allocator);
        list->base.size = 0;
    }
    BSTArrayBase_dtor(&list->base);
}
}   // namespace f4m_1401a09d0

// @f4 0x1401a0a30
// InteractionUtils::MarkerData::~MarkerData
namespace f4m_1401a0a40 {
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* param);
    void BSTArrayBase_dtor(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void InteractionUtils_MarkerData_dtor(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        BSScrapArrayAllocator_Deallocate(sub_obj);
        sub_obj->field_18 = 0;
    }

    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace f4m_1401a0a40

// @f4 0x1401a0a90
// hknpConvexShape::operator delete   hknpconvexshape.h:146
namespace f4m_1401a0aa0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1401a0aa0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1401a0aa0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpConvexShape_op_delete(uint64_t a2);
};

void Cls1401a0aa0::hknpConvexShape_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_1401a0aa0* tgt = *(DispatchTarget_1401a0aa0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1401a0aa0

// @f4 0x1401a0ae0
// hknpShape::operator delete   hknpshape.h:243
namespace f4m_1401a0af0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1401a0af0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1401a0af0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpShape_op_delete(uint64_t a2);
};

void Cls1401a0af0::hknpShape_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_1401a0af0* tgt = *(DispatchTarget_1401a0af0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1401a0af0

// @f4 0x1401a0b30
// hknpSphereShape::operator delete   hknpsphereshape.h:40
namespace f4m_1401a0b40 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1401a0b40 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1401a0b40 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpSphereShape_op_delete(uint64_t a2);
};

void Cls1401a0b40::hknpSphereShape_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_1401a0b40* tgt = *(DispatchTarget_1401a0b40**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1401a0b40

// @f4 0x1401a0ee0
// BGSBehaviorRootData::`scalar deleting destructor'
namespace f4m_1401a0ef0 {
struct MemoryManager;
struct Holder;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void BSFixedString_dtor(void* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

struct Holder
{
    void* vtable;
    uint64_t member;

    Holder* BGSBehaviorRootData_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: tears down the member and the object, frees the memory when bit 0 of flags is set.
Holder* Holder::BGSBehaviorRootData_scalar_deleting_destructor(uint32_t flags)
{
    BSFixedString_dtor(&member);
    BSFixedString_dtor(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace f4m_1401a0ef0

// @f4 0x1401a0f50
// CollectQualifyingIdlesHelperData::`scalar deleting destructor'
namespace f4m_1401a0f60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* CollectQualifyingIdlesHelperData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
    BSFixedString_dtor((char*)apArg1 + 8);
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
}   // namespace f4m_1401a0f60

// @f4 0x1401a0fc0
// CollectQualifyingSubgraphsHelperData::`scalar deleting destructor'
namespace f4m_1401a0fd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSScrapArrayAllocator_Deallocate(Object*, int);

Object* CollectQualifyingSubgraphsHelperData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        BSScrapArrayAllocator_Deallocate(apArg1, apArg2);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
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
}   // namespace f4m_1401a0fd0

// @f4 0x1401a1030
// InteractionCombatDataCollectFunctor::`scalar deleting destructor'
namespace f4m_1401a1040 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void IAnimationEventDataForEachFunctor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* InteractionCombatDataCollectFunctor_scalar_deleting_destructor(void* object, uint32_t flags)
{
    IAnimationEventDataForEachFunctor_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401a1040

// @f4 0x1401a1090
// InteractionUtils::InteractionData::`scalar deleting destructor'
namespace f4m_1401a10a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void InteractionUtils_InteractionData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* InteractionUtils_InteractionData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    InteractionUtils_InteractionData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401a10a0

// @f4 0x1401a10f0
// InteractionUtils::MarkerData::`scalar deleting destructor'
namespace f4m_1401a1100 {
// src: PC_PDB_2019 0x1401a1100
// Shared/misc/BGSInteractionUtils.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace InteractionUtils
{
    struct EntryPoint;

    struct MarkerData
    {
        unsigned int iMarkerId;
        BSScrapArray<EntryPoint> EntriesA;
    };
}

// InteractionUtils::MarkerData::`scalar deleting destructor'
void* InteractionUtils_MarkerData_scalar_deleting_destructor(InteractionUtils::MarkerData* p, unsigned int uiFlags)
{
    p->InteractionUtils::MarkerData::~MarkerData();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_1401a1100

// @f4 0x1401a1170
// AnimationSystemUtils::UtilsClipData::`scalar deleting destructor'
namespace f4m_1401a1180 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void AnimationSystemUtils_UtilsClipData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* AnimationSystemUtils_UtilsClipData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    AnimationSystemUtils_UtilsClipData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401a1180

// @f4 0x1401a11d0
// hknpConvexShape::`scalar deleting destructor'
namespace f4m_1401a11e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShape_dtor(void* self);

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

hkObj* target_1401a11e0(hkObj* self, uint32_t flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1401a11e0

// @f4 0x1401a1230
// hknpShape::`scalar deleting destructor'
namespace f4m_1401a1240 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShape_dtor(void* self);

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

hkObj* target_1401a1240(hkObj* self, uint32_t flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1401a1240

// @f4 0x1401a1290
// hknpSphereShape::`scalar deleting destructor'
namespace f4m_1401a12a0 {
// src: PC_PDB_2019 0x1401a12a0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern int hkMemoryRouter_s_memoryRouter;
extern void hknpShape_dtor(void* self);

class MemoryAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    MemoryAllocator* m_allocator;
};

class ShapeObject {
public:
    char m_pad[0xa];
    unsigned short m_memSizeAndFlags;
    char m_rest[0x34];
};

void* hknpSphereShape_scalar_deleting_destructor(ShapeObject* self, unsigned int flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        unsigned long long size = sizeof(ShapeObject);
        unsigned short stored = self->m_memSizeAndFlags;
        if (stored != 0xffff)
            size = stored;
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_allocator->Free(self, static_cast<unsigned int>(size));
    }
    return self;
}
}   // namespace f4m_1401a12a0

// @f4 0x1401a1300
// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1401a1310 {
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
uint32_t BSTArray_Add_7(ScrapPointerArray* array, void* const& value)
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
}   // namespace f4m_1401a1310

// @f4 0x1401a1360
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1401a1370 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_8(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1401a1370

// @f4 0x1401a13c0
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1401a13d0 {
struct HitRecord {
    __forceinline HitRecord(const HitRecord& rhs) : a(rhs.a), b(rhs.b), c(rhs.c), d(rhs.d), e(rhs.e), f(rhs.f), g(rhs.g), h(rhs.h) {}

    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint64_t d;
    uint64_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
};

struct HitRecordArray {
    uint32_t BSTArray_Add_9(const HitRecord* record);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of record and returns its index (or -1).
uint32_t HitRecordArray::BSTArray_Add_9(const HitRecord* record) {
    uint32_t cap = allocator.capacity;
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator), cap, sizeof(HitRecord));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<HitRecord*>(allocator.data)[index]) HitRecord(*record);
    }
    return index;
}
}   // namespace f4m_1401a13d0

// @f4 0x1401a1450
// BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>::Add   bstarray.inl:616
namespace f4m_1401a1460 {
// vftable of BSTArrayBase::IAllocatorFunctor (what the functor's destructor leaves behind).  src: RTTI
extern const void* const DAT_142c496c8[];

// BSTArrayBase constructor (not declared in BSTArray.h yet).
void BSTArrayBase_ctor(BSTArrayBase* array) throw();

// A 0x28-byte element: a key, then its own BSScrapArray.
struct Element1401a1460 {
    Element1401a1460()
    {
        list.heap = NULL;
        list.data = NULL;
        list.capacity = 0;
        BSTArrayBase_ctor(&listBase);
    }

    uint64_t key;                // 00
    BSScrapArrayAllocator list;  // 08
    BSTArrayBase listBase;       // 20
};

// A BSScrapArray of elements.
struct ElementArray1401a1460 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    uint32_t BSTArray_Add_10();
};

// emplace_back(): append a default-constructed element; returns its index, or -1.
uint32_t ElementArray1401a1460::BSTArray_Add_10()
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Element1401a1460));
    // The functor's destructor.
    *reinterpret_cast<const void* const**>(&functor) = DAT_142c496c8;
    if (index != 0xffffffff)
    {
        new (static_cast<Element1401a1460*>(allocator.data) + index) Element1401a1460;
    }
    return index;
}
}   // namespace f4m_1401a1460

// @f4 0x1401a14d0
// BSTArray<SubgraphIdentifier,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1401a14e0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_11(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1401a14e0

// @f4 0x1401a1530
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1540 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1401a1540

// @f4 0x1401a1570
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1580 {
struct BSTTupleIDLE_ANIM_ROOTUint;  // BSTTuple<IDLE_ANIM_ROOT*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<IDLE_ANIM_ROOT*,uint>, BSScrapArrayAllocator>
struct BSTTupleIDLE_ANIM_ROOTUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIDLE_ANIM_ROOTUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<IDLE_ANIM_ROOT*,uint>) */);
}
}   // namespace f4m_1401a1580

// @f4 0x1401a15b0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a15c0 {
struct BGSBehaviorRootData;  // BGSBehaviorRootData
class ScrapHeap;

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
struct BGSBehaviorRootDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSBehaviorRootDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BGSBehaviorRootData) */);
}
}   // namespace f4m_1401a15c0

// @f4 0x1401a15f0
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1600 {
struct CollectQualifyingIdlesHelperData;  // CollectQualifyingIdlesHelperData
class ScrapHeap;

// BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>
struct CollectQualifyingIdlesHelperDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CollectQualifyingIdlesHelperDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(CollectQualifyingIdlesHelperData) */);
}
}   // namespace f4m_1401a1600

// @f4 0x1401a1630
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1640 {
struct CollectQualifyingSubgraphsHelperData;  // CollectQualifyingSubgraphsHelperData
class ScrapHeap;

// BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>
struct CollectQualifyingSubgraphsHelperDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CollectQualifyingSubgraphsHelperDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(CollectQualifyingSubgraphsHelperData) */);
}
}   // namespace f4m_1401a1640

// @f4 0x1401a1670
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1680 {
struct InteractionUtils_EntryPoint;  // InteractionUtils::EntryPoint
class ScrapHeap;

// BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>
struct InteractionUtils_EntryPointArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_EntryPointArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(InteractionUtils::EntryPoint) */);
}
}   // namespace f4m_1401a1680

// @f4 0x1401a16b0
// BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a16c0 {
struct InteractionUtils_InteractionCombatData;  // InteractionUtils::InteractionCombatData
class ScrapHeap;

// BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>
struct InteractionUtils_InteractionCombatDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_InteractionCombatDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(InteractionUtils::InteractionCombatData) */);
}
}   // namespace f4m_1401a16c0

// @f4 0x1401a16f0
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1700 {
struct InteractionUtils_InteractionData;  // InteractionUtils::InteractionData
class ScrapHeap;

// BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>
struct InteractionUtils_InteractionDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_InteractionDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(InteractionUtils::InteractionData) */);
}
}   // namespace f4m_1401a1700

// @f4 0x1401a1730
// BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1740 {
struct InteractionUtils_MarkerData;  // InteractionUtils::MarkerData
class ScrapHeap;

// BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>
struct InteractionUtils_MarkerDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_MarkerDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(InteractionUtils::MarkerData) */);
}
}   // namespace f4m_1401a1740

// @f4 0x1401a1770
// BSTArray<SubgraphIdentifier,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401a1780 {
struct SubgraphIdentifier;  // SubgraphIdentifier
class ScrapHeap;

// BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>
struct SubgraphIdentifierArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubgraphIdentifierArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(SubgraphIdentifier) */);
}
}   // namespace f4m_1401a1780

// @f4 0x1401a17b0
// InteractionCombatDataCollectFunctor::AnimationEventDataOperator   bgsinteractionutils.cpp:580
namespace f4m_1401a17c0 {
namespace BSContainer {
enum ForEachResult { kContinue = 1, kStop = 0 };
}

struct SubgraphIdentifier
{
    uint64_t id;
};

class AnimationClipDataSingleton
{
public:
    class AnimationClipData
    {
    public:
        uint64_t a;
        uint64_t b;
    };

    bool GetClipInformation(const SubgraphIdentifier& arIdentifier, const BSFixedString& arClipName, AnimationClipData& arData) const;
};

extern AnimationClipDataSingleton* DAT_1458d0770;   // AnimationClipDataSingleton::pInstance

namespace BGSAttackDataUtils {
bool IsCombatEvent(const char* acEvent);
}

namespace InteractionUtils {
struct InteractionCombatData
{
    char data[0x30];
};
}

class BSScrapArrayAllocator {};

template <class T, class A>
class BSTArray
{
public:
    template <class P1, class P2, class P3, class P4>
    uint32_t Add(P1 a, P2 b, P3 c, P4 d);
};

struct ImportantEventData
{
    BSFixedString EventName;                    // 0x00
    uint32_t capacity;                          // 0x08 (top bit: local storage)
    uint32_t pad0c;
    union
    {
        BSFixedString* heap;                    // 0x10
        BSFixedString local[1];
    };
    uint32_t size;                              // 0x18
    uint32_t pad1c;
    bool bMotionDriven;                         // 0x20

    const BSFixedString& First() const
    {
        if (capacity & 0x80000000)
            return local[0];
        return heap[0];
    }
};

class IAnimationEventDataForEachFunctor
{
public:
    virtual ~IAnimationEventDataForEachFunctor();
    virtual BSContainer::ForEachResult AnimationEventDataOperator(const ImportantEventData& arEventData) = 0;
};

class InteractionCombatDataCollectFunctor : public IAnimationEventDataForEachFunctor
{
public:
    virtual BSContainer::ForEachResult AnimationEventDataOperator(const ImportantEventData& arEventData);

    SubgraphIdentifier Identifier;                                                                  // 0x08
    BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>& rCombatData;          // 0x10
    bool bSuccess;                                                                                  // 0x18
};

// src: PC_PDB_2019 0x1401a17c0
BSContainer::ForEachResult InteractionCombatDataCollectFunctor::AnimationEventDataOperator(const ImportantEventData& arEventData)
{
    AnimationClipDataSingleton::AnimationClipData clipData = {0, 0};
    if (arEventData.size && BGSAttackDataUtils::IsCombatEvent(arEventData.EventName.QString()))
    {
        if (DAT_1458d0770->GetClipInformation(Identifier, arEventData.First(), clipData))
        {
            rCombatData.Add<const AnimationClipDataSingleton::AnimationClipData&, const SubgraphIdentifier&, const BSFixedString&, bool>(clipData, Identifier, arEventData.EventName, arEventData.bMotionDriven);
            bSuccess = true;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1401a17c0

// @f4 0x1401a1870
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a1880 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401a1880

// @f4 0x1401a18a0
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a18b0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401a18b0

// @f4 0x1401a18d0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a18e0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);

struct Element_1401a18e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Container_1401a18e0 {
    uint64_t unk00;
    Element_1401a18e0* data;
    uint64_t unk10;
    uint32_t size;
};

extern "C" void BSTArray_Clear_4(Container_1401a18e0* self, uint8_t freeMemory)
{
    Element_1401a18e0* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1401a18e0* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(&p->unk08);
                BSFixedString_dtor(p);
                ++p;
            }
        }
        if (freeMemory != 0) {
            BSScrapArrayAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_1401a18e0

// @f4 0x1401a1950
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a1960 {
void BSFixedString_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_5(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = *(int64_t *)(argument1 + 8) + 8;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_1401a1960

// @f4 0x1401a19d0
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a19e0 {
void BSScrapArrayAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);

void BSTArray_Clear_6(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + 8) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 0x18) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 0x18));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_1401a19e0

// @f4 0x1401a1a60
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a1a70 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_7(bool enable);
};

void NiCamera::BSTArray_Clear_7(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401a1a70

// @f4 0x1401a1a90
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a1aa0 {
void BSFixedString_dtor(uint64_t);
void AnimationSystemUtils_UtilsClipData_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);

void BSTArray_Clear(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  uint64_t value3;
  int64_t value4;
  
  value4 = *(int64_t *)(argument1 + 8);
  if (value4 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value4 + 0x28));
        value1 = *(int64_t *)(value4 + 8);
        if (value1 != 0) {
          if (*(uint32_t *)(value4 + 0x18) != 0) {
            value3 = (uint64_t)*(uint32_t *)(value4 + 0x18);
            do {
              AnimationSystemUtils_UtilsClipData_dtor((uint64_t)(value1));
              value1 = value1 + 0x20;
              value3 = value3 - 1;
            } while (value3 != 0);
          }
          BSScrapArrayAllocator_Deallocate((uint64_t)(value4));
          *(uint32_t *)(value4 + 0x18) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value4 + 0x18));
        value4 = value4 + 0x38;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_1401a1aa0

// @f4 0x1401a1b50
// BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a1b60 {
struct MarkerDataElement {
    uint64_t first;
    uint8_t allocator[8];
    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    uint32_t tail;
};

struct MarkerDataArray {
    uint32_t reserved[2];
    MarkerDataElement* data;
    uint8_t pad[8];
    uint32_t size;
};

void BSTArrayBase_dtor(uint32_t* size);
void BSScrapArrayAllocator_Deallocate(void* allocator);

// BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::Clear  // src: PDB 1.10.155
// Clears every element's inner array, optionally releases the outer storage, and resets the size.
void ClearMarkerDataArray(MarkerDataArray* array, bool release)
{
    MarkerDataElement* element = array->data;
    if (element) {
        uint32_t count = array->size;
        if (count) {
            uint64_t remaining = count;
            uint32_t* innerSize = &element->size;
        loop_top:
            if (*(uint64_t*)((char*)innerSize - 0x10) != 0) {
                BSScrapArrayAllocator_Deallocate((char*)innerSize - 0x18);
                *innerSize = 0;
            }
            BSTArrayBase_dtor(innerSize);
            innerSize += 10;
            if (--remaining)
                goto loop_top;
        }
        if (release) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_1401a1b60

// @f4 0x1401a1be0
// BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401a1bf0 {
extern "C" void AnimationSystemUtils_UtilsClipData_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_8(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                AnimationSystemUtils_UtilsClipData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1401a1bf0

// @f4 0x1401a1c50
// `anonymous namespace'::CollectQualifyingSubgraphsFunctor::CollateData   bgsinteractionutils.cpp:140
namespace f4m_1401a1c60 {
extern "C" void AddUnique_f(void* self, void* item);

struct Cls_1401a1c60 {
    uint8_t unk00[0x38];
    void* ptr38;
    uint8_t unk40[0x8];
    void* ptr48;
    uint8_t unk50[0x8];
    uint32_t count58;
};

extern "C" void CollectQualifyingSubgraphsFunctor_CollateData(Cls_1401a1c60* self)
{
    uint32_t i = 0;
    if (self->count58 > 0) {
        do {
            void* base = self->ptr48;
            void* items = self->ptr38;
            uint64_t offset = static_cast<uint64_t>(i) * 3;
            offset <<= 4;
            void* item = static_cast<uint8_t*>(base) + 0x20 + offset;
            AddUnique_f(items, item);
            ++i;
        } while (i < self->count58);
    }
}
}   // namespace f4m_1401a1c60

// @f4 0x1401a1cb0
// BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1401a1cc0 {
void BSTArrayBase_ctor(BSTArrayBase* base);

struct Slot {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase tail;
    uint32_t unk1C;
};

struct Entry {
    uint64_t unk00;
    Slot slot;
};

static inline void InitSlot(Slot* s)
{
    s->unk00 = 0;
    s->unk08 = 0;
    s->unk10 = 0;
    BSTArrayBase_ctor(&s->tail);
}

struct EntryList {
    uint64_t unk00;
    Entry* data;

    void BSTArray_ConstructDefaultItems(uint32_t index, uint32_t count);
};

void EntryList::BSTArray_ConstructDefaultItems(uint32_t index, uint32_t count)
{
    Entry* e = data + index;
    if (count) {
        size_t n = count;
        do {
            if (e)
                InitSlot(&e->slot);
            ++e;
            --n;
        } while (n);
    }
}
}   // namespace f4m_1401a1cc0

// @f4 0x1401a1d40
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401a1d50 {
struct BGSBehaviorRootData {
    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    unsigned __int64 identifier;
    bool firstPerson;
};

class ScrapHeap;
extern void BSFixedString_dtor(BSFixedString* string);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1401a1d50
void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    BGSBehaviorRootData* first = static_cast<BGSBehaviorRootData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        BSFixedString_dtor(&first[i].behaviorRootFilename);
        BSFixedString_dtor(&first[i].idleManagerRootToUse);
    }
}
}   // namespace f4m_1401a1d50

// @f4 0x1401a1d90
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401a1da0 {
void BSFixedString_dtor(void* member);

struct Entry
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner
{
    void* unk00;
    Entry* entries;
};

// Releases both members of each entry in the range [index, index + count).
void BSTArray_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedString_dtor(&entry->unk10);
        BSFixedString_dtor(&entry->unk08);
        ++entry;
    }
}
}   // namespace f4m_1401a1da0

// @f4 0x1401a1de0
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401a1df0 {
struct InnerArray {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
    uint64_t unk20;
    uint64_t unk28;
};

void BSScrapArrayAllocator_Deallocate(InnerArray* array);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct InnerArrayList {
    uint64_t unk00;
    InnerArray* data;
};

// Destroys count inner arrays starting at index.
void BSTArray_DestructItems_2(InnerArrayList* list, uint32_t index, uint32_t count) {
    InnerArray* inner = &list->data[index];
    for (uint32_t i = 0; i < count; ++i, ++inner) {
        if (inner->data) {
            BSScrapArrayAllocator_Deallocate(inner);
            inner->base.size = 0;
        }
        BSTArrayBase_dtor(&inner->base);
    }
}
}   // namespace f4m_1401a1df0

// @f4 0x1401a1ef0
// BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401a1f00 {
// Destroys a run of interaction marker records in a scrap-heap array: each record's entry-point array gives its block
// back to the scrap heap and its base is destroyed.
// Names from the PDB (src: PDB 1.10.155): BSTArray::DestructItems and QBuffer, InteractionUtils::MarkerData with
// iMarkerId and EntriesA, EntryPoint, BSScrapArrayAllocator with its members. BSScrapArrayAllocator::Deallocate is
// bound by name; BSTArrayBase's destructor is called by placeholder as include/ BSTArray.h says. The types are private
// stand-ins over include/ BSTArray.h until include/ has them.

class ScrapHeap;   // src: RTTI

// src: PDB 1.10.155 (members)
class BSScrapArrayAllocator
{
public:
    void Deallocate();
    void* QBuffer() { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void*      pBuffer;
    uint32_t   uiAllocSize;
};

void BSTArrayBase_dtor(BSTArrayBase* base);   // BSTArrayBase's destructor

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->pBuffer)
        {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }

    void DestructItems(uint32_t startIndex, uint32_t count);
};

namespace InteractionUtils {

struct EntryPoint;   // src: PDB 1.10.155

// src: PDB 1.10.155 (members)
struct MarkerData
{
    uint32_t                                     iMarkerId;
    BSTArray<EntryPoint, BSScrapArrayAllocator>  EntriesA;
};

}

template <>
void BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::DestructItems(uint32_t startIndex, uint32_t count)
{
    InteractionUtils::MarkerData* items = QBuffer() + startIndex;
    for (uint32_t i = 0; i < count; ++i)
        items[i].~MarkerData();
}
}   // namespace f4m_1401a1f00

// @f4 0x1401a1f60
// BSTArray<AnimationSystemUtils::UtilsClipData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401a1f70 {
void AnimationSystemUtils_UtilsClipData_dtor(void* entry);

struct EntryOwner_1401a1f70
{
    uint8_t unk00[8];
    uint8_t* entries;
};

void BSTArray_DestructItems_3(EntryOwner_1401a1f70* owner, uint32_t index, uint32_t count)
{
    uint8_t* entry = owner->entries + ((uint64_t)index << 5);
    for (uint32_t i = 0; i < count; ++i)
    {
        AnimationSystemUtils_UtilsClipData_dtor(entry);
        entry += 0x20;
    }
}
}   // namespace f4m_1401a1f70

// @f4 0x1401a2120
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401a2130 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1401a2130 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1401a2130::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1401a2130

// @f4 0x1401a2160
// BSTArray<BSTTuple<IDLE_ANIM_ROOT *,unsigned int>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401a2170 {
class ScrapArray_1401a2170 : public BSScrapArrayAllocator
{
public:
    void BSTArray_InitialReserve_2(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count 16-byte items.
void ScrapArray_1401a2170::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, count, 0x10);
}
}   // namespace f4m_1401a2170

// @f4 0x1401a21a0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401a21b0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_1401a21b0

// @f4 0x1401a21e0
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401a21f0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_4(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_4(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_1401a21f0

// @f4 0x1401a2220
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401a2230 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_5(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_5(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 56);
}
}   // namespace f4m_1401a2230

// @f4 0x1401a2260
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401a2270 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize30(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x30);
}
}   // namespace f4m_1401a2270

// @f4 0x1401a2290
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401a22a0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize38(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x38);
}
}   // namespace f4m_1401a22a0

// @f4 0x1401a23e0
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_1401a23f0 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct InnerItem_1401a23f0 {
    uint8_t bytes[0x20];
};

void AnimationSystemUtils_UtilsClipData_dtor(InnerItem_1401a23f0*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArray_DestructItems_4(void* self, uint32_t index, uint32_t count) throw();

struct Entry_1401a23f0 {
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase items;                // 0x18
    uint8_t pad1c[0xc];
    BSFixedString name;                // 0x28
    uint8_t pad30[8];

    void Destroy() {
        name.~BSFixedString();
        InnerItem_1401a23f0* inner = (InnerItem_1401a23f0*)allocator.data;
        if (inner) {
            uint32_t n = items.size;
            if (n != 0) {
                uint64_t i = n;
                do {
                    AnimationSystemUtils_UtilsClipData_dtor(inner);
                    ++inner;
                    --i;
                } while (i != 0);
            }
            allocator.Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
    }
};

struct EntryArray_1401a23f0 {
    void* unknown00;
    Entry_1401a23f0* data;             // 0x08
    uint32_t capacity;                 // 0x10
    uint32_t pad14;
    BSTArrayBase base;                 // 0x18

    void BSTArray_Remove(uint32_t index, uint32_t count);
};

void EntryArray_1401a23f0::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size) {
        Entry_1401a23f0* entry = data;
        if (entry) {
            uint32_t n = base.size;
            if (n != 0) {
                uint64_t i = n;
                do {
                    entry->Destroy();
                    ++entry;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
    } else {
        BSTArray_DestructItems_4(this, index, count);
        base.MoveItems(data, index, index + count, base.size - index - count, sizeof(Entry_1401a23f0));
        base.size -= count;
    }
}
}   // namespace f4m_1401a23f0

// @f4 0x1401a24d0
// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401a24e0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate();
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

class BGSKeyword;
extern void BSTArrayBase_dtor(BSTArrayBase*);

struct SubgraphIdentifier {
    size_t identifier;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTArray<const BGSKeyword*, BSScrapArrayAllocator> ScrapKeywords;
struct CollectQualifyingSubgraphsHelperData {
    ScrapKeywords keywords;
    SubgraphIdentifier subgraph;
    unsigned index;

};

template<>
// src: PC_PDB_2019 0x1401a24e0
void BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    CollectQualifyingSubgraphsHelperData* first = static_cast<CollectQualifyingSubgraphsHelperData*>(data) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i, ++first)
        first->~CollectQualifyingSubgraphsHelperData();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(CollectQualifyingSubgraphsHelperData));
    size -= aiHowMany;
}
}   // namespace f4m_1401a24e0

// @f4 0x1401a2590
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401a25a0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1401a25a0

// @f4 0x1401a25d0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401a25e0 {
struct BGSBehaviorRootData;  // BGSBehaviorRootData
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
struct BGSBehaviorRootDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSBehaviorRootDataArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 32  /* sizeof(BGSBehaviorRootData) */);
}
}   // namespace f4m_1401a25e0

// @f4 0x1401a2610
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401a2620 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_1401a2620

// @f4 0x1401a2650
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401a2660 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 48);
}
}   // namespace f4m_1401a2660

// @f4 0x1401a2690
// BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401a26a0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_4(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_4(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_1401a26a0

// @f4 0x1401a26d0
// BSTArray<InteractionUtils::InteractionData,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401a26e0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_5(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_5(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 56);
}
}   // namespace f4m_1401a26e0

// @f4 0x1401a2710
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1401a2720 {
struct TESIdleForm;  // TESIdleForm
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<TESIdleForm*, BSScrapArrayAllocator>
struct TESIdleFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool TESIdleFormPtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(TESIdleForm*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(TESIdleForm*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1401a2720

// @f4 0x1401a27a0
// NiQuaternion::ToRotation   niquaternion.inl:154
namespace f4m_1401a27b0 {
class __declspec(align(16)) NiPoint4 {
public:
    float x, y, z, w;
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
    void SetCol(unsigned index, float x, float y, float z) {
        m_pEntry[index].Set(x, y, z, 0.0f);
    }
};
class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void ToRotation(NiMatrix3& rot) const;
};

// src: PC_PDB_2019 0x1401a27b0
void NiQuaternion::ToRotation(NiMatrix3& rot) const
{
    float tx = 2.0f * m_fX;
    float ty = 2.0f * m_fY;
    float tz = 2.0f * m_fZ;
    float twx = tx * m_fW;
    float twy = ty * m_fW;
    float twz = tz * m_fW;
    float txx = tx * m_fX;
    float txy = ty * m_fX;
    float txz = tz * m_fX;
    float tyy = ty * m_fY;
    float tyz = tz * m_fY;
    float tzz = tz * m_fZ;

    rot.SetCol(0, 1.0f-(tyy+tzz), txy+twz, txz-twy);
    rot.SetCol(1, txy-twz, 1.0f-(txx+tzz), tyz+twx);
    rot.SetCol(2, txz+twy, tyz-twx, 1.0f-(txx+tyy));
}
}   // namespace f4m_1401a27b0

// @f4 0x1401a2b60
// hknpConvexShape::convertVertexIdsToVertices   hknpconvexshape.inl:184
namespace f4m_1401a2b70 {
struct Source {
    uint8_t pad0[0x30];
    uint16_t m30;
    uint16_t m32;
};

extern uint8_t DAT_1436d8db8[];

void hknpConvexShape_convertVertexIdsToVertices(Source* src, uint8_t* indices, int index, __m128* __restrict out)
{
    uint16_t* arr = (uint16_t*)((char*)src + 0x30);
    __m128* table = (__m128*)((uintptr_t)arr + arr[1]);
    _mm_store_ps((float*)&out[0], table[indices[0]]);
    _mm_store_ps((float*)&out[1], table[DAT_1436d8db8[index + 1] & indices[1]]);
    _mm_store_ps((float*)&out[2], table[DAT_1436d8db8[index] & indices[2]]);
}
}   // namespace f4m_1401a2b70

// @f4 0x1401a2c80
// BSTArray<TESIdleForm const *,BSScrapArrayAllocator>::end   bstarray.inl:297
namespace f4m_1401a2c90 {
int64_t * BSTArray_end(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = *(int64_t *)(argument1 + 8) + (uint64_t)*(uint32_t *)(argument1 + 0x18) * 8;
  return argument2;
}
}   // namespace f4m_1401a2c90

// @f4 0x1401a2cb0
// BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_1401a2cc0 {
int64_t * BSTArray_end_2(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = (uint64_t)*(uint32_t *)(argument1 + 0x18) * 0x20 + *(int64_t *)(argument1 + 8);
  return argument2;
}
}   // namespace f4m_1401a2cc0

// @f4 0x1401a2ce0
// BSTArray<CollectQualifyingIdlesHelperData,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_1401a2cf0 {
int64_t * BSTArray_end_3(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = (uint64_t)*(uint32_t *)(argument1 + 0x18) * 0x20 + *(int64_t *)(argument1 + 8);
  return argument2;
}
}   // namespace f4m_1401a2cf0

// @f4 0x1401a2d10
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_1401a2d20 {
namespace InteractionUtils {
struct MarkerData {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28;
};
}

struct MarkerIterator_1401a2d20 {
    InteractionUtils::MarkerData* ptr;
};

// src: PC_PDB_2019 0x1401a2d20 (BSTArray end; name unverified)
class MarkerArray_1401a2d20 {
public:
    MarkerIterator_1401a2d20 BSTArray_end_4();
private:
    void* allocator; void* data; void* unk10; uint32_t count;
};

MarkerIterator_1401a2d20 MarkerArray_1401a2d20::BSTArray_end_4()
{
    MarkerIterator_1401a2d20 result;
    if (count == 0) {
        result.ptr = nullptr;
    } else {
        result.ptr = (InteractionUtils::MarkerData*)((char*)data + count * sizeof(InteractionUtils::MarkerData));
    }
    return result;
}
}   // namespace f4m_1401a2d20

// @f4 0x1401a2d40
// BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_1401a2d50 {
int64_t * BSTArray_end_5(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = *(int64_t *)(argument1 + 8) + (uint64_t)*(uint32_t *)(argument1 + 0x18) * 0x28;
  return argument2;
}
}   // namespace f4m_1401a2d50

// @f4 0x1401a2d70
// hknpConvexShape::getNumberOfFaces   hknpconvexshape.h:181
namespace f4m_1401a2d80 {
class hknpConvexShape
{
public:
    virtual int getNumberOfFaces() const;
};

// src: PC_PDB_2019 0x1401a2d80
int hknpConvexShape::getNumberOfFaces() const
{
    return 0;
}
}   // namespace f4m_1401a2d80

// @f4 0x1401a30c0
// hknpConvexShape::getType   hknpconvexshape.h:172
namespace f4m_1401a30d0 {
namespace hknpShapeType
{
enum Enum
{
    CONVEX_SHAPE = 0
};
}

class hknpShape
{
public:
    virtual ~hknpShape() {}
};

class hknpConvexShape : public hknpShape
{
public:
    virtual hknpShapeType::Enum getType() const;
};

// src: PC_PDB_2019 0x1401a30d0
hknpShapeType::Enum hknpConvexShape::getType() const
{
    return hknpShapeType::CONVEX_SHAPE;
}
}   // namespace f4m_1401a30d0

// @f4 0x1401a30d0
// hknpSphereShape::getType   hknpsphereshape.h:50
namespace f4m_1401a30e0 {
struct Obj_1401a30e0
{
    int hknpSphereShape_getType();
};

int Obj_1401a30e0::hknpSphereShape_getType()
{
    return 2;
}
}   // namespace f4m_1401a30e0

// @f4 0x1401a30e0
// hkSimdFloat32::greater   hkssesimdreal.inl:181
namespace f4m_1401a30f0 {
// src: Havok hkVector4Comparison
struct hkVector4Comparison_1401a30f0
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkVector4_1401a30f0
{
    hkVector4Comparison_1401a30f0 hkSimdFloat32_greater(const hkVector4_1401a30f0& other) const; // greater
    __m128 quad;
};

hkVector4Comparison_1401a30f0 hkVector4_1401a30f0::hkSimdFloat32_greater(const hkVector4_1401a30f0& other) const
{
    hkVector4Comparison_1401a30f0 result;
    result.mask = _mm_cmplt_ps(other.quad, quad);
    return result;
}
}   // namespace f4m_1401a30f0

// @f4 0x1401a30f0
// hknpConvexShape::init   hknpconvexshape.inl:74
namespace f4m_1401a3100 {
uint32_t hknpConvexShape_init(uint64_t arg1, uint64_t arg2, float arg3, uint64_t arg4)
{
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x10) | 1);
    *reinterpret_cast<float*>(arg1 + 0x14) = arg3;
    *reinterpret_cast<uint16_t*>(arg1 + 0x30) = static_cast<uint16_t>(arg2);
    *reinterpret_cast<uint16_t*>(arg1 + 0x32) = (((static_cast<uint16_t>(arg4) + 15) & static_cast<uint16_t>(0xfff0)) - 0x30);
    return 0xfff0;
}
}   // namespace f4m_1401a3100

// @f4 0x1401a3120
// hknpShape::init   hknpshape.inl:60
namespace f4m_1401a3130 {
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt13And20And12And18And14And10(uint8_t* fields, uint8_t value) {
    fields[19] = value;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    fields[18] = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 20) = 0;
    *reinterpret_cast<uint16_t*>(fields + 16) = 0;
}
}   // namespace f4m_1401a3130

// @f4 0x1401a3140
// hknpSphereShape::init   hknpsphereshape.inl:20
namespace f4m_1401a3150 {
void hknpSphereShape_init(void* rcx, void* rdx)
{
    uint16_t* wordPtr = (uint16_t*)((uint8_t*)rcx + 0x10);
    *wordPtr = 0x111;

    uint8_t* basePtr = (uint8_t*)rcx + 0x30;
    __m128 xmm0 = *(__m128*)rdx;
    uint16_t offset = *((uint16_t*)(basePtr + 2));
    uint8_t* __restrict destPtr = basePtr + offset;

    *(__m128*)(destPtr) = xmm0;
    *(__m128*)(destPtr + 0x10) = xmm0;
    *(__m128*)(destPtr + 0x20) = xmm0;
    *(__m128*)(destPtr + 0x30) = xmm0;

    uint32_t* floatPtr = (uint32_t*)(destPtr + 0xc);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x1c);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x2c);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x3c);
    *floatPtr = 0x3f000000;
}
}   // namespace f4m_1401a3150

// @f4 0x1401a3190
// hkMxRealf<4>::less   hkmxrealf.inl:644
namespace f4m_1401a31a0 {
// Four lane masks: the first is a float mask, the others are stored as integer masks.  src: reasoned name
struct LaneMasks {
    __m128 x;   // 0x00
    __m128i y;  // 0x10
    __m128i z;  // 0x20
    __m128i w;  // 0x30
};

// Produces the per-lane "first less than second" masks of the two four-float blocks.  src: reasoned name
void hkMxRealf_less(const LaneMasks* a, const LaneMasks* b, LaneMasks* result)
{
    __m128 ax = a->x;
    __m128 ay = _mm_castsi128_ps(a->y);
    __m128 aw = _mm_castsi128_ps(a->w);
    __m128 az = _mm_castsi128_ps(a->z);

    result->x = _mm_cmplt_ps(ax, b->x);
    result->y = _mm_castps_si128(_mm_cmplt_ps(ay, _mm_castsi128_ps(b->y)));
    result->z = _mm_castps_si128(_mm_cmplt_ps(az, _mm_castsi128_ps(b->z)));
    result->w = _mm_castps_si128(_mm_cmplt_ps(aw, _mm_castsi128_ps(b->w)));
}
}   // namespace f4m_1401a31a0

// @f4 0x1401a31d0
// hkMxVectorf<4>::moveLoad   hkmxvectorf.inl:279
namespace f4m_1401a31e0 {
// addr: 0x1401a31e0
// src: reasoned name

struct __declspec(align(16)) Source_1401a31e0 {
    uint64_t data[8];
};

void hkMxVectorf_moveLoad(Source_1401a31e0* __restrict a, Source_1401a31e0* __restrict b)
{
    *a = *b;
}
}   // namespace f4m_1401a31e0

// @f4 0x1401a31f0
// hkFlags<enum hknpShape::FlagsEnum,unsigned short>::orWith   hkbasetypes.h:799
namespace f4m_1401a3200 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1401a3200 {
    uint16_t value;
};

// Updates the object's field in place.
void hkFlags_orWith(Owner_1401a3200* p, uint16_t value) { p->value |= value; }
}   // namespace f4m_1401a3200

// @f4 0x1401a3200
// hkMxVectorf<4>::setBroadcast   hkmxvectorf.inl:187
namespace f4m_1401a3210 {
struct Matrix { __m128 a,b,c,d; void hkMxVectorf_setBroadcast(const Matrix& other); };
void Matrix::hkMxVectorf_setBroadcast(const Matrix& other) { a=other.a;b=other.b;c=other.c;d=other.d; }
}   // namespace f4m_1401a3210

// @f4 0x1401a3220
// hkMatrix3f::setIdentity   hkmatrix3f.inl:365
namespace f4m_1401a3230 {
extern "C" __m128 DAT_143828620;
extern "C" __m128 DAT_143828630;
extern "C" __m128 DAT_143828640;

extern "C" void hkMatrix3f_setIdentity(void* self)
{
    __m128 a = DAT_143828620;
    __m128 b = DAT_143828630;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<__m128*>(self) = a;
    a = DAT_143828640;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self) + 0x10) = b;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self) + 0x20) = a;
}
}   // namespace f4m_1401a3230

// @f4 0x1401a3250
// hkReferencedObject::setMemorySizeAndFlags   hkreferencedobject.inl:44
namespace f4m_1401a3260 {
struct PackedFlags1401a3260 {
    uint8_t unk00[8];
    long bits;
};

// Atomically replaces the upper 16 bits of the packed word, keeping the lower 16.
void hkReferencedObject_setMemorySizeAndFlags(PackedFlags1401a3260* flags, uint32_t high)
{
    high <<= 16;
    for (;;) {
        long old = flags->bits;
        long updated = (old & 0xffff) | high;
        if (_InterlockedCompareExchange(&flags->bits, updated, old) == old)
            break;
    }
}
}   // namespace f4m_1401a3260

// @f4 0x1401a3280
// hkMxRealf<4>::setSelect   hkmxrealf.inl:573
namespace f4m_1401a3290 {
struct FUN_1401a3290_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

extern "C" void hkMxRealf_setSelect(FUN_1401a3290_Struct* self, const FUN_1401a3290_Struct* a2, const FUN_1401a3290_Struct* a3, const FUN_1401a3290_Struct* a4)
{
    __m128 v0 = a2->unk00;
    __m128 v1 = _mm_and_ps(a3->unk00, v0);
    __m128 v2 = _mm_andnot_ps(v0, a4->unk00);
    v1 = _mm_or_ps(v1, v2);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v1);

    __m128 v3 = a2->unk10;
    __m128 v4 = _mm_and_ps(a3->unk10, v3);
    v3 = _mm_andnot_ps(v3, a4->unk10);
    v3 = _mm_or_ps(v3, v4);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v3);

    __m128 v5 = a2->unk20;
    __m128 v6 = _mm_and_ps(a3->unk20, v5);
    v5 = _mm_andnot_ps(v5, a4->unk20);
    v5 = _mm_or_ps(v5, v6);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v5);

    __m128 v7 = a2->unk30;
    __m128 v8 = _mm_and_ps(a3->unk30, v7);
    v7 = _mm_andnot_ps(v7, a4->unk30);
    v7 = _mm_or_ps(v7, v8);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v7);
}
}   // namespace f4m_1401a3290

// @f4 0x1401a32e0
// hkMxVectorf<4>::setSelect   hkmxvectorf.inl:1297
namespace f4m_1401a32f0 {
struct FUN_1401a3290_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

extern "C" void hkMxVectorf_setSelect(FUN_1401a3290_Struct* self, const FUN_1401a3290_Struct* a2, const FUN_1401a3290_Struct* a3, const FUN_1401a3290_Struct* a4)
{
    __m128 v0 = a2->unk00;
    __m128 v1 = _mm_and_ps(a3->unk00, v0);
    __m128 v2 = _mm_andnot_ps(v0, a4->unk00);
    v1 = _mm_or_ps(v1, v2);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v1);

    __m128 v3 = a2->unk10;
    __m128 v4 = _mm_and_ps(a3->unk10, v3);
    v3 = _mm_andnot_ps(v3, a4->unk10);
    v3 = _mm_or_ps(v3, v4);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v3);

    __m128 v5 = a2->unk20;
    __m128 v6 = _mm_and_ps(a3->unk20, v5);
    v5 = _mm_andnot_ps(v5, a4->unk20);
    v5 = _mm_or_ps(v5, v6);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v5);

    __m128 v7 = a2->unk30;
    __m128 v8 = _mm_and_ps(a3->unk30, v7);
    v7 = _mm_andnot_ps(v7, a4->unk30);
    v7 = _mm_or_ps(v7, v8);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v7);
}
}   // namespace f4m_1401a32f0

// @f4 0x1401a3340
// hkSimdFloat32::setSelect   hkssesimdreal.inl:322
namespace f4m_1401a3350 {
// src: Havok hkVector4Comparison
struct hkVector4Comparison_1401a3350
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkVector4_1401a3350
{
    void hkSimdFloat32_setSelect(const hkVector4Comparison_1401a3350& comp, const hkVector4_1401a3350& a, const hkVector4_1401a3350& b); // setSelect
    __m128 quad;
};

void hkVector4_1401a3350::hkSimdFloat32_setSelect(const hkVector4Comparison_1401a3350& comp, const hkVector4_1401a3350& a, const hkVector4_1401a3350& b)
{
    quad = _mm_or_ps(_mm_and_ps(comp.mask, a.quad), _mm_andnot_ps(comp.mask, b.quad));
}
}   // namespace f4m_1401a3350

// @f4 0x1401a3360
// hkMxSinglef<4>::setVector   hkmxsinglef.inl:40
namespace f4m_1401a3370 {
void hkMxSinglef_setVector(__m128* dst, const __m128* src) {
    *dst = *src;
}
}   // namespace f4m_1401a3370

// @f4 0x1429aea30
// `anonymous namespace'::`dynamic initializer for 'CutNavmeshWhenLandedKeywordDO_SC''   bgsinteractionutils.cpp:100
namespace f4m_1429aea40 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1458d48b8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CutNavmeshWhenLandedKeywordDO_SC();

void init_CutNavmeshWhenLandedKeywordDO_SC()
{
    BGSDefaultObject_ctor(DAT_1458d48b8, "CutNavmeshWhenLandedKeyword_DO", 4, "Keyword used to indicate that a flying actor should cut the navmesh when landed on the ground (not in perches)");
    atexit_f(destroy_CutNavmeshWhenLandedKeywordDO_SC);
}
}   // namespace f4m_1429aea40

// @f4 0x1429aea70
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429aea80 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429aea80

// @f4 0x1429aea90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429aeaa0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429aeaa0

// @f4 0x1429aeab0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429aeac0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429aeac0

// @f4 0x1429aeac0
// `anonymous namespace'::`dynamic initializer for 'FurnitureAllowEnterThroughGeometryDO_SC''   bgsinteractionutils.cpp:99
namespace f4m_1429aead0 {
extern unsigned char DAT_1458d4880[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FurnitureAllowEnterThroughGeometryDO_SC();

void init_FurnitureAllowEnterThroughGeometryDO_SC()
{
    BGSDefaultObject_ctor(DAT_1458d4880, "FurnitureAllowEnterThroughGeometry_DO", 4, "Keyword used to indicate that we should not check for the enter anim being blocked.  Use only for one-off furniture where it is intended that the animations pass through world geometry");
    atexit_f(destroy_FurnitureAllowEnterThroughGeometryDO_SC);
}
}   // namespace f4m_1429aead0

// @f4 0x1429aeb00
// `anonymous namespace'::`dynamic initializer for 'FurnitureAllowExitThroughGeometryDO_SC''   bgsinteractionutils.cpp:98
namespace f4m_1429aeb10 {
extern unsigned char DAT_1458d4848[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FurnitureAllowExitThroughGeometryDO_SC();

void init_FurnitureAllowExitThroughGeometryDO_SC()
{
    BGSDefaultObject_ctor(DAT_1458d4848, "FurnitureAllowExitThroughGeometry_DO", 4, "Keyword used to indicate that we should not check for the exit anim being blocked.  Mainly for ambush furniture.");
    atexit_f(destroy_FurnitureAllowExitThroughGeometryDO_SC);
}
}   // namespace f4m_1429aeb10

// @f4 0x1429aeb40
// `anonymous namespace'::`dynamic initializer for 'GunnerSeatKeywordDO_SC''   bgsinteractionutils.cpp:95
namespace f4m_1429aeb50 {
extern unsigned char DAT_1458d47a0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_GunnerSeatKeywordDO_SC();

void init_GunnerSeatKeywordDO_SC()
{
    BGSDefaultObject_ctor(DAT_1458d47a0, "GunnerSeatKeyword_DO", 4, "Keyword that should match the attach point on a PassengerMount acctor where the gunner goes");
    atexit_f(destroy_GunnerSeatKeywordDO_SC);
}
}   // namespace f4m_1429aeb50

// @f4 0x1429aeb80
// `anonymous namespace'::`dynamic initializer for 'PassengerMountKeywordDO_SC''   bgsinteractionutils.cpp:94
namespace f4m_1429aeb90 {
extern unsigned char DAT_1458d4768[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PassengerMountKeywordDO_SC();

void init_PassengerMountKeywordDO_SC()
{
    BGSDefaultObject_ctor(DAT_1458d4768, "PassengerMountKeyword_DO", 4, "Keyword used to flag things that can have passengers");
    atexit_f(destroy_PassengerMountKeywordDO_SC);
}
}   // namespace f4m_1429aeb90

// @f4 0x1429aebc0
// `anonymous namespace'::`dynamic initializer for 'PassengerSeatKeywordDO_SC''   bgsinteractionutils.cpp:96
namespace f4m_1429aebd0 {
extern unsigned char DAT_1458d47d8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PassengerSeatKeywordDO_SC();

void init_PassengerSeatKeywordDO_SC()
{
    BGSDefaultObject_ctor(DAT_1458d47d8, "PassengerSeatKeyword_DO", 4, "Keyword that should match the attach point on a PassengerMount actor where the passenger goes");
    atexit_f(destroy_PassengerSeatKeywordDO_SC);
}
}   // namespace f4m_1429aebd0

// @f4 0x1429aec00
// `anonymous namespace'::`dynamic initializer for 'StayInFurnitureOnDeathKeywordDO_SC''   bgsinteractionutils.cpp:101
namespace f4m_1429aec10 {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject DAT_1458d48f0;

void BGSDefaultObject_ctor(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_f(void (*function)());
void destroy_StayInFurnitureOnDeathKeywordDO_SC();

// Dynamic initializer: registers the "StayInFurnitureOnDeathKeyword_DO" keyword slot and its release at exit.
void init_StayInFurnitureOnDeathKeywordDO_SC()
{
    BGSDefaultObject_ctor(&DAT_1458d48f0, "StayInFurnitureOnDeathKeyword_DO", 4, "Keyword used on an actor to indicate that they shouldn't be forced out of their furniture when they die");
    atexit_f(destroy_StayInFurnitureOnDeathKeywordDO_SC);
}
}   // namespace f4m_1429aec10

// @f4 0x1429aec40
// `anonymous namespace'::`dynamic initializer for 'VehicleLinkedRefKeywordDO_SC''   bgsinteractionutils.cpp:97
namespace f4m_1429aec50 {
extern unsigned char DAT_1458d4810[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_VehicleLinkedRefKeywordDO_SC();

void init_VehicleLinkedRefKeywordDO_SC()
{
    BGSDefaultObject_ctor(DAT_1458d4810, "VehicleLinkedRefKeyword_DO", 4, "Keyword used when a linked ref is the vehicle an actor should get onto/into if they desire to ride one");
    atexit_f(destroy_VehicleLinkedRefKeywordDO_SC);
}
}   // namespace f4m_1429aec50

// @f4 0x1429aec80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429aec90 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429aec90

// @f4 0x1429aed80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429aed90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429aed90

// @f4 0x1429aeda0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429aedb0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429aedb0

// @f4 0x1429aedc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429aedd0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429aedd0

// @f4 0x1429aede0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429aedf0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d4944;
extern "C" float DAT_1458d4948;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d4944 = v;
    DAT_1458d4948 = v;
}
}   // namespace f4m_1429aedf0

// @f4 0x1429aee10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429aee20 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d4934;
extern "C" float DAT_1458d4938;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d4934 = v;
    DAT_1458d4938 = v;
}
}   // namespace f4m_1429aee20

// @f4 0x142b59350
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b59360 {
class BSHandleRefObject142b59360 {
public:
    virtual ~BSHandleRefObject142b59360();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b59360 {
    BSHandleRefObject142b59360* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b59360 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b59360()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b59360* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b59360* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b59360

// @f4 0x142b59410
// `anonymous namespace'::`dynamic atexit destructor for 'CutNavmeshWhenLandedKeywordDO_SC''
namespace f4m_142b59420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d48b8;
void BGSDefaultObject_dtor(void *object);

void destroy_CutNavmeshWhenLandedKeywordDO_SC() { BGSDefaultObject_dtor(&DAT_1458d48b8); }
}   // namespace f4m_142b59420

// @f4 0x142b59420
// `anonymous namespace'::`dynamic atexit destructor for 'FurnitureAllowEnterThroughGeometryDO_SC''
namespace f4m_142b59430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4880;
void BGSDefaultObject_dtor(void *object);

void destroy_FurnitureAllowEnterThroughGeometryDO_SC() { BGSDefaultObject_dtor(&DAT_1458d4880); }
}   // namespace f4m_142b59430

// @f4 0x142b59430
// `anonymous namespace'::`dynamic atexit destructor for 'FurnitureAllowExitThroughGeometryDO_SC''
namespace f4m_142b59440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4848;
void BGSDefaultObject_dtor(void *object);

void destroy_FurnitureAllowExitThroughGeometryDO_SC() { BGSDefaultObject_dtor(&DAT_1458d4848); }
}   // namespace f4m_142b59440

// @f4 0x142b59440
// `anonymous namespace'::`dynamic atexit destructor for 'GunnerSeatKeywordDO_SC''
namespace f4m_142b59450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d47a0;
void BGSDefaultObject_dtor(void *object);

void destroy_GunnerSeatKeywordDO_SC() { BGSDefaultObject_dtor(&DAT_1458d47a0); }
}   // namespace f4m_142b59450

// @f4 0x142b59450
// `anonymous namespace'::`dynamic atexit destructor for 'PassengerMountKeywordDO_SC''
namespace f4m_142b59460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4768;
void BGSDefaultObject_dtor(void *object);

void destroy_PassengerMountKeywordDO_SC() { BGSDefaultObject_dtor(&DAT_1458d4768); }
}   // namespace f4m_142b59460

// @f4 0x142b59460
// `anonymous namespace'::`dynamic atexit destructor for 'PassengerSeatKeywordDO_SC''
namespace f4m_142b59470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d47d8;
void BGSDefaultObject_dtor(void *object);

void destroy_PassengerSeatKeywordDO_SC() { BGSDefaultObject_dtor(&DAT_1458d47d8); }
}   // namespace f4m_142b59470

// @f4 0x142b59470
// `anonymous namespace'::`dynamic atexit destructor for 'StayInFurnitureOnDeathKeywordDO_SC''
namespace f4m_142b59480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d48f0;
void BGSDefaultObject_dtor(void *object);

void destroy_StayInFurnitureOnDeathKeywordDO_SC_2() { BGSDefaultObject_dtor(&DAT_1458d48f0); }
}   // namespace f4m_142b59480

// @f4 0x142b59480
// `anonymous namespace'::`dynamic atexit destructor for 'VehicleLinkedRefKeywordDO_SC''
namespace f4m_142b59490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4810;
void BGSDefaultObject_dtor(void *object);

void destroy_VehicleLinkedRefKeywordDO_SC() { BGSDefaultObject_dtor(&DAT_1458d4810); }
}   // namespace f4m_142b59490
