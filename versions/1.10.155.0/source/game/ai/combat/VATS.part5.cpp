#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"

// @f4 0x140fe77a0
// `anonymous namespace'::IncreaseCriticalCharge   vats.cpp:334
namespace f4m_140fe77b0 {
class TESForm;
class TESObjectWEAP;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;  // +08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->uiRefCount) == 0)
                delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;   // a BSTSmartPointer in the game; its release is written out in the destructor
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    uint32_t uiRefCount;  // +08
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
};

// Only the bases up to ActorValueOwner (+58) are declared.
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
};

class Actor : public TESObjectREFR
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;
class PlayerCharacter : public Actor
{
public:
    // Partial layout: the Actor and PlayerCharacter members before +D48 are placeholders (meaning unknown).
    uint64_t uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8;
    uint64_t uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118;
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    uint64_t uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178;
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8;
    uint64_t uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8;
    uint64_t uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208;
    uint64_t uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238;
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268;
    uint64_t uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298;
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint64_t uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8;
    uint64_t uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328;
    uint64_t uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358;
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388;
    uint64_t uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8;
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8;
    uint64_t uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418;
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448;
    uint64_t uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478;
    uint64_t uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0, uiUnknown4A8;
    uint64_t uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508;
    uint64_t uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568;
    uint64_t uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598;
    uint64_t uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0, uiUnknown5C8;
    uint64_t uiUnknown5D0, uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8;
    uint64_t uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628;
    uint64_t uiUnknown630, uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658;
    uint64_t uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680, uiUnknown688;
    uint64_t uiUnknown690, uiUnknown698, uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8;
    uint64_t uiUnknown6C0, uiUnknown6C8, uiUnknown6D0, uiUnknown6D8, uiUnknown6E0, uiUnknown6E8;
    uint64_t uiUnknown6F0, uiUnknown6F8, uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718;
    uint64_t uiUnknown720, uiUnknown728, uiUnknown730, uiUnknown738, uiUnknown740, uiUnknown748;
    uint64_t uiUnknown750, uiUnknown758, uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778;
    uint64_t uiUnknown780, uiUnknown788, uiUnknown790, uiUnknown798, uiUnknown7A0, uiUnknown7A8;
    uint64_t uiUnknown7B0, uiUnknown7B8, uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8;
    uint64_t uiUnknown7E0, uiUnknown7E8, uiUnknown7F0, uiUnknown7F8, uiUnknown800, uiUnknown808;
    uint64_t uiUnknown810, uiUnknown818, uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838;
    uint64_t uiUnknown840, uiUnknown848, uiUnknown850, uiUnknown858, uiUnknown860, uiUnknown868;
    uint64_t uiUnknown870, uiUnknown878, uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898;
    uint64_t uiUnknown8A0, uiUnknown8A8, uiUnknown8B0, uiUnknown8B8, uiUnknown8C0, uiUnknown8C8;
    uint64_t uiUnknown8D0, uiUnknown8D8, uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8;
    uint64_t uiUnknown900, uiUnknown908, uiUnknown910, uiUnknown918, uiUnknown920, uiUnknown928;
    uint64_t uiUnknown930, uiUnknown938, uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958;
    uint64_t uiUnknown960, uiUnknown968, uiUnknown970, uiUnknown978, uiUnknown980, uiUnknown988;
    uint64_t uiUnknown990, uiUnknown998, uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8;
    uint64_t uiUnknown9C0, uiUnknown9C8, uiUnknown9D0, uiUnknown9D8, uiUnknown9E0, uiUnknown9E8;
    uint64_t uiUnknown9F0, uiUnknown9F8, uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18;
    uint64_t uiUnknownA20, uiUnknownA28, uiUnknownA30, uiUnknownA38, uiUnknownA40, uiUnknownA48;
    uint64_t uiUnknownA50, uiUnknownA58, uiUnknownA60, uiUnknownA68, uiUnknownA70, uiUnknownA78;
    uint64_t uiUnknownA80, uiUnknownA88, uiUnknownA90, uiUnknownA98, uiUnknownAA0, uiUnknownAA8;
    uint64_t uiUnknownAB0, uiUnknownAB8, uiUnknownAC0, uiUnknownAC8, uiUnknownAD0, uiUnknownAD8;
    uint64_t uiUnknownAE0, uiUnknownAE8, uiUnknownAF0, uiUnknownAF8, uiUnknownB00, uiUnknownB08;
    uint64_t uiUnknownB10, uiUnknownB18, uiUnknownB20, uiUnknownB28, uiUnknownB30, uiUnknownB38;
    uint64_t uiUnknownB40, uiUnknownB48, uiUnknownB50, uiUnknownB58, uiUnknownB60, uiUnknownB68;
    uint64_t uiUnknownB70, uiUnknownB78, uiUnknownB80, uiUnknownB88, uiUnknownB90, uiUnknownB98;
    uint64_t uiUnknownBA0, uiUnknownBA8, uiUnknownBB0, uiUnknownBB8, uiUnknownBC0, uiUnknownBC8;
    uint64_t uiUnknownBD0, uiUnknownBD8, uiUnknownBE0, uiUnknownBE8, uiUnknownBF0, uiUnknownBF8;
    uint64_t uiUnknownC00, uiUnknownC08, uiUnknownC10, uiUnknownC18, uiUnknownC20, uiUnknownC28;
    uint64_t uiUnknownC30, uiUnknownC38, uiUnknownC40, uiUnknownC48, uiUnknownC50, uiUnknownC58;
    uint64_t uiUnknownC60, uiUnknownC68, uiUnknownC70, uiUnknownC78, uiUnknownC80, uiUnknownC88;
    uint64_t uiUnknownC90, uiUnknownC98, uiUnknownCA0, uiUnknownCA8, uiUnknownCB0, uiUnknownCB8;
    uint64_t uiUnknownCC0, uiUnknownCC8, uiUnknownCD0, uiUnknownCD8, uiUnknownCE0, uiUnknownCE8;
    uint64_t uiUnknownCF0, uiUnknownCF8, uiUnknownD00, uiUnknownD08, uiUnknownD10, uiUnknownD18;
    uint64_t uiUnknownD20, uiUnknownD28, uiUnknownD30, uiUnknownD38, uiUnknownD40;
    float fVATSCriticalCharge;     // +D48 name inferred (IncreaseCriticalCharge adds to it)
    uint32_t uiVATSCriticalCount;  // +D4C name inferred (passed to SetVATSCriticalCount)
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kModVATSCriticalFillChance = 0x6C  // name guessed from the local ffillCrit
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace GamePlayFormulas
{
    float CalculateVATSCriticalChargeReward(const ActorValueOwner& arOwner, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
}

namespace SendHUDMessage
{
    void ShowVATSCritBarFilledAnimation();
}

void IncreaseCriticalCharge_f(float afReward, bool abFillCrit);  // `anonymous namespace'::IncreaseCriticalCharge(float, bool)

extern PlayerCharacter* pPlayer;  // the player

namespace
{
    // Reasoned helper (name guessed): the player's current weapon at the default equip index.
    // The game has no out-of-line copy; the target needs a by-value inline call here.
    BGSObjectInstanceT<TESObjectWEAP> GetPlayerWeapon()
    {
        return pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    }

    // src: PC_PDB_2019 0x140fe77b0
    void IncreaseCriticalCharge()
    {
        BGSObjectInstanceT<TESObjectWEAP> weapon(GetPlayerWeapon().pObject ? GetPlayerWeapon() : pPlayer->GetUnarmedWeapon());
        float freward = GamePlayFormulas::CalculateVATSCriticalChargeReward(*pPlayer, weapon);
        float ffillCrit = 0.0f;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModVATSCriticalFillChance, pPlayer, &weapon, &pPlayer, &ffillCrit);
        float foldCharge = pPlayer->fVATSCriticalCharge;
        uint32_t uiOldCount = pPlayer->uiVATSCriticalCount;
        IncreaseCriticalCharge_f(freward, ffillCrit > 0.0f);
        if (ffillCrit > 0.0f && (pPlayer->fVATSCriticalCharge > foldCharge || pPlayer->uiVATSCriticalCount > uiOldCount))
            SendHUDMessage::ShowVATSCritBarFilledAnimation();
    }
}
}   // namespace f4m_140fe77b0

