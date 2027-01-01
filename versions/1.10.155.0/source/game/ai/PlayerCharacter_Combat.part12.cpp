#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include <type_traits>
#include <emmintrin.h>
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140efbcb0
// PlayerCharacter::UpdatePlayerCombat   playercharacter_combat.cpp:274
namespace f4m_140efbcc0 {
class ActorValueInfo;
class ActorValue {
public:
  char pad[0xd8];
  ActorValueInfo *pInfo;
};
extern ActorValue &BSTSingletonImplicit_QInstance();
class AIProcess {
public:
  void SetRegenDelay(const ActorValueInfo &arInfo, float afValue);
  void AIProcess_SetNumberGuardsArresting(bool abValue);
};
class Actor;
class CombatGroup {
public:
  char pad[0x18];
  unsigned uiTargetCount;
  void RemoveMember(Actor *apActor);
};
template <int INDEX_BITS, int AGE_BITS> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
  Untyped kHandle;
  BSPointerHandle(const BSPointerHandle &arHandle) : kHandle(arHandle.kHandle) {}
};
enum ACTOR_COMBAT_STATE { ACTOR_COMBAT_STATE_NONE };
class CombatPositionMap {
public:
  enum POSITION { POSITION_0, POSITION_1, POSITION_2 };
  void UnreservePosition(BSPointerHandle<Actor> ahActor, POSITION aePosition);
  void ReservePosition(Actor *apActor, const NiPoint3 &arLocation, POSITION aePosition);
};
class PlayerEvaluateCombatFunctor {
public:
  PlayerEvaluateCombatFunctor() : uiCount(0), uiCombatCount(0) {}
  unsigned uiCount;
  unsigned uiCombatCount;
};
class CombatManager {
public:
  template <class T> void ForEachCombatGroupMember(T &arFunctor) const;
};
struct PickRefStateChangedEvent {
  bool bA;
  bool bB;
};
template <class T> class BSTEventSource {
public:
  void Notify(const T &arEvent);
};
struct PickRefEventSource {
  char pad[0x10];
  BSTEventSource<PickRefStateChangedEvent> kSource;
};
extern PickRefEventSource *BSTGlobalEvent_EventSource_ctor(void *apStorage, void *apArg);
extern PickRefEventSource *DAT_1458d42c0;
extern char DAT_1458d42d0[];
extern char *DAT_1458cec18;
inline PickRefEventSource *GetPickRefEventSource() {
  if (!DAT_1458d42c0)
    DAT_1458d42c0 = BSTGlobalEvent_EventSource_ctor(DAT_1458d42d0, DAT_1458cec18 + 0x10);
  return DAT_1458d42c0;
}
extern CombatManager *DAT_1459d9dc8;
extern CombatPositionMap *DAT_145a5cd58;
extern BSPointerHandle<Actor> hPlayer;
class Actor {
public:
  char pad0[0xd0];
  NiPoint3 location;
  char pad1[0x300 - 0xdc];
  AIProcess *currentProcess;
  void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState);
  float GetDamagedActorValueRegenDelay(const ActorValueInfo &arInfo) const;
  void ResetRegenDelay(const ActorValueInfo &arInfo,
                       const ActorValueInfo &arDamagedInfo) {
    currentProcess->SetRegenDelay(
        arInfo, GetDamagedActorValueRegenDelay(arDamagedInfo));
  }
};
class PlayerCharacter : public Actor {
public:
  char pad2[0xc78 - 0x308];
  CombatGroup *pCombatGroup;
  char pad3[0xcb4 - 0xc80];
  float fCombatTimer;
  char pad4[0xcc4 - 0xcb8];
  unsigned uiNumberOfCombatTargets;
  char pad5[0xdff - 0xcc8];
  unsigned char bInCombat : 1;
  unsigned char bPositionReserved : 1;
  void UpdatePlayerCombat(float afDelta);
  bool EvaluateCombat() {
    PlayerEvaluateCombatFunctor functor;
    DAT_1459d9dc8->ForEachCombatGroupMember(functor);
    uiNumberOfCombatTargets = functor.uiCount;
    return functor.uiCombatCount != 0;
  }
};
// src: PC_PDB_2019 0x140efbcc0
void PlayerCharacter::UpdatePlayerCombat(float afDelta) {
  if (pCombatGroup && !pCombatGroup->uiTargetCount) {
    pCombatGroup->RemoveMember(this);
    pCombatGroup = 0;
    NotifyCombatStateChanged(ACTOR_COMBAT_STATE_NONE);
  }
  if (pCombatGroup)
    fCombatTimer += afDelta;
  else
    fCombatTimer = 0;
  if (EvaluateCombat() || (pCombatGroup && pCombatGroup->uiTargetCount)) {
    if (!bPositionReserved) {
      PickRefStateChangedEvent event = {true, true};
      GetPickRefEventSource()->kSource.Notify(event);
    }
    DAT_145a5cd58->ReservePosition(this, location, CombatPositionMap::POSITION_0);
    bPositionReserved = true;
  } else {
    if (bPositionReserved && currentProcess) {
      DAT_145a5cd58->UnreservePosition(hPlayer, CombatPositionMap::POSITION_2);
      ResetRegenDelay(*BSTSingletonImplicit_QInstance().pInfo, *BSTSingletonImplicit_QInstance().pInfo);
    }
    bPositionReserved = false;
    if (currentProcess)
      currentProcess->AIProcess_SetNumberGuardsArresting(false);
  }
}
}   // namespace f4m_140efbcc0

