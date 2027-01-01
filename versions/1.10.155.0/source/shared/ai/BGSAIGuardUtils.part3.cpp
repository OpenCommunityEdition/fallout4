#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1406a2190
// GuardUtils::CheckSuspicionsVsForm   bgsaiguardutils.cpp:60
namespace f4m_1406a21a0 {
template <class T>
class BSTArrayIterator // src: PC_PDB_2019 0x140343d10
{
public:
    template <class Array>
    BSTArrayIterator(const Array& array, uint32_t index) : item(nullptr)
    {
        if (array.size)
            item = static_cast<T*>(array.data) + index;
    }
    T& operator*() const { return *item; }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    T* item; // src: reasoned name for the element being visited
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase // src: PC_PDB_2019 0x1400a3b90
{
public:
    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(*this, 0);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(*this, size);
    }
};

class TESFile;

// src: PC_PDB_2019 0x1406a21a0
struct TESFileContainer
{
    BSTArray<TESFile*>* array; // src: reasoned name for the source file array
};

class BaseFormComponent // src: RTTI
{
public:
    virtual ~BaseFormComponent();
};

// src: modding community (record type IDs)
enum ENUM_FORM_ID : int
{
    kFormType_Keyword = 4,
    kFormType_Faction = 14,
    kFormType_NPC = 45,
    kFormType_List = 94
};

// src: PC_PDB_2019 0x1406a21a0
class TESForm : public BaseFormComponent
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); } // src: modding community

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: RTTI (form classes)
class BGSKeyword : public TESForm {};
class TESFaction : public TESForm {};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TESBoundAnimObject : public TESBoundObject {};
class TESActorBase : public TESBoundAnimObject {};
namespace BSContainer
{
    enum class ForEachResult { Continue, Stop }; // src: PC_PDB_2019 0x1406a23e0
}

class BGSListForm : public TESForm
{
public:
    // src: PC_PDB_2019 0x1406a2b30
    template <class Visitor>
    void ForEachInList(Visitor& visitor)
    {
        for (TESForm* form : arrayOfForms)
        {
            if (visitor(form) == BSContainer::ForEachResult::Stop)
                return;
        }
    }

    BSTArray<TESForm*> arrayOfForms; // src: modding community
};

class TBO_InstanceData;

class BSHandleRefObject : public NiRefObject {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent
{
    struct Event;
}

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instanceData) const; // src: modding community
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase
{};

// src: PC_PDB_2019 0x1406a21a0
class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const; // src: PC_PDB_2019 0x140d702a0
    int GetFactionRank(const TESFaction* faction, bool isPlayer) const; // src: PC_PDB_2019 0x140da3a30
};

extern Actor* TESObjectREFR_pPlayerRefr;

namespace GuardUtils
{
    bool CheckSuspicionsVsForm(TESForm* apForm, Actor& arActor);

    // src: PC_PDB_2019 0x1406a2b30
    struct CheckSuspicionsVsFormList
    {
        Actor& actor; // src: reasoned name for the actor being checked
        bool matches; // src: reasoned name for the search result

        BSContainer::ForEachResult operator()(TESForm* form)
        {
            if (CheckSuspicionsVsForm(form, actor))
            {
                matches = true;
                return BSContainer::ForEachResult::Stop;
            }
            return BSContainer::ForEachResult::Continue;
        }
    };

    // src: PC_PDB_2019 0x1406a21a0
    bool CheckSuspicionsVsForm(TESForm* apForm, Actor& arActor)
    {
        const ENUM_FORM_ID type = apForm->GetFormType();
        switch (type)
        {
        case kFormType_Keyword:
            return arActor.HasKeyword(static_cast<BGSKeyword*>(apForm), nullptr);
        case kFormType_Faction:
        {
            const int rank = arActor.GetFactionRank(static_cast<TESFaction*>(apForm), &arActor == TESObjectREFR_pPlayerRefr);
            if (rank < 0)
                return false;
            return true;
        }
        case kFormType_NPC:
            if (arActor.GetActorBase() != apForm)
                return false;
            return true;
        default:
            break;
        }

        if (type == kFormType_List)
        {
            BGSListForm* list = static_cast<BGSListForm*>(apForm);
            CheckSuspicionsVsFormList visitor = {arActor, false};
            list->ForEachInList(visitor);
            return visitor.matches;
        }
        return false;
    }
}
}   // namespace f4m_1406a21a0