// @f4 0x140feb4f0
// `anonymous namespace'::WouldKillAllCombatantsIdentifyNearestTargetFunctor::operator()   vats.cpp:3725
namespace f4m_140feb500 {
class HandleManager;
class MagicItem;
class TESObjectCELL;
class CombatTarget;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140e140f0
    // Asks whether the spell from apCaster would kill this actor; the damage and the delay of the hit are handed
    // back through the two float references (the parameter names are reasoned).
    bool WouldSpellKill(Actor* apCaster, MagicItem* apSpell, bool abSpellFlag, float& arfDamage, float& arfDelay,
        bool abLastFlag);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// It has no destructor: the reference a lookup adds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    // src: reasoned name (the counted assignment: the new object gains a reference before the old one is let go)
    // Q14: a member function of the pointer; written out at the two places that assign the target, the old
    // pointer is read ahead of the stores that come before it.
    NiPointer& Assign(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatMember, the element of CombatGroup::MemberArray)
// src: reasoned layout (0x18 bytes by the stride of the array, the member's actor handle first)
class CombatMember
{
public:
    // src: reasoned name (the handle of the member actor, handed out as a copy)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    BSPointerHandle<Actor> hActor;              // 00
    uint32_t unk04;                             // 04
    uint64_t unk08;                             // 08
    uint64_t unk10;                             // 10
};

// src: PC_PDB_2019 (CombatGroup; the members before and after MemberArray are not used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                         // 00
    uint32_t uiGroupNum;                        // 04
    BSTArray<CombatTarget> TargetArray;         // 08
    BSTArray<CombatMember> MemberArray;         // 20
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: reasoned name (the player character)
extern "C" Actor* pPlayer;

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
// Q14: keeps the NiPointer as a member; derived from NiPointer, the looked-up pointer is kept in a register after
// the reference counts change instead of being read back from its slot.
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::WouldKillAllCombatantsIdentifyNearestTargetFunctor, a for-each
    // callback over combat groups in Game/AI/Combat/VATS.cpp)
    // src: reasoned layout (the spell, the nearest member found so far, held counted, its squared distance to the
    // player, a flag passed on to the kill test, and whether the spell would kill every member seen so far)
    struct WouldKillAllCombatantsIdentifyNearestTargetFunctor
    {
        BSContainer::ForEachResult operator()(CombatGroup* apGroup);