// @f4 0x140efbff0
// PlayerCharacter::CanUseCover   playercharacter_combat.cpp:466
namespace f4m_140efc000 {
struct PlayerCharacter;

struct PlayerCharacterVtbl
{
    char pad[0x470];
    bool (__fastcall *Is3rdPersonVisible)(PlayerCharacter*);
};

struct PlayerCharacter  // src: PC_PDB_2019 0x140efc000
{
    PlayerCharacterVtbl* vtbl;  // 0x000
    char pad1[0x12c];           // 0x008
    unsigned int weaponStateBits;  // 0x134
};

struct TESObjectWEAP
{
    char pad[0x2cf];
    char eType;  // src: PDB 1.10.155
};

struct TBO_InstanceData  // src: PDB 1.10.155
{
    virtual ~TBO_InstanceData();
    volatile long refCount;  // BSIntrusiveRefCounted
};

struct BGSObjectInstanceT_TESObjectWEAP
{
    TESObjectWEAP* pObject;           // 0x00
    TBO_InstanceData* pInstanceData;  // 0x08
};

extern unsigned BGSEquipIndex_DEFAULT;

void Actor_GetCurrentWeapon(PlayerCharacter*, BGSObjectInstanceT_TESObjectWEAP*, int);  // Actor::GetCurrentWeapon

// PlayerCharacter::CanUseCover  // src: PC_PDB_2019 0x140efc000
extern "C" bool PlayerCharacter_CanUseCover(PlayerCharacter* player)
{
    BGSObjectInstanceT_TESObjectWEAP weapon;
    Actor_GetCurrentWeapon(player, &weapon, BGSEquipIndex_DEFAULT);

    bool canUse = !player->vtbl->Is3rdPersonVisible(player)
        && weapon.pObject != nullptr
        && (weapon.pObject->eType == 7 || weapon.pObject->eType == 9)
        && (((int)(player->weaponStateBits >> 1)) & 7) >= 3;

    TBO_InstanceData* instanceData = weapon.pInstanceData;
    if (instanceData != nullptr && _InterlockedDecrement(&instanceData->refCount) == 0)
        delete instanceData;

    return canUse;
}
}   // namespace f4m_140efc000

// @f4 0x140efc070
// PlayerCharacter::UpdateCover   playercharacter_combat.cpp:474
namespace f4m_140efc080 {
extern float DAT_143729030;
extern float DAT_143729090;

struct PlayerCoverData  // src: PDB 1.10.155
{
    enum PEEK_STATE
    {
        PEEK_UP = 0,
        PEEK_DOWN
    };

    NiPoint3 CoverLocation;  // 0x00
    NiPoint3 PeekLocation;   // 0x0C
    float fPeekTimer;        // 0x18
    float fUpdateTimer;      // 0x1C
    float fBlockedTimer;     // 0x20
    int ePeekState;          // 0x24
    bool bGunBlocked;        // 0x28
};

struct PlayerCharacter;

struct PlayerCharacterVtbl
{
    char pad[0x638];
    float (__fastcall *GetHeading)(PlayerCharacter*);
};

struct PlayerCharacter  // src: PC_PDB_2019 0x140efc080
{
    PlayerCharacterVtbl* vtbl;  // 0x000
    char pad1[0xc8];            // 0x008
    NiPoint3 Location;          // 0x0d0
    char pad2[0x5bc];           // 0x0dc
    PlayerCoverData CoverData;  // 0x698
};

extern "C" {
bool PlayerCharacter_CanUseCover(PlayerCharacter*);
void PlayerCharacter_UpdateGunBlocked(PlayerCharacter*, float);
void Actor_ChangeGunState(PlayerCharacter*, int);
void BSUtilities_RotateVector(NiPoint3*, float, unsigned int);
void Actor_Move(PlayerCharacter*, float, const NiPoint3*, bool);
}

// PlayerCharacter::UpdateCover  // src: PC_PDB_2019 0x140efc080
extern "C" void PlayerCharacter_UpdateCover(PlayerCharacter* player, float afDelta)
{
    if (PlayerCharacter_CanUseCover(player))
    {
        float updateTimer = afDelta + player->CoverData.fUpdateTimer;
        player->CoverData.fUpdateTimer = updateTimer;
        if (updateTimer >= DAT_143729030)
        {
            PlayerCharacter_UpdateGunBlocked(player, updateTimer);
            player->CoverData.fUpdateTimer = 0.0f;
        }

        float peekTimer = player->CoverData.fPeekTimer;
        if (peekTimer >= 0.0f)
        {
            if (peekTimer >= DAT_143729090)
            {
                player->CoverData.fPeekTimer = -FLT_MAX;
                return;
            }

            bool peekUp = player->CoverData.ePeekState == PlayerCoverData::PEEK_UP;
            float newTimer = peekTimer + afDelta;
            player->CoverData.fPeekTimer = newTimer;
            NiPoint3* source = &player->CoverData.PeekLocation;
            if (peekUp)
                source = &player->CoverData.CoverLocation;

            float ratio = newTimer / DAT_143729090;
            if (ratio >= 1.0f)
                ratio = 1.0f;
            __m128 scale = _mm_set1_ps(ratio);

            __declspec(align(16)) NiPoint3 vec;
            vec.x = source->x - player->Location.x;
            vec.y = source->y - player->Location.y;
            vec.z = source->z - player->Location.z;
            __m128 v = _mm_mul_ps(_mm_load_ps(&vec.x), scale);
            _mm_store_ss(&vec.x, v);
            _mm_store_ss(&vec.y, _mm_shuffle_ps(v, v, 0x55));
            _mm_store_ss(&vec.z, _mm_shuffle_ps(v, v, 0xAA));

            float heading = player->vtbl->GetHeading(player);
            BSUtilities_RotateVector(&vec, heading, 2);
            Actor_Move(player, afDelta, &vec, false);
        }
    }
    else
    {
        if (player->CoverData.bGunBlocked)
        {
            Actor_ChangeGunState(player, 0);
            player->CoverData.bGunBlocked = false;
        }
        else
        {
            player->CoverData.fPeekTimer = -FLT_MAX;
        }
    }
}
}   // namespace f4m_140efc080

// @f4 0x140efcc10
// PlayerCharacter::EnterIronSights   playercharacter_combat.cpp:634
namespace f4m_140efcc20 {
class RefCounted
{
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

class KeywordList
{
public:
    virtual void Slot00();
    virtual bool HasKeyword(void* keyword, RefCounted* instance);
};

struct ActorData
{
    uint8_t unk000[0x158];
    KeywordList keywords;
};

struct LookupResult
{
    ActorData* actor;
    RefCounted* instance;