// @f4 0x1406a22c0
// GuardUtils::CheckSuspicionsVsFormList::operator()   bgsaiguardutils.cpp:43
namespace f4m_1406a22d0 {
extern "C" {
bool GuardUtils_CheckSuspicionsVsForm(void* node, void* expected);
}

// A matcher that holds a target node at +0 and records a hit at +8.
struct NodeMatcher {
    void* target;
    char matched;
};

int GuardUtils_CheckSuspicionsVsFormList_op_call(NodeMatcher* self, void* node)
{
    if (GuardUtils_CheckSuspicionsVsForm(node, self->target)) {
        self->matched = 1;
        return 0;
    }
    return 1;
}
}   // namespace f4m_1406a22d0

// @f4 0x1406a2300
// GuardUtils::FindActorToWarn::FindActorToWarn   bgsaiguardutils.cpp:188
namespace f4m_1406a2310 {
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
};

class TESBoundObject;

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    bool GetHasOwner() const;
    const NiPoint3A& GetLocation() const { return data.Location; }

    uint64_t vtable;
    uint64_t formFlags;
    uint64_t formId;
    uint64_t sourceFiles;
    uint64_t handleRefObject;
    uint64_t extraData;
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR
{
};

class TESQuest;
class PackageTarget;

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone();
    virtual void RecycleChildren();
    virtual bool IsInSameSpaceAs(TESObjectREFR* apRef);
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apRef);
    virtual bool IsRefAt(TESObjectREFR* apRef);
    virtual float GetOrientation();
    virtual const NiPoint3* GetLocationCoord() const;
};

namespace GuardUtils
{
struct FindActorToWarn
{
    FindActorToWarn(Actor& arActor, TESQuest* apQuest, TESObjectREFR* apGuardedRef, PackageTarget* apSuspiciousOf,
                    Actor* apActorAlreadyBeingWarned, IAIWorldLocation const* apWarnLocation,
                    IAIWorldLocation const* apWarnAttackLocation, IAIWorldLocation const* apAttackLocation);

    TESObjectREFR* pGuardedRef;
    Actor& rActor;
    TESQuest* pQuest;
    Actor* pActorToWarn;
    Actor* pActorAlreadyBeingWarned;
    PackageTarget* pSuspiciousOf;
    bool bOwned;
    float fAlreadyWarningActorRadius2;
    IAIWorldLocation const* pWarnLocation;
    IAIWorldLocation const* pWarnAttackLocation;
    IAIWorldLocation const* pAttackLocation;
};
} // namespace GuardUtils

struct NiPoint2
{
    float x;
    float y;

    NiPoint2(float afX, float afY) : x(afX), y(afY) {}
    float SqrDistance(const NiPoint3& arOther) const
    {
        float fDX = x - arOther.x;
        float fDY = y - arOther.y;
        return fDX * fDX + fDY * fDY;
    }
};

// src: PC_PDB_2019 0x1406a2310
GuardUtils::FindActorToWarn::FindActorToWarn(Actor& arActor, TESQuest* apQuest, TESObjectREFR* apGuardedRef,
                                             PackageTarget* apSuspiciousOf, Actor* apActorAlreadyBeingWarned,
                                             IAIWorldLocation const* apWarnLocation,
                                             IAIWorldLocation const* apWarnAttackLocation,
                                             IAIWorldLocation const* apAttackLocation)
    : pGuardedRef(apGuardedRef)
    , rActor(arActor)
    , pQuest(apQuest)
    , pActorAlreadyBeingWarned(apActorAlreadyBeingWarned)
    , pSuspiciousOf(apSuspiciousOf)
{
    this->pActorToWarn = 0;
    this->bOwned = apGuardedRef != 0 && apGuardedRef->GetHasOwner();
    this->pWarnLocation = apWarnLocation;
    this->fAlreadyWarningActorRadius2 = 0.0f;
    this->pWarnAttackLocation = apWarnAttackLocation;
    this->pAttackLocation = apAttackLocation;

    if (apActorAlreadyBeingWarned != 0 && apWarnAttackLocation != 0)
    {
        const NiPoint3* pWarnCoord = apWarnAttackLocation->GetLocationCoord();
        NiPoint2 kWarn2D(pWarnCoord->x, pWarnCoord->y);
        this->fAlreadyWarningActorRadius2 = kWarn2D.SqrDistance(this->pActorAlreadyBeingWarned->GetLocation());
    }
}
}   // namespace f4m_1406a2310

