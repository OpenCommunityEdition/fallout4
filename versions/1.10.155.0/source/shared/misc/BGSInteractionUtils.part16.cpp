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