    void Release()
    {
        RefCounted* current = instance;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->Destroy(1);
    }
};

struct ActorManager
{
    LookupResult Actor_GetCurrentWeapon(uint32_t handle);
};

struct SoundGroup
{
    uint8_t unk00[0x20];
    void* sound;
};

struct TaskQueue;

extern ActorManager* pPlayer_f;
extern uint32_t BGSEquipIndex_DEFAULT;
extern TaskQueue* DAT_1459da218;
extern void* DAT_1459dbd18;
extern SoundGroup PlayerCoverSoundWeaponAIn;
extern SoundGroup PlayerCoverSoundWeaponDefaultIn;

void PlayerControls_DoAction(TaskQueue* queue, uint32_t id, uint32_t priority);
void UIUtils_PlayMenuSound(void* sound, bool play);

struct MenuState
{
    uint8_t unk000[0x6b0];
    uint32_t unk6B0;
    uint8_t unk6B4[8];
    uint32_t mode;
    bool ready;

    bool PlayerCharacter_CanUseCover();
    bool PlayerCharacter_CanEnterIronSights();
    void PlayerCharacter_EnterIronSights();
};

void MenuState::PlayerCharacter_EnterIronSights()
{
    if (!PlayerCharacter_CanUseCover())
        return;
    if (mode == 0 && (!PlayerCharacter_CanEnterIronSights() || !ready))
        return;
    if (mode == 1)
        PlayerControls_DoAction(DAT_1459da218, 0x30, 2);
    else
        unk6B0 = 0;
    LookupResult result = pPlayer_f->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    if (result.actor)
    {
        SoundGroup* group = !result.actor->keywords.HasKeyword(DAT_1459dbd18, result.instance) ? &PlayerCoverSoundWeaponDefaultIn : &PlayerCoverSoundWeaponAIn;
        UIUtils_PlayMenuSound(group->sound, true);
    }
    result.Release();
}
}   // namespace f4m_140efcc20

// @f4 0x140efcd00
// PlayerCharacter::ExitIronSights   playercharacter_combat.cpp:650
namespace f4m_140efcd10 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

enum ACTOR_STANCE { kCrouchedStance = 1 };
enum ACTOR_STANCE_MODIFIER { kUnmodifiedStance = 0 };

class ActorStance {
public:
    ActorStance(ACTOR_STANCE stance, ACTOR_STANCE_MODIFIER modifier, bool graphStance)
        : stance(static_cast<uint8_t>(stance)), modifier(static_cast<uint8_t>(modifier)), graphStance(graphStance)
    {}

private:
    uint8_t stance;
    uint8_t modifier;
    bool graphStance;
};

enum DEFAULT_OBJECT { kActionSneak = 0x30 };
class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };
};

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

extern "C" PlayerControls* DAT_1459da218;
extern "C" const float DAT_143729120;
extern "C" const float DAT_143729048;
extern "C" const float DAT_142c48d60;
extern "C" void GetLineOfFireData_f(float distance, NiPoint3& origin, NiPoint3& ray);
extern "C" float CalculatePickHitFraction_f(const NiPoint3& origin, const NiPoint3& ray, bool useWeapon);

class Actor {
public:
    float GetStanceEyeLevel(const ActorStance& stance) const;

protected:
    enum { kStanceMask = 0x3800, kSneaking = 0x800 };
    bool IsSneaking() const { return (movementState & kStanceMask) == kSneaking; }

    unsigned char beforePosition[0xd0];
    NiPoint3A position;
    unsigned char beforeMovementState[0x134 - 0xe0];
    unsigned int movementState;
};

class PlayerCharacter : public Actor {
public:
    void ExitIronSights();
    bool CanUseCover() const;
    void UpdateGunBlocked(float amount);

private:
    enum CoverState { kNoCover, kCoverCrouch };
    unsigned char beforePlayerFields[0x6a4 - 0x140];
    NiPoint3 coverPosition;
    float coverOffset;
    unsigned char beforeCoverState[8];
    CoverState coverState;
};

// src: PC_PDB_2019 0x140efcd10
void PlayerCharacter::ExitIronSights()
{
    if (!CanUseCover() || coverState == kNoCover)
        return;
    {
        const float coverX = coverPosition.x;
        const float coverY = coverPosition.y;
        const __m128 playerPosition = _mm_load_ps(&position.x);
        NiPoint3A cover(coverX, coverY, coverPosition.z);
        const __m128 delta = _mm_sub_ps(playerPosition, _mm_load_ps(&cover.x));
        const float radiusSquared = DAT_143729120 * DAT_143729120;
        const float deltaX = _mm_cvtss_f32(delta);
        const float deltaY = _mm_cvtss_f32(_mm_shuffle_ps(delta, delta, _MM_SHUFFLE(1, 1, 1, 1)));
        const float distanceSquared = deltaY * deltaY + deltaX * deltaX;
        if (!(distanceSquared >= radiusSquared)) {
            if (coverState != kCoverCrouch)
                coverOffset = 0.0f;
            else if (!IsSneaking())
                DAT_1459da218->DoAction(kActionSneak, ActionInput::kTry);
        } else if (coverState == kCoverCrouch && !IsSneaking()) {
            NiPoint3 rayOrigin;
            GetLineOfFireData_f(DAT_143729048, rayOrigin, cover);
            const ActorStance crouch(kCrouchedStance, kUnmodifiedStance, false);
            const float eyeHeight = GetStanceEyeLevel(crouch);
            const NiPoint3 crouchedOrigin = { rayOrigin.x, rayOrigin.y, eyeHeight + position.z };
            if (!(CalculatePickHitFraction_f(crouchedOrigin, cover, true) >= DAT_142c48d60))
                DAT_1459da218->DoAction(kActionSneak, ActionInput::kTry);
        }
    }
    coverState = kNoCover;
    return UpdateGunBlocked(0.0f);
}
}   // namespace f4m_140efcd10

// @f4 0x140efe5a0
// PlayerCharacter::GetAutoAimActor   playercharacter_combat.cpp:1071
namespace f4m_140efe5b0 {
class Actor;
class NiAVObject;
class TESObjectREFR;

// src: RTTI
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis(); // src: modding community

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        const long refCountMask = 0x3ff; // src: reference count bits in the handle object
        if ((_InterlockedDecrement(&refCount) & refCountMask) == 0)
            DeleteThis();
    }

private:
    volatile long refCount; // src: modding community
};

// src: reasoned names for virtual methods preceding the scene object query
template <size_t Count, class Base>
class ReferenceVirtualSlots : public ReferenceVirtualSlots<Count - 1, Base> {
    virtual void UnmappedMethod(ReferenceVirtualSlots<Count, Base>*);
};