// @f4 0x1406a2600
// GuardUtils::FindActorToWarn::CheckSuspicions   bgsaiguardutils.cpp:111
namespace f4m_1406a2610 {
// src: PC_PDB_2019 0x1406a2610
// GuardUtils::FindActorToWarn::CheckSuspicions(Actor* apSuspect)

class TESObjectREFR;
class TESForm;
class Actor;
class TESQuest;
class PackageTarget;
class IAIWorldLocation;
class HandleManager;

enum PACK_TARG_TYPE {
    PACK_TARG_TYPE_NONE = 0,
    PACK_TARG_TYPE_OBJECT = 1,
    PACK_TARG_TYPE_ACTOR = 2,
    PACK_TARG_TYPE_LOCATION = 3,
    PACK_TARG_TYPE_UNKNOWN4 = 4,
    PACK_TARG_TYPE_UNKNOWN5 = 5,
    PACK_TARG_TYPE_UNKNOWN6 = 6,
    PACK_TARG_TYPE_UNKNOWN7 = 7,
    PACK_TARG_TYPE_UNKNOWN8 = 8
};

template <int N, int M> class BSUntypedPointerHandle {};

template <class T, class U>
class BSPointerHandle {
public:
    unsigned int m_bits;
};

class AITargetContext {
public:
    Actor* pActor;
    TESQuest* pQuest;
};

struct RefObj {
    void** m_vtable;
    volatile long m_refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() {}
    ~NiPointer() throw() { Release(); }
    operator T*() const throw() { return m_pObject; }

    void Release()
    {
        if (!m_pObject)
            return;
        RefObj* rc = (RefObj*)((char*)m_pObject + 0x20);
        long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            typedef void (*ReleaseFn)(RefObj*) throw();
            ((ReleaseFn)rc->m_vtable[1])(rc);
        }
    }
};

struct SmartPtr_14000ac90 { void* m_pObject; };

bool ResolveHandle_14000ac90(unsigned int const* pHandle, SmartPtr_14000ac90& aOut) throw();

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> > const& aHandle,
                                NiPointer<T>& aOut) throw()
    {
        aOut.m_pObject = 0;
        return ResolveHandle_14000ac90(
            (unsigned int const*)&aHandle, *(SmartPtr_14000ac90*)&aOut);
    }
};

class PackageTarget {
public:
    PACK_TARG_TYPE GetTargType() const throw();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
        GetRef(AITargetContext& arContext) const throw();
};

namespace GuardUtils {

bool CheckSuspicionsVsForm(TESForm* pForm, Actor& arActor) throw();

class FindActorToWarn {
public:
    TESObjectREFR* pGuardedRef;
    Actor* pActor;
    TESQuest* pQuest;
    Actor* pActorToWarn;
    Actor* pActorAlreadyBeingWarned;
    PackageTarget* pSuspiciousOf;
    bool bOwned;
    char pad34[3];
    float fAlreadyWarningActorRadius2;
    const IAIWorldLocation* pWarnLocation;
    const IAIWorldLocation* pWarnAttackLocation;
    const IAIWorldLocation* pAttackLocation;

    bool CheckSuspicions(Actor* apSuspect) throw();
};

}

extern "C" void* PackageTarget_GetTargObject(PackageTarget*) throw();
extern "C" void* PackageTarget_GetTargKeyword(PackageTarget*) throw();