        MagicItem* pSpell;                      // 00
        NiPointer<Actor> spNearestTarget;       // 08
        float fNearestDistanceSq;               // 10
        bool bSpellFlag;                        // 14
        bool bWouldKillAll;                     // 15
    };

    // src: PC_PDB_2019 0x140feb500
    BSContainer::ForEachResult WouldKillAllCombatantsIdentifyNearestTargetFunctor::operator()(CombatGroup* apGroup)
    {
        // Go on with the next group unless a member survives the spell.
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i)
        {
            // Look up the member's actor; members that no longer resolve are skipped.
            // Q14: the member is bound to a reference first; looking the handle up straight from the indexed
            // element compiles to different code (the pointer is zeroed after the handle is read, not before).
            const CombatMember& member = apGroup->MemberArray[i];
            // Q14: the handle is handed over as a copy from the getter; passing the member's handle itself
            // compiles to different code (a pointer to the element is passed instead of a copy on the stack).
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(member.GetActorHandle()));
            if (spactor)
            {
                float fdamage = 0.0f;
                float fdelay = 0.0f;
                if (!spactor->WouldSpellKill(pPlayer, pSpell, bSpellFlag, fdamage, fdelay, true))
                {
                    // This member would survive: not all of them would die, so there is no target to pick.
                    // End the loop and stop the walk over the groups.
                    // Q14: the loop is ended by moving the index to the end, before the target is cleared; a break,
                    // returning kStop here, or clearing the target first compiles to different code.
                    bWouldKillAll = false;
                    i = apGroup->MemberArray.GetSize();
                    eResult = BSContainer::kStop;
                    spNearestTarget.Assign(0);
                }
                else
                {
                    // Squared distance from the player to this member.
                    __m128 vDelta = _mm_sub_ps(_mm_load_ps(&pPlayer->location.x),
                                               _mm_load_ps(&spactor->location.x));
                    // Q14: the difference is also kept as four floats; without that copy the frame is 16 bytes
                    // smaller and the locals move to other stack slots.
                    __declspec(align(16)) float afDelta[4];
                    _mm_store_ps(afDelta, vDelta);
                    __m128 vDistanceSq = _mm_mul_ss(vDelta, vDelta);
                    __m128 vY = _mm_shuffle_ps(vDelta, vDelta, 0x55);
                    vDelta = _mm_shuffle_ps(vDelta, vDelta, 0xaa);
                    vY = _mm_mul_ss(vY, vY);
                    vDelta = _mm_mul_ss(vDelta, vDelta);
                    vDistanceSq = _mm_add_ss(vDistanceSq, vY);
                    vDistanceSq = _mm_add_ss(vDistanceSq, vDelta);

                    // Keep the nearest member that would die.
                    float fDistanceSq = _mm_cvtss_f32(vDistanceSq);
                    if (fDistanceSq < fNearestDistanceSq)
                    {
                        fNearestDistanceSq = fDistanceSq;
                        spNearestTarget.Assign(spactor);
                    }
                }
            }
        }
        return eResult;
    }
}
}   // namespace f4m_140feb500