template <class Base>
class ReferenceVirtualSlots<0, Base> : public Base {};

class BaseFormVirtuals {
protected:
    virtual ~BaseFormVirtuals();
};

// src: RTTI
class TESForm : public ReferenceVirtualSlots<73, BaseFormVirtuals> {
    void* sourceFiles; // src: modding community
    uint32_t formFlags; // src: modding community
    uint32_t formID; // src: modding community
    uint16_t inGameFlags; // src: modding community
    uint8_t formType; // src: modding community
};

// src: RTTI
class TESObjectREFR : public ReferenceVirtualSlots<66, TESForm>, public BSHandleRefObject {
public:
    virtual NiAVObject* Get3D() const; // src: modding community

private:
    std::aligned_storage<0xe0, 8>::type referenceData; // src: reference state following the handle base
};

// src: RTTI
class Actor : public TESObjectREFR {
    std::aligned_storage<0x380, 8>::type actorData; // src: Actor extent in PlayerCharacter base layout
};

// src: PC_PDB_2019 0x140efe5b0
template <class T>
class NiPointer {
    friend class PlayerCharacter;

public:
    NiPointer() : m_pObject(nullptr) {}

    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        if (previous != other.m_pObject) {
            if (other.m_pObject)
                other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140023870
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

// src: PC_PDB_2019 0x140efe5b0
class PlayerAutoAimActorEvent {
public:
    BSPointerHandle<Actor> actor; // src: actor handle stored in the event payload
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();

    Event value; // src: current event payload

private:
    BSSpinLock valueLock; // src: modding community
};

// src: PC_PDB_2019 0x140efe5b0
class AlchemyItem;
class BGSActorCellEvent;
class BGSActorDeathEvent;
class BGSNote;
class BSPathingSolution;
class DialoguePackage;
class MenuModeChangeEvent;
class MenuOpenCloseEvent;
class OtherEventEnabledEvent;
class PickRefUpdateEvent;
class PositionPlayerEvent;
class TESClass;
class TESFaction;
class TESForm;
class TESHitEvent;
class TESObjectCELL;
class TESQuestStageItem;
class TESWorldSpace;
class TeleportPath;
class UserEventEnabledEvent;
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}

// src: RTTI
template <class Event>
class BSTEventSink {
protected:
    virtual ~BSTEventSink();
};

// src: RTTI
template <class Event>
class BSTEventSource {
    std::aligned_storage<88, 8>::type eventSourceData;
};

// src: RTTI
class IMovementPlayerControlsFilter {
protected:
    virtual ~IMovementPlayerControlsFilter();
};

// src: PC_PDB_2019 0x140efe5b0
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};
struct HeapArrayLayout : BSTArrayHeapAllocator, BSTArrayBase {};
typedef std::aligned_storage<48, 8>::type HashMapLayout;
typedef std::aligned_storage<24, 8>::type PlayerCommandEventSourceLayout;
typedef std::aligned_storage<96, 8>::type PlayerTargetLocationLayout;
typedef std::aligned_storage<8, 4>::type BSSoundHandle;

// src: PC_PDB_2019 0x140efe5b0
class PlayerCharacter
    : public Actor
    , public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<MenuModeChangeEvent>
    , public BSTEventSink<UserEventEnabledEvent>
    , public BSTEventSink<OtherEventEnabledEvent>
    , public BSTEventSink<TESHitEvent>
    , public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>
    , public IMovementPlayerControlsFilter
    , public BSTEventSource<BGSActorCellEvent>
    , public BSTEventSource<BGSActorDeathEvent>
    , public BSTEventSource<PositionPlayerEvent>
    , public BSTEventSource<PickRefUpdateEvent>
{
public:
    void GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const;

private:
    BSSpinLock ActorToDisplayOnHUDLock;
    BSSpinLock QuestTargetLock;
    HashMapLayout CrimeGoldMap;
    HashMapLayout StolenItemValueMap;
    std::aligned_storage<44, 4>::type CoverData;
    BSPointerHandle<TESObjectREFR> hCommandWaitMarker;
    HashMapLayout FactionOwnerFriendsMap;
    NiPoint3A LastKnownGoodPosition;
    NiPoint3A LastKnownGoodNavmeshPosition;
    NiPoint3 BulletAutoAim;
    NiPoint3 CachedVelocity;
    HeapArrayLayout CurrentMapMarkers;
    HeapArrayLayout VelocityArray;
    HeapArrayLayout RunesCast;
    HeapArrayLayout pAnimationImageSpaceModifierA;
    HeapArrayLayout pAnimationImageSpaceInstanceA;
    HeapArrayLayout PlayerLights;
    BSSimpleList<TESQuestStageItem *> listQuestLog;
    HeapArrayLayout listObjectives;
    HashMapLayout QuestTargets;
    HashMapLayout CurrentSayOnceInfosMap;
    HashMapLayout CurrentSpeechRepeatMap;
    BSSimpleList<BSPointerHandle<TESObjectREFR>> DroppedRefList;
    std::aligned_storage<32, 8>::type RandomDoorSpaceMap;
    TESWorldSpace* pCachedWorldspace;
    NiPoint3 ExteriorPosition;
    std::aligned_storage<32, 8>::type PipboyAnimSubGraph;
    PlayerTargetLocationLayout kQueuedTargetLoc;
    PlayerTargetLocationLayout QueuedFlightLoc;
    NiPoint3A FlightGridCenter;
    BSPathingSolution* pFlightMountPathingSolution;
    const TESObjectCELL* pFlightMountPreloadCell;
    BSSoundHandle MagicFailureSound;
    HeapArrayLayout RumorTopicInfoList;
    unsigned int TestChallangeInfoID;
    DialoguePackage* pClosestConversation;
    DialoguePackage* pAIConversationRunning;
    int iNumberofStealWarnings;
    float fStealWarningTimer;
    int iNumberofPickpocketWarnings;
    float fPickPocketWarningTimer;
    uint32_t WarnToLeaveTimeStamp;
    uint32_t UsingTeleportDoorTimeStamp;
    std::aligned_storage<8, 8>::type spIronsightsDOFInstance;
    TESFaction* pCurrentPrisonFaction;
    unsigned int iJailSentence;
    std::aligned_storage<8, 8>::type spAutoAimDebugSphere;
    BGSNote* pCurrHolotape;
    BSSoundHandle soundHand;
    int iVampireFeedDetection;
    unsigned int uiMapMarkerIterator;
    BSPointerHandle<TESObjectREFR> hForceActivateRef;
    BSPointerHandle<TESObjectREFR> hLoopingActivateRef;
    unsigned int uiDialogueCameraLastSceneID;
    std::aligned_storage<180, 4>::type PlayerActionObjectsA;
    unsigned int eMostRecentAction;
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
    PlayerCommandEventSourceLayout PlayerCurrentCommandType;
    HeapArrayLayout GrabSpringA;
    NiPoint3 GrabUserRotation;
    BSPointerHandle<TESObjectREFR> hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    unsigned int uiSecondsToSleepPerUpdate;
    unsigned int uiSleepSeconds;
    std::aligned_storage<8, 8>::type sp1stPersonBipedAnim;
    std::aligned_storage<8, 8>::type sp1stPerson3D;
    NiAVObject* p1stPersonTorso;
    NiAVObject* p1stPersonEye;
    float fEyeHeight;
    float fGreetTimer;
    float fEncumberedTimer;
    float fPowerAttackTimer;
    float fAutoReloadTimer;
    float fPivotToFaceCamera;
    int ihourstosleep;
    int iAmountStolenSold;
    unsigned int uiValueStolen;
    BSPointerHandle<Actor> hLastRiddenMount;
    BSPointerHandle<Actor> hLightTarget;
    float fSortActorDistanceTimer;
    float fSitHeadingDelta;
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;
    unsigned int uiSkillTrainingsThisLevel;
    TESClass* pDefaultClass;
    unsigned int pCrimeCounts[7];
    AlchemyItem* pPendingPoison;
    unsigned __int64 iLastPlayingTimeUpdate;
    unsigned __int64 iTotalPlayingTime;
    unsigned int iCharacterSeed;
    TESForm* pLastKnownGoodLocation;
    std::aligned_storage<8, 8>::type sp1stPersonLight;
    std::aligned_storage<8, 8>::type sp3rdPersonLight;
    std::aligned_storage<8, 8>::type spPipboyLight;
    std::aligned_storage<8, 8>::type spNiPipboyLight;
    float fDropAngleMod;
    float fLastDropAngleMod;
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;
};