bool GuardUtils::FindActorToWarn::CheckSuspicions(Actor* apSuspect)
{
    bool bResult = true;
    Actor* pActorLocal = pActor;
    TESQuest* pQuestLocal = pQuest;
    PackageTarget* pTarget = pSuspiciousOf;
    if (pTarget) {
        switch (pTarget->GetTargType()) {
        case PACK_TARG_TYPE_NONE:
        case PACK_TARG_TYPE_LOCATION:
        case PACK_TARG_TYPE_UNKNOWN4:
        case PACK_TARG_TYPE_UNKNOWN6:
        case PACK_TARG_TYPE_UNKNOWN8:
            {
                AITargetContext targContext;
                targContext.pActor = pActorLocal;
                targContext.pQuest = pQuestLocal;
                NiPointer<TESObjectREFR> sprefSuspicious;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                    pTarget->GetRef(targContext), sprefSuspicious);
                TESObjectREFR* pSuspicious = sprefSuspicious;
                bResult = (apSuspect == (Actor*)pSuspicious) || (pSuspicious == 0);
            }
            break;

        case PACK_TARG_TYPE_OBJECT:
            bResult = CheckSuspicionsVsForm((TESForm*)PackageTarget_GetTargObject(pTarget), *apSuspect);
            break;

        case PACK_TARG_TYPE_ACTOR:
            break;

        case PACK_TARG_TYPE_UNKNOWN5:
            bResult = false;
            break;

        case PACK_TARG_TYPE_UNKNOWN7:
            bResult = CheckSuspicionsVsForm((TESForm*)PackageTarget_GetTargKeyword(pTarget), *apSuspect);
            break;

        default:
            bResult = false;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_1406a2610

// @f4 0x1406a2800
// <lambda_c90b8ee36a88b09b734c74a383680d88>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a2810 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c90b8ee3_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a2810

// @f4 0x1406a2880
// <lambda_5a74b0676de0a7cecb35b44a592039cc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406a2890 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_5a74b067_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a2890

// @f4 0x1406a2930
// <lambda_e045e2eed2ea4d6214c5c8a1c5663d15>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a2940 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_e045e2ee_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406a2940

// @f4 0x1406a2950
// <lambda_e045e2eed2ea4d6214c5c8a1c5663d15>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406a2960 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_e045e2ee(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406a2960

// @f4 0x1406a29a0
// <lambda_707f830eaed4bfb722bbfb486c1541fb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406a29b0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_707f830e_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a29b0

// @f4 0x1406a29f0
// <lambda_707f830eaed4bfb722bbfb486c1541fb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406a2a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_707f830e(ManagedObject* const& object)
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
}   // namespace f4m_1406a2a00

// @f4 0x1406a2b20
// BGSListForm::ForEachInList<GuardUtils::CheckSuspicionsVsFormList>   bgslistform.h:64
namespace f4m_1406a2b30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class TESForm;
class Actor;

namespace GuardUtils
{
    bool CheckSuspicionsVsForm(TESForm* form, Actor& actor);

    struct CheckSuspicionsVsFormList
    {
        Actor* actor;
        uint8_t unknown008;
    };
}

class BGSListForm
{
public:
    void BGSListForm_ForEachInList(GuardUtils::CheckSuspicionsVsFormList& arFunc);

    uint8_t unknown000[0x20];
    struct Array
    {
        TESForm** data;
        uint8_t unknown008[0x8];
        uint32_t count;
        uint8_t unknown014[0x4];
    } ArrayOfForms;
};

void BGSListForm::BGSListForm_ForEachInList(GuardUtils::CheckSuspicionsVsFormList& arFunc)
{
    TESForm** begin = ArrayOfForms.count == 0 ? 0 : ArrayOfForms.data;
    TESForm** end = ArrayOfForms.count == 0 ? 0 : ArrayOfForms.data + ArrayOfForms.count;
    for (TESForm** it = begin; it != end; ++it)
    {
        if (GuardUtils::CheckSuspicionsVsForm(*it, *arFunc.actor))
        {
            arFunc.unknown008 = 1;
            break;
        }
    }
}
}   // namespace f4m_1406a2b30

// @f4 0x142a55a60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a55a70 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a55a70

// @f4 0x142a55a90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a55aa0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a55aa0

// @f4 0x142a55ac0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a55ad0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a55ad0

// @f4 0x142a55ad0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a55ae0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a55ae0

// @f4 0x142a55b20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a55b30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a55b30

// @f4 0x142a55b30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a55b40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Start-up initialiser: stores the reciprocal of a tuning value.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a55b40

// @f4 0x142a55b50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a55b60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a55b60

// @f4 0x142a55b70
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a55b80 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a55b80

// @f4 0x142a55b90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a55ba0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a55ba0

// @f4 0x142a55bb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a55bc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a55bc0

// @f4 0x142a55bd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a55be0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a016c4;
extern float DAT_145a016c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a016c4 = fBS2HkScaleSC_f;
	DAT_145a016c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a55be0

// @f4 0x142a55c00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a55c10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a016b4;
extern float DAT_145a016b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a016b4 = fHk2BSScaleSC;
	DAT_145a016b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a55c10

// @f4 0x142bb8150
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb8160 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bb8160() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bb8160

// @f4 0x142bb81d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bb81e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bb81e0

// @f4 0x142bb81e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb81f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bb81f0