// @f4 0x140fed890
// VATSCameraContext::SetCameraTimes   vats.cpp:786
namespace f4m_140fed8a0 {
class Actor;
class TESObjectREFR;
class Projectile;
class BGSCameraPath;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;

// Shortest time a VATS camera shot stays up (0.1 in the image; a writable global).
extern float DAT_143726a38;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr);
    static void Release(T* apPtr);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class NiAVObject;
class SpellItem;

class BSIntrusiveRefCounted
{
public:
    uint32_t uiUnknown00;    // reference count (name unknown)
};

// src: PC_PDB_2019 (class VATSCommand, 304 bytes; fields up to +0x110 declared)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    uint32_t eAction;                  // +04 ActionPoints::Action
    uint32_t hTarget;                  // +08 BSPointerHandle<TESObjectREFR>
    uint32_t eLimb;                    // +0C BGSBodyPartDefs::LIMB_ENUM
    NiPointer<NiAVObject> spAimAtObj;  // +10
    uint64_t uiUnknown018;             // meaning unknown
    uint64_t uiUnknown020;             // HitData hitData occupies +20 to +100 (type not declared)
    uint64_t uiUnknown028;
    uint64_t uiUnknown030;
    uint64_t uiUnknown038;
    uint64_t uiUnknown040;
    uint64_t uiUnknown048;
    uint64_t uiUnknown050;
    uint64_t uiUnknown058;
    uint64_t uiUnknown060;
    uint64_t uiUnknown068;
    uint64_t uiUnknown070;
    uint64_t uiUnknown078;
    uint64_t uiUnknown080;
    uint64_t uiUnknown088;
    uint64_t uiUnknown090;
    uint64_t uiUnknown098;
    uint64_t uiUnknown0A0;
    uint64_t uiUnknown0A8;
    uint64_t uiUnknown0B0;
    uint64_t uiUnknown0B8;
    uint64_t uiUnknown0C0;
    uint64_t uiUnknown0C8;
    uint64_t uiUnknown0D0;
    uint64_t uiUnknown0D8;
    uint64_t uiUnknown0E0;
    uint64_t uiUnknown0E8;
    uint64_t uiUnknown0F0;
    uint64_t uiUnknown0F8;
    SpellItem* pMeleeImpactEffect;     // +100
    float fActionPointCost;            // +108
    float fMinActionTime;              // +10C
    float fActionExecuteDelay;         // +110
};

// The VATSCommand release is defined out of line in another unit.
template <>
void BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(VATSCommand* apPtr);

class BGSCameraShot
{
public:
    enum CAM_ACTION
    {
        kActionUnknown1 = 1   // value seen here; name unknown
    };

    uint64_t uiUnknown00;    // meaning unknown (form and model data up to +0x60)
    uint64_t uiUnknown08;    // meaning unknown
    uint64_t uiUnknown10;    // meaning unknown
    uint64_t uiUnknown18;    // meaning unknown
    uint64_t uiUnknown20;    // meaning unknown
    uint64_t uiUnknown28;    // meaning unknown
    uint64_t uiUnknown30;    // meaning unknown
    uint64_t uiUnknown38;    // meaning unknown
    uint64_t uiUnknown40;    // meaning unknown
    uint64_t uiUnknown48;    // meaning unknown
    uint64_t uiUnknown50;    // meaning unknown
    uint64_t uiUnknown58;    // meaning unknown
    CAM_ACTION eAction;      // +60 (name a guess)
    uint32_t uiUnknown64;    // meaning unknown
    uint32_t uiUnknown68;    // meaning unknown
    uint32_t uiUnknown6C;    // meaning unknown
    float fUnknown70;        // meaning unknown
    float fUnknown74;        // meaning unknown
    float fUnknown78;        // meaning unknown
    float fMaxTime;          // +7C (name a guess)
    float fMinTime;          // +80 (name a guess)
};