// src: PC_PDB_2019 0x140efe5b0
void PlayerCharacter::GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const
{
    static_assert(sizeof(Actor) == 1168, "Actor layout");
    static_assert(offsetof(PlayerCharacter, hAutoAimActor) == 3152, "Player auto-aim event layout");

    NiPointer<Actor> spautoAim;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hAutoAimActor.value.actor, spautoAim);
    Actor* autoAimActor = spautoAim;
    if (autoAimActor && autoAimActor->Get3D()) {
        Actor* previous = arAutoAimActor.m_pObject;
        if (previous != autoAimActor) {
            autoAimActor->IncRefCount();
            autoAimActor = spautoAim.m_pObject;
            arAutoAimActor.m_pObject = autoAimActor;
            if (previous) {
                previous->DecRefCount();
                autoAimActor = spautoAim.m_pObject;
            }
        }
    } else {
        Actor* previous = arAutoAimActor.m_pObject;
        if (previous) {
            arAutoAimActor.m_pObject = nullptr;
            previous->DecRefCount();
            autoAimActor = spautoAim.m_pObject;
        }
    }
    if (autoAimActor)
        autoAimActor->DecRefCount();
}
}   // namespace f4m_140efe5b0

// @f4 0x140effc90
// <lambda_33a1f69aea8228acdb78735cfe519a24>::operator()   playercharacter_combat.cpp:387
namespace f4m_140effca0 {
struct Object {
    uint32_t id;
};

struct Object2 {
    void* handle;
    struct Inner* inner;
    void* owner;
};

struct Inner {
    float value;
};

class Arr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Functor {
    Functor(void* v, void* a) : vt(v), allocator(a) {}
    void* vt;
    void* allocator;
};

extern unsigned char DAT_142c4a948[];
extern unsigned char ShouldDisplayHUDMarker_f(void* a, void* b, float c);

unsigned int lambda_33a1f69a_op_call(Object2* a, Object* b)
{
    uint32_t tmp = b->id;
    if (ShouldDisplayHUDMarker_f(&tmp, a->handle, a->inner->value)) {
        Arr* arr = (Arr*)((uint8_t*)a->owner + 0xc80);
        uint32_t index = arr->AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&Functor((void*)DAT_142c4a948, arr), arr->capacity, 4);
        if (index != (uint32_t)-1) {
            uint32_t* slot = (uint32_t*)arr->data + index;
            if (slot) {
                *slot = b->id;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140effca0

// @f4 0x140effd20
// `anonymous namespace'::GetLineOfFireData   playercharacter_combat.cpp:417
namespace f4m_140effd30 {
struct VATSData {
    char unknown00[0x40];
    int32_t eMode;
};

struct VATS {
    VATSData* pData;
};

struct PlayerCharacter;
typedef float (*GetEyeLevelFn)(PlayerCharacter*);

struct PlayerCharacter {
    void** vtable;
    char unknown08[0xd0 - 8];
    NiPoint3 location;  // +0xd0

    float GetEyeLevel() { return ((GetEyeLevelFn)vtable[0x6e8 / 8])(this); }
};

struct NiCamera;

struct WorldRoot {
    char unknown00[0x140];
    NiCamera* spCamera;
};

extern "C" VATS DAT_1458e2a30;
extern "C" WorldRoot* Main_spWorldRoot;
extern "C" PlayerCharacter* pPlayer_f;

extern "C" void Actor_GetAimVector(PlayerCharacter* pActor, NiPoint3& arAimVector);
extern "C" void NiCamera_ViewPointToRay(NiCamera* pCamera, float fX, float fY, NiPoint3& arOrigin, NiPoint3& arDirection);

// GetLineOfFireData
void GetLineOfFireData_f(float afDistance, NiPoint3& arLocation, NiPoint3& arVector)
{
    if (DAT_1458e2a30.pData->eMode != 0) {
        Actor_GetAimVector(pPlayer_f, arVector);
        arLocation = pPlayer_f->location;
        arLocation.z = pPlayer_f->GetEyeLevel() + arLocation.z;
    } else {
        NiCamera_ViewPointToRay(Main_spWorldRoot->spCamera, 0.0f, 0.0f, arLocation, arVector);
        PlayerCharacter* pPlayer = pPlayer_f;
        arLocation.z = pPlayer->GetEyeLevel() + pPlayer->location.z;
    }
    arVector.x = afDistance * arVector.x;
    arVector.y = afDistance * arVector.y;
    arVector.z = afDistance * arVector.z;
}
}   // namespace f4m_140effd30

// @f4 0x140effe10
// `anonymous namespace'::CalculatePickHitFraction   playercharacter_combat.cpp:440
namespace f4m_140effe20 {
class BGSProjectile;
class TESAmmo;
class TESFile;
class Actor;
class BGSEquipIndex;
template <class T> class BGSObjectInstanceT;

// src: PC_PDB_2019 0x140effe20
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        NiPoint3 sum = {x + rhs.x, y + rhs.y, z + rhs.z};
        return sum;
    }
};

// src: reasoned from form layout and the actor form ID
enum ENUM_FORM_ID : uint8_t {
    kActorReference = 0x41
};

class TESForm {
public:
    void** virtualFunctions;
    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

// src: PC_PDB_2019 0x14040f520
class TESObjectREFR : public TESForm {
};

// src: reasoned from intrusive reference release
class TBO_InstanceData {
public:
    __declspec(nothrow) virtual ~TBO_InstanceData() throw();

    volatile long refCount;
};

// src: PC_PDB_2019 0x14034c870
class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : public TBO_InstanceData {
        std::aligned_storage<0x58, 8>::type weaponAttributes;
        TESAmmo* ammo;
    };

    std::aligned_storage<0x178, 8>::type weaponFormComponents;
    InstanceData weaponData;

    __declspec(nothrow) BGSProjectile* GetProjectile(const TESAmmo* ammo, const InstanceData* instanceData) const throw();

    __declspec(nothrow) BGSProjectile* GetProjectile(const InstanceData* instanceData) const
    {
        return GetProjectile(instanceData ? instanceData->ammo : weaponData.ammo, instanceData);
    }
};

// src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance {
public:
    __declspec(nothrow) BGSObjectInstance(TESForm* form, TBO_InstanceData* instanceData) throw();
    __declspec(nothrow) BGSObjectInstance(const BGSObjectInstance& other) throw();

    __declspec(nothrow) ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            delete data;
        }
    }

    TESForm* object;
    TBO_InstanceData* instanceData;

protected:
    BGSObjectInstance() {}
};

// src: PC_PDB_2019 0x140dffd00
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    __declspec(nothrow) BGSObjectInstanceT(T* form, TBO_InstanceData* instanceData)
        throw() : BGSObjectInstance(form, instanceData)
    {
    }

    BGSObjectInstanceT(const Actor* actor, BGSEquipIndex equipIndex);

    T* GetObject() const { return static_cast<T*>(object); }
};

// src: PC_PDB_2019 0x140dffd00
class BGSEquipIndex {
public:
    unsigned int index;
};

class Actor : public TESObjectREFR {
public:
    __declspec(nothrow) bool GetHostileToActor(Actor* actor) throw();

    // src: PC_PDB_2019 0x14040f520
    __declspec(nothrow) bool IsDead(bool checkDying) const throw()
    {
        typedef bool (*IsDeadFunction)(const Actor*, bool);
        const unsigned int isDeadSlot = 192;
        return reinterpret_cast<IsDeadFunction>(virtualFunctions[isDeadSlot])(this, checkDying);
    }
};

// src: PC_PDB_2019 0x1410b0dc0 and 0x1410b16a0
class CombatUtilities {
public:
    static __declspec(nothrow) bool CalculateProjectileLOS(Actor* actor, BGSProjectile* projectile, float maxDistance,
                                       const NiPoint3& start, const NiPoint3& end, NiPoint3* hitLocation,
                                       TESObjectREFR** hitRef, float* hitFraction) throw();
    static __declspec(nothrow) bool CalculateMovementLOS(Actor& actor, const NiPoint3& start, const NiPoint3& end,
                                     NiPoint3* hitLocation, TESObjectREFR** hitRef, float* hitFraction) throw();
};

// src: PC_PDB_2019 0x140dffd00
__declspec(nothrow) void Actor_GetCurrentWeapon(const Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* weapon,
                                    BGSEquipIndex equipIndex);

template <>
__declspec(nothrow) inline BGSObjectInstanceT<TESObjectWEAP>::BGSObjectInstanceT(
    const Actor* actor, BGSEquipIndex equipIndex)
{
    Actor_GetCurrentWeapon(actor, this, equipIndex);
}

extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern Actor* pPlayer_f;

namespace {

// src: PC_PDB_2019 0x140effe20
float CalculatePickHitFraction(const NiPoint3& arLocation, const NiPoint3& arVector, bool abProjectileLOS) throw()
{
    typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;
    WeaponInstance weapon =
        abProjectileLOS ? WeaponInstance(pPlayer_f, BGSEquipIndex_DEFAULT)
                        : WeaponInstance(nullptr, nullptr);
    BGSProjectile* projectile =
        weapon.GetObject() ? weapon.GetObject()->GetProjectile(
                                 static_cast<const TESObjectWEAP::InstanceData*>(weapon.instanceData))
                           : nullptr;

    TESObjectREFR* phitRef = nullptr;
    float result = 1.0f;
    float fhitFraction = result;
    bool clearLOS;
    if (abProjectileLOS) {
        clearLOS = CombatUtilities::CalculateProjectileLOS(pPlayer_f, projectile, FLT_MAX,
                                                           arLocation, arLocation + arVector,
                                                           nullptr, &phitRef, &fhitFraction);
    } else {
        clearLOS = CombatUtilities::CalculateMovementLOS(*pPlayer_f, arLocation,
                                                         arLocation + arVector, nullptr, &phitRef,
                                                         &fhitFraction);
    }

    Actor* hitActor = nullptr;
    if (phitRef && phitRef->formType == kActorReference) {
        hitActor = static_cast<Actor*>(phitRef);
    }
    if (clearLOS || !hitActor || (!hitActor->IsDead(false) && !hitActor->GetHostileToActor(pPlayer_f))) {
        result = fhitFraction;
    }
    return result;
}

}
}   // namespace f4m_140effe20