class VATSCameraContext
{
public:
    void SetCameraTimes(const NiPointer<Actor>& aspVATSAttacker, const NiPointer<TESObjectREFR>& aspVATSTarget,
                        const NiPointer<Projectile>& aspFirstProjectile,
                        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> aspCommand);
    void GetDynamicCameraTimes(float* apIntroTime, float* apActionTime, float* apOutroTime,
                               const NiPointer<Actor>& aspVATSAttacker, const NiPointer<TESObjectREFR>& aspVATSTarget,
                               const NiPointer<Projectile>& aspFirstProjectile,
                               const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand);

    BGSCameraPath* pForceCameraPath;                                                   // +00
    BGSCameraPath* pCameraPath;                                                        // +08
    BSSimpleList<BGSCameraShot*>* pCameraList;                                         // +10
    BGSCameraShot* pCamera;                                                            // +18
    ImageSpaceModifierInstanceForm* pImagespaceMod;                                    // +20
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;                            // +28
    BGSCameraShot::CAM_ACTION eCameraAction;                                           // +30
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCameraCommand;    // +38
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPreviousCommand;  // +40
    float fCameraTimer;                                                                // +48
    float fCameraMinTimer;                                                             // +4C
    float fDynamicCamCutTime;                                                          // +50
    float fDynamicCamShotTimer;                                                        // +54
    float fDynamicCamActionTime;                                                       // +58
    float fDynamicCamIntroTime;                                                        // +5C
    float fDynamicCamOutroTime;                                                        // +60
    float fNextHitFrameSec;                                                            // +64
    bool bAdvanceCameraShot;                                                           // +68
    bool bHasFollowCamera;                                                             // +69
    bool bHasHitCamera;                                                                // +6A
    bool bDynamicCameraTimes;                                                          // +6B
};

// src: PC_PDB_2019 0x140fed8a0
void VATSCameraContext::SetCameraTimes(const NiPointer<Actor>& aspVATSAttacker,
                                       const NiPointer<TESObjectREFR>& aspVATSTarget,
                                       const NiPointer<Projectile>& aspFirstProjectile,
                                       BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> aspCommand)
{
    if (pCamera && spCameraCommand)
    {
        fCameraTimer = pCamera->fMaxTime;
        float fMinTime = pCamera->fMinTime;
        if (fMinTime <= DAT_143726a38)
            fMinTime = DAT_143726a38;
        fCameraMinTimer = fMinTime;
        fDynamicCamShotTimer = 0.0f;
        fDynamicCamCutTime = -1.0f;

        if (bDynamicCameraTimes)
        {
            GetDynamicCameraTimes(&fDynamicCamIntroTime, &fDynamicCamActionTime, &fDynamicCamOutroTime,
                                  aspVATSAttacker, aspVATSTarget, aspFirstProjectile, aspCommand);

            // The shot after the current one (the first shot when there is no current one).
            BSSimpleList<BGSCameraShot*>* pNextNode = pCameraList;
            if (pCamera)
            {
                while (pNextNode && pNextNode->m_item != pCamera)
                    pNextNode = pNextNode->m_pkNext;
                if (pNextNode)
                    pNextNode = pNextNode->m_pkNext;
            }

            BGSCameraShot* pNextShot = pNextNode ? pNextNode->m_item : 0;
            if (pNextShot && pNextShot->fMaxTime != 0.0f && pNextShot->eAction != BGSCameraShot::kActionUnknown1)
            {
                float fCutTime = fDynamicCamIntroTime + pNextShot->fMaxTime;
                fDynamicCamCutTime = fCutTime < 0.0f ? 0.0f : fCutTime;
            }
            else
            {
                fDynamicCamCutTime = fDynamicCamIntroTime + fDynamicCamActionTime + fDynamicCamOutroTime;
            }

            if (pCameraList && pCamera == pCameraList->m_item)
                spCameraCommand->fActionExecuteDelay = fDynamicCamIntroTime;
        }
    }
}
}   // namespace f4m_140fed8a0