// @f4 0x140f00080
// `anonymous namespace'::PlayCoverSound   playercharacter_combat.cpp:518
namespace f4m_140f00090 {
extern "C" void Actor_GetCurrentWeapon(void* a, void** out, uint32_t c);
extern "C" void UIUtils_PlayMenuSound(void* a, uint8_t b);
extern "C" uint32_t BGSEquipIndex_DEFAULT;
extern "C" void* pPlayer_f;
extern "C" void* DAT_1459dbd18;
extern "C" uint8_t PlayerCoverSoundWeaponAIn;
extern "C" uint8_t PlayerCoverSoundWeaponAOut;
extern "C" uint8_t PlayerCoverSoundWeaponDefaultIn;
extern "C" uint8_t PlayerCoverSoundWeaponDefaultOut;

struct RefCounted_140f00090 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void PlayCoverSound_f(uint8_t flag)
{
    void* out[2];
    Actor_GetCurrentWeapon(pPlayer_f, out, BGSEquipIndex_DEFAULT);
    void* ptr = out[0];
    if (ptr != nullptr) {
        void* r8 = out[1];
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(ptr) + 0x158);
        bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl[1])(reinterpret_cast<uint8_t*>(ptr) + 0x158, DAT_1459dbd18, r8);
        uint8_t* rax;
        uint8_t* rcx;
        if (r) {
            rax = &PlayerCoverSoundWeaponAIn;
            rcx = &PlayerCoverSoundWeaponAOut;
        } else {
            rax = &PlayerCoverSoundWeaponDefaultIn;
            rcx = &PlayerCoverSoundWeaponDefaultOut;
        }
        if (flag != 0) {
            rcx = rax;
        }
        void* target = *reinterpret_cast<void**>(rcx + 0x20);
        UIUtils_PlayMenuSound(target, 1);
    }
    RefCounted_140f00090* rc = static_cast<RefCounted_140f00090*>(out[1]);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
}
}   // namespace f4m_140f00090

// @f4 0x140f00550
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_33a1f69aea8228acdb78735cfe519a24> >   bstarray.h:700
namespace f4m_140f00560 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f00560Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Actor;

// An untyped handle.  src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
class Unknown140f00560UntypedHandle {
public:
    Unknown140f00560UntypedHandle(const Unknown140f00560UntypedHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
class Unknown140f00560Handle : public Unknown140f00560UntypedHandle {
};

// ShouldDisplayHUDMarker (anonymous namespace).  src: PC_PDB_2019 0x140effb60
bool ShouldDisplayHUDMarker_f(Unknown140f00560Handle ahActor, const NiPoint3& arPlayerPos, float aCompassDistSquare);

// A position in the array.
class Unknown140f00560Iterator {
public:
    explicit Unknown140f00560Iterator(Unknown140f00560Handle* item) : item(item) {}
    Unknown140f00560Handle*& Get() { return item; }
    Unknown140f00560Handle& operator*() const { return *item; }
    Unknown140f00560Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140f00560Iterator& other) const { return item != other.item; }

    Unknown140f00560Handle* item;
};

// A BSTArray<BSPointerHandle<Actor> > on the heap allocator.  src: PC_PDB_2019 0x140f00560
class Unknown140f00560Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f00560Iterator begin()
    {
        Unknown140f00560Handle* first = nullptr;
        if (size) {
            first = static_cast<Unknown140f00560Handle*>(data);
        }
        return Unknown140f00560Iterator(first);
    }
    Unknown140f00560Iterator end()
    {
        Unknown140f00560Handle* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140f00560Handle*>(data) + size;
        }
        return Unknown140f00560Iterator(last);
    }

    void Add(const Unknown140f00560Handle& item)
    {
        Unknown140f00560Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140f00560Handle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140f00560Handle*>(data) + index) Unknown140f00560Handle(item);
        }
    }

    struct Lambda;
    // Visits every handle with the HUD marker lambda.  src: PC_PDB_2019 0x140f00560
    BSContainer::ForEachResult BSTArray_ForEach(const Lambda& functor);
};

// The player.  src: PC_PDB_2019 PlayerCharacter (ActorsToDisplayOnTheHUDArray at 0xc80)
class PlayerCharacter {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4a0;
    void* unk4a8;
    void* unk4b0;
    void* unk4b8;
    void* unk4c0;
    void* unk4c8;
    void* unk4d0;
    void* unk4d8;
    void* unk4e0;
    void* unk4e8;
    void* unk4f0;
    void* unk4f8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5a0;
    void* unk5a8;
    void* unk5b0;
    void* unk5b8;
    void* unk5c0;
    void* unk5c8;
    void* unk5d0;
    void* unk5d8;
    void* unk5e0;
    void* unk5e8;
    void* unk5f0;
    void* unk5f8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    void* unk698;
    void* unk6a0;
    void* unk6a8;
    void* unk6b0;
    void* unk6b8;
    void* unk6c0;
    void* unk6c8;
    void* unk6d0;
    void* unk6d8;
    void* unk6e0;
    void* unk6e8;
    void* unk6f0;
    void* unk6f8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* unk738;
    void* unk740;
    void* unk748;
    void* unk750;
    void* unk758;
    void* unk760;
    void* unk768;
    void* unk770;
    void* unk778;
    void* unk780;
    void* unk788;
    void* unk790;
    void* unk798;
    void* unk7a0;
    void* unk7a8;
    void* unk7b0;
    void* unk7b8;
    void* unk7c0;
    void* unk7c8;
    void* unk7d0;
    void* unk7d8;
    void* unk7e0;
    void* unk7e8;
    void* unk7f0;
    void* unk7f8;
    void* unk800;
    void* unk808;
    void* unk810;
    void* unk818;
    void* unk820;
    void* unk828;
    void* unk830;
    void* unk838;
    void* unk840;
    void* unk848;
    void* unk850;
    void* unk858;
    void* unk860;
    void* unk868;
    void* unk870;
    void* unk878;
    void* unk880;
    void* unk888;
    void* unk890;
    void* unk898;
    void* unk8a0;
    void* unk8a8;
    void* unk8b0;
    void* unk8b8;
    void* unk8c0;
    void* unk8c8;
    void* unk8d0;
    void* unk8d8;
    void* unk8e0;
    void* unk8e8;
    void* unk8f0;
    void* unk8f8;
    void* unk900;
    void* unk908;
    void* unk910;
    void* unk918;
    void* unk920;
    void* unk928;
    void* unk930;
    void* unk938;
    void* unk940;
    void* unk948;
    void* unk950;
    void* unk958;
    void* unk960;
    void* unk968;
    void* unk970;
    void* unk978;
    void* unk980;
    void* unk988;
    void* unk990;
    void* unk998;
    void* unk9a0;
    void* unk9a8;
    void* unk9b0;
    void* unk9b8;
    void* unk9c0;
    void* unk9c8;
    void* unk9d0;
    void* unk9d8;
    void* unk9e0;
    void* unk9e8;
    void* unk9f0;
    void* unk9f8;
    void* unka00;
    void* unka08;
    void* unka10;
    void* unka18;
    void* unka20;
    void* unka28;
    void* unka30;
    void* unka38;
    void* unka40;
    void* unka48;
    void* unka50;
    void* unka58;
    void* unka60;
    void* unka68;
    void* unka70;
    void* unka78;
    void* unka80;
    void* unka88;
    void* unka90;
    void* unka98;
    void* unkaa0;
    void* unkaa8;
    void* unkab0;
    void* unkab8;
    void* unkac0;
    void* unkac8;
    void* unkad0;
    void* unkad8;
    void* unkae0;
    void* unkae8;
    void* unkaf0;
    void* unkaf8;
    void* unkb00;
    void* unkb08;
    void* unkb10;
    void* unkb18;
    void* unkb20;
    void* unkb28;
    void* unkb30;
    void* unkb38;
    void* unkb40;
    void* unkb48;
    void* unkb50;
    void* unkb58;
    void* unkb60;
    void* unkb68;
    void* unkb70;
    void* unkb78;
    void* unkb80;
    void* unkb88;
    void* unkb90;
    void* unkb98;
    void* unkba0;
    void* unkba8;
    void* unkbb0;
    void* unkbb8;
    void* unkbc0;
    void* unkbc8;
    void* unkbd0;
    void* unkbd8;
    void* unkbe0;
    void* unkbe8;
    void* unkbf0;
    void* unkbf8;
    void* unkc00;
    void* unkc08;
    void* unkc10;
    void* unkc18;
    void* unkc20;
    void* unkc28;
    void* unkc30;
    void* unkc38;
    void* unkc40;
    void* unkc48;
    void* unkc50;
    void* unkc58;
    void* unkc60;
    void* unkc68;
    void* unkc70;
    void* unkc78;
    Unknown140f00560Array ActorsToDisplayOnTheHUDArray;
};

// The lambda's captures: the player position, the compass distance and the player.
struct Unknown140f00560Array::Lambda {
    const NiPoint3* pPlayerPos;
    const float* pCompassDistSquare;
    PlayerCharacter* pPlayer;

    BSContainer::ForEachResult operator()(Unknown140f00560Handle hActor) const
    {
        const float& fDist = *pCompassDistSquare;
        if (ShouldDisplayHUDMarker_f(hActor, *pPlayerPos, fDist)) {
            pPlayer->ActorsToDisplayOnTheHUDArray.Add(hActor);
        }
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult Unknown140f00560Array::BSTArray_ForEach(const Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown140f00560Handle& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140f00560

// @f4 0x140f00790
// CombatManager::ForEachCombatGroupMember<PlayerEvaluateCombatFunctor>   combatmanager.h:136
namespace f4m_140f007a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found;
    __int64 copy;
};

extern void* pPlayer_f;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void PlayerEvaluateCombatFunctor_op_call(void*, void*);
bool CombatGroup_IsTarget(void*, void*);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

static inline bool AcceptGroup(__int64 a1, __int64 group)
{
    if (!CombatGroup_IsTarget((void*)group, pPlayer_f)) {
        return false;
    }
    *(int*)((char*)a1 + 4) += *(int*)((char*)group + 0x30);
    return *(uint32_t*)((char*)group + 0x98) <= 0;
}

void CombatManager_ForEachCombatGroupMember(__int64 a0, __int64 a1)
{
    uint32_t i = 0;
    if (0 < *(uint16_t*)((char*)a0 + 0x1a)) {
        do {
            __int64* arr = *(__int64**)((char*)a0 + 0x10);
            __int64 group = arr[i];
            if (group != 0) {
                if (AcceptGroup(a1, group)) {
                    uint32_t j = 0;
                    if (*(uint32_t*)((char*)group + 0x30) > j) {
                        do {
                            __int64 members = *(__int64*)((char*)group + 0x20);
                            uint32_t handle = *(uint32_t*)((char*)members + (__int64)j * 0x18);
                            int64_t spmember = GetSmartPointer(handle);
                            if (spmember != 0) {
                                PlayerEvaluateCombatFunctor_op_call((void*)a1, (void*)spmember);
                                __int64 ref = spmember + 0x20;
                                long n = _InterlockedDecrement((long*)((char*)ref + 8));
                                if ((n & 0x3ff) == 0) {
                                    ((vc0*)ref)->s1();
                                }
                            }
                            j++;
                        } while (j < *(uint32_t*)((char*)group + 0x30));
                    }
                }
            }
            i++;
        } while (i < *(uint16_t*)((char*)a0 + 0x1a));
    }
}
}   // namespace f4m_140f007a0

// @f4 0x140f00b00
// PlayerMagnetismUtil::ActorTargetFinder::~ActorTargetFinder
namespace f4m_140f00b10 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void PlayerMagnetismUtil_ActorTargetFinder_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_140f00b10

// @f4 0x142aabd70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142aabd80 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aabd80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aabd80

// @f4 0x142aabe00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aabe10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aabe10

// @f4 0x142aabe10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aabe20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aabe20

// @f4 0x142be3ad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be3ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be3ae0

// @f4 0x142be3ae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be3af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be3af0
