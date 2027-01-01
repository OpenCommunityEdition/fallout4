#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstimer.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanagerdef.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actordef.h"
#include "game/ai/aitimer.h"
#include "game/gameenums.h"
#include "game/interface/hud/xpchangedata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/packagedefs.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/movement/imovementplayercontrols.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgscharactertintdef.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/bgsscenedefs.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class ActiveEffect;
class Actor;
class ActorValueInfo;
class AimModel;
extern BSTimer appTimer;
extern SettingT<GameSettingCollection> fPlayerFireWeaponEvent;

class AlchemyItem;
class BGSConstructibleObject;
class BGSEquipIndex;
class BGSHeadPart;
class BGSInstancedQuestObjective;
class BGSInventoryItem;
class BGSLoadFormBuffer;
class BGSLocation;
class BGSNote;
class BGSObjectInstance;
class BGSQuestObjective;
class BGSSaveFormBuffer;
class BGSScene;
class BGSSoundCategory;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class BGSTextureSet;
class BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BSFixedString;
class BSFlattenedBoneTree;
class BSLight;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class BipedAnim;
class CombatGroup;
class Crime;
class DialoguePackage;
class DoorTeleportData;
class EffectSetting;
class EquippedItem;
class ExtraDataList;
class GrenadeProjectile;
class ImageSpaceModifierInstanceDOF;
class ImageSpaceModifierInstanceForm;
class InventoryUserUIInterfaceEntry;
class ItemChange;
class MagicItem;
class MapMarkerData;
class MenuModeChangeEvent;
class MenuOpenCloseEvent;
class MovementMessageActorCollision;
class MovementMessageNewPath;
class NiAVObject;
class NiLight;
class NiNode;
class OtherEventEnabledEvent;
class PackageLocation;
class PlayerAutoAimActorEvent;
class PlayerCommandTypeEvent;
class Projectile;
class QuestTargetArray;
class TESActionData;
class TESAmmo;
class TESBoundObject;
class TESClass;
class TESContainer;
class TESFaction;
class TESForm;
class TESFurniture;
class TESHitEvent;
class TESImageSpaceModifier;
class TESNPC;
class TESObject;
class TESObjectCELL;
class TESObjectDOOR;
class TESObjectREFR;
class TESQuest;
class TESQuestStageItem;
class TESRace;
class TESTopicInfo;
class TESWorldSpace;
class TeleportPath;
class UserEventEnabledEvent;
class bhkCharacterController;
class hknpBSMouseSpringAction;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
struct BGSActorCellEvent;
struct BGSActorDeathEvent;
struct BGSBehaviorRootData;
struct BSAnimationUpdateData;
struct CrimeGoldStruct;
struct FriendshipFactionsStruct;
struct MovementData;
struct PLAYER_TARGET_LOC;
struct PickRefUpdateEvent;
struct PlayerCoverData;
struct PositionPlayerEvent;
struct SayOnceTimeStampStruct;
struct StolenItemValueStruct;
struct SubgraphHandle;
struct hknpBodyId;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BGSObjectInstanceT;
template <class T> class BSPointerHandleSmartPointer;
template <class T> class BSScrapArray;
template <class T> class hkRefPtr;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
template <int T> class BSStaticStringT;
namespace BGSCharacterTint { class Entries; class Entry; }
namespace BGSInventoryListEvent { struct Event; }
namespace BobbleheadCollected { struct Event; }
namespace Bounty { struct Event; }
namespace ChestLooted { struct Event; }
namespace CorpseEaten { struct Event; }
namespace CustomMarkerUpdate { struct Event; }
namespace DaysJailed { struct Event; }
namespace FatmanDeaths { struct Event; }
namespace FinePaid { struct Event; }
namespace FusionCoreConsumed { struct Event; }
namespace FusionCoreEjected { struct Event; }
namespace HolotapeStateChanged { struct Event; }
namespace InvestmentMade { struct Event; }
namespace ItemCrafted { struct Event; }
namespace ItemPickpocketed { struct Event; }
namespace ItemSteal { struct Event; }
namespace JailEscape { struct Event; }
namespace Jailing { struct Event; }
namespace JunkItemFound { struct Event; }
namespace LevelIncrease { struct Event; }
namespace LocationMarkerArrayUpdate { struct Event; }
namespace MineDisarmed { struct Event; }
namespace MysteriousStrangerVisits { struct Event; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace PlayerAddicted { struct Event; }
namespace PlayerDifficultySettingChanged { struct Event; }
namespace PlayerInDialogueChanged { struct Event; }
namespace PlayerLifeStateChanged { struct Event; }
namespace PoisonedWeapon { struct Event; }
namespace RelationshipChange { struct Event; }
namespace RicochetHit { struct Event; }
namespace SandmanKill { struct Event; }
namespace SpeechChallengeSucceeded { struct Event; }
namespace TerminalHacked { struct Event; }
namespace TravelMarkerStateChange { struct Event; }
namespace WeaponAttack { struct Event; }

class PlayerCommandTypeEvent : public BSTValueEvent<COMMAND_TYPE> {
public:
    PlayerCommandTypeEvent(COMMAND_TYPE aValue) : BSTValueEvent<COMMAND_TYPE>(aValue) {}
    PlayerCommandTypeEvent(BSTValueEventFlag aValue) {}
};

class PlayerAutoAimActorEvent : public BSTValueEvent<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > {
public:
    PlayerAutoAimActorEvent(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &arValue)
        : BSTValueEvent<BSPointerHandle<Actor> >(arValue) {}
    PlayerAutoAimActorEvent(BSTValueEventFlag arValue) {}
};

struct SayOnceTimeStampStruct {
    SayOnceTimeStampStruct() : uiDate(0), fHour(0.0f) {}
    unsigned int uiDate;  // 0x0
    float fHour;  // 0x4
};

namespace BobbleheadCollected {

struct Event {
    Event(const BobbleheadCollected::Event &);
    Event() {}
    BobbleheadCollected::Event & operator=(const BobbleheadCollected::Event &);
};

}  // namespace BobbleheadCollected

namespace Bounty {

struct Event {
    Event(const Bounty::Event &);
    Event(const TESFaction * apInFaction, int aiCurrentBounty, int aiOldBounty)
        : pInFaction(apInFaction), iCurrentBounty(aiCurrentBounty), iOldBounty(aiOldBounty) {}
    Bounty::Event & operator=(const Bounty::Event &);
    const TESFaction * pInFaction;  // 0x0
    int iCurrentBounty;  // 0x8
    int iOldBounty;  // 0xc
};

}  // namespace Bounty

namespace ChestLooted {

struct Event {
    Event(const ChestLooted::Event & ahChest);
    Event(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahChest) : hChest(ahChest) {}
    ChestLooted::Event & operator=(const ChestLooted::Event &);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hChest;  // 0x0
};

}  // namespace ChestLooted

namespace CorpseEaten {

struct Event {
    Event(const CorpseEaten::Event &);
    Event() {}
    CorpseEaten::Event & operator=(const CorpseEaten::Event &);
};

}  // namespace CorpseEaten

namespace CustomMarkerUpdate {

struct Event {
    Event(const CustomMarkerUpdate::Event &);
    Event() {}
    CustomMarkerUpdate::Event & operator=(const CustomMarkerUpdate::Event &);
};

}  // namespace CustomMarkerUpdate

namespace DaysJailed {

struct Event {
    Event(const DaysJailed::Event & aDays);
    Event(int aDays) : Days(aDays) {}
    DaysJailed::Event & operator=(const DaysJailed::Event &);
    int Days;  // 0x0
};

}  // namespace DaysJailed

namespace FatmanDeaths {

struct Event {
    Event(const FatmanDeaths::Event & apVictim);
    Event(Actor * apVictim) : pVictim(apVictim) {}
    FatmanDeaths::Event & operator=(const FatmanDeaths::Event &);
    Actor * pVictim;  // 0x0
};

}  // namespace FatmanDeaths

namespace FinePaid {

struct Event {
    Event(const FinePaid::Event & aFineAmount);
    Event(unsigned int aFineAmount) : FineAmount(aFineAmount) {}
    FinePaid::Event & operator=(const FinePaid::Event &);
    unsigned int FineAmount;  // 0x0
};

}  // namespace FinePaid

namespace FusionCoreConsumed {

struct Event {
    Event(const FusionCoreConsumed::Event &);
    Event() {}
    FusionCoreConsumed::Event & operator=(const FusionCoreConsumed::Event &);
};

}  // namespace FusionCoreConsumed

namespace FusionCoreEjected {

struct Event {
    Event(const FusionCoreEjected::Event &);
    Event() {}
    FusionCoreEjected::Event & operator=(const FusionCoreEjected::Event &);
};

}  // namespace FusionCoreEjected

namespace HolotapeStateChanged {

struct Event {
    Event(const HolotapeStateChanged::Event &);
    Event() {}
    HolotapeStateChanged::Event & operator=(const HolotapeStateChanged::Event &);
};

}  // namespace HolotapeStateChanged

namespace InvestmentMade {

struct Event {
    Event(const InvestmentMade::Event &);
    Event() {}
    InvestmentMade::Event & operator=(const InvestmentMade::Event &);
};

}  // namespace InvestmentMade

namespace ItemCrafted {

struct Event {
    Event(const ItemCrafted::Event &);
    Event(const TESFurniture * apWorkbench, const BGSConstructibleObject * apRecipe) : pWorkbench(apWorkbench), pRecipe(apRecipe) {}
    ItemCrafted::Event & operator=(const ItemCrafted::Event &);
    const TESFurniture * pWorkbench;  // 0x0
    const BGSConstructibleObject * pRecipe;  // 0x8
};

}  // namespace ItemCrafted

namespace ItemPickpocketed {

struct Event {
    Event(const ItemPickpocketed::Event &);
    Event(const Actor * apPickpocket, const Actor * apVictim, bool abFirstItemTaken)
        : pPickpocket(apPickpocket), pVictim(apVictim), bFirstItemTaken(abFirstItemTaken) {}
    ItemPickpocketed::Event & operator=(const ItemPickpocketed::Event &);
    const Actor * pPickpocket;  // 0x0
    const Actor * pVictim;  // 0x8
    bool bFirstItemTaken;  // 0x10
};

}  // namespace ItemPickpocketed

namespace ItemSteal {

struct Event {
    Event(const ItemSteal::Event & auiNumStolen);
    Event(unsigned int auiNumStolen) : uiNumStolen(auiNumStolen) {}
    ItemSteal::Event & operator=(const ItemSteal::Event &);
    unsigned int uiNumStolen;  // 0x0
};

}  // namespace ItemSteal

namespace JailEscape {

struct Event {
    Event(const JailEscape::Event &);
    Event() {}
    JailEscape::Event & operator=(const JailEscape::Event &);
};

}  // namespace JailEscape

namespace Jailing {

struct Event {
    Event(const Jailing::Event &);
    Event() {}
    Jailing::Event & operator=(const Jailing::Event &);
};

}  // namespace Jailing

namespace JunkItemFound {

struct Event {
    Event(const JunkItemFound::Event & aAmount);
    Event(unsigned int aAmount) : Amount(aAmount) {}
    JunkItemFound::Event & operator=(const JunkItemFound::Event &);
    unsigned int Amount;  // 0x0
};

}  // namespace JunkItemFound

namespace LevelIncrease {

struct Event {
    Event(const LevelIncrease::Event & auiNewLevel);
    Event(unsigned int auiNewLevel) : uiNewLevel(auiNewLevel) {}
    LevelIncrease::Event & operator=(const LevelIncrease::Event &);
    unsigned int uiNewLevel;  // 0x0
};

}  // namespace LevelIncrease

namespace LocationMarkerArrayUpdate {

struct Event {
    Event(const LocationMarkerArrayUpdate::Event & aShouldClearMapMarkers);
    Event(bool aShouldClearMapMarkers) : ShouldClearMapMarkers(aShouldClearMapMarkers) {}
    LocationMarkerArrayUpdate::Event & operator=(const LocationMarkerArrayUpdate::Event &);
    bool ShouldClearMapMarkers;  // 0x0
};

}  // namespace LocationMarkerArrayUpdate

namespace MineDisarmed {

struct Event {
    Event(const MineDisarmed::Event &);
    Event() {}
    MineDisarmed::Event & operator=(const MineDisarmed::Event &);
};

}  // namespace MineDisarmed

namespace MysteriousStrangerVisits {

struct Event {
    Event(const MysteriousStrangerVisits::Event &);
    Event() {}
    MysteriousStrangerVisits::Event & operator=(const MysteriousStrangerVisits::Event &);
};

}  // namespace MysteriousStrangerVisits

namespace PlayerAddicted {

struct Event {
    Event(const PlayerAddicted::Event & apChem);
    Event(const AlchemyItem * apChem) : pChem(apChem) {}
    PlayerAddicted::Event & operator=(const PlayerAddicted::Event &);
    const AlchemyItem * pChem;  // 0x0
};

}  // namespace PlayerAddicted

namespace PlayerDifficultySettingChanged {

struct Event {
    Event(const PlayerDifficultySettingChanged::Event &);
    Event(int aOldDifficulty, int aNewDifficulty) : OldDifficulty(aOldDifficulty), NewDifficulty(aNewDifficulty) {}
    PlayerDifficultySettingChanged::Event & operator=(const PlayerDifficultySettingChanged::Event &);
    int OldDifficulty;  // 0x0
    int NewDifficulty;  // 0x4
};
void RegisterSink(BSTEventSink<Event> *apSink);
void UnregisterSink(BSTEventSink<Event> *apSink);

}  // namespace PlayerDifficultySettingChanged

namespace PlayerInDialogueChanged {

struct Event {
    Event(const PlayerInDialogueChanged::Event & abIsPlayerInDialogue);
    Event(bool abIsPlayerInDialogue) : bIsPlayerInDialogue(abIsPlayerInDialogue) {}
    PlayerInDialogueChanged::Event & operator=(const PlayerInDialogueChanged::Event &);
    bool bIsPlayerInDialogue;  // 0x0
};

}  // namespace PlayerInDialogueChanged

namespace PlayerLifeStateChanged {

struct Event {
    Event(const PlayerLifeStateChanged::Event & aeLifeState);
    Event(ACTOR_LIFE_STATE aeLifeState) : eLifeState(aeLifeState) {}
    PlayerLifeStateChanged::Event & operator=(const PlayerLifeStateChanged::Event &);
    ACTOR_LIFE_STATE eLifeState;  // 0x0
};

}  // namespace PlayerLifeStateChanged

namespace PoisonedWeapon {

struct Event {
    Event(const PoisonedWeapon::Event &);
    Event() {}
    PoisonedWeapon::Event & operator=(const PoisonedWeapon::Event &);
};

}  // namespace PoisonedWeapon

namespace RelationshipChange {

struct Event {
    Event(const RelationshipChange::Event &);
    Event(const TESNPC * apWithThisNPC, int aiPrevious, int aiNew) : pWithThisNPC(apWithThisNPC), iPrevious(aiPrevious), iNew(aiNew) {}
    RelationshipChange::Event & operator=(const RelationshipChange::Event &);
    const TESNPC * pWithThisNPC;  // 0x0
    int iPrevious;  // 0x8
    int iNew;  // 0xc
};

}  // namespace RelationshipChange

namespace RicochetHit {

struct Event {
    Event(const RicochetHit::Event &);
    Event() {}
    RicochetHit::Event & operator=(const RicochetHit::Event &);
};

}  // namespace RicochetHit

namespace SandmanKill {

struct Event {
    Event(const SandmanKill::Event &);
    Event() {}
    SandmanKill::Event & operator=(const SandmanKill::Event &);
};

}  // namespace SandmanKill

namespace SpeechChallengeSucceeded {

struct Event {
    Event(const SpeechChallengeSucceeded::Event &);
    Event() {}
    SpeechChallengeSucceeded::Event & operator=(const SpeechChallengeSucceeded::Event &);
};

}  // namespace SpeechChallengeSucceeded

namespace TerminalHacked {

struct Event {
    Event(const TerminalHacked::Event & ahTerminal);
    Event(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTerminal) : hTerminal(ahTerminal) {}
    TerminalHacked::Event & operator=(const TerminalHacked::Event &);
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTerminal;  // 0x0
};

}  // namespace TerminalHacked

namespace WeaponAttack {

struct Event {
    Event(const WeaponAttack::Event & apWeapon);
    Event(const TESObjectWEAP * apWeapon) : pWeapon(apWeapon) {}
    WeaponAttack::Event & operator=(const WeaponAttack::Event &);
    const TESObjectWEAP * pWeapon;  // 0x0
};

}  // namespace WeaponAttack

namespace TravelMarkerStateChange {

struct Event {
    Event(const TravelMarkerStateChange::Event &);
    Event(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &ahMarkerRef, const MapMarkerData *apData, const unsigned int aSelectedMarkerIndex, const bool aDiscovered)
        : hMarkerRef(ahMarkerRef), pData(apData), SelectedMarkerIndex(aSelectedMarkerIndex), Discovered(aDiscovered) {}
    TravelMarkerStateChange::Event & operator=(const TravelMarkerStateChange::Event &);
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarkerRef;  // 0x0
    const MapMarkerData * pData;  // 0x8
    const unsigned int SelectedMarkerIndex;  // 0x10
    const bool Discovered;  // 0x14
};

}  // namespace TravelMarkerStateChange

struct CrimeGoldStruct {
    CrimeGoldStruct(const CrimeGoldStruct & copy) :
        iViolent(copy.iViolent),
        iNonViolent(copy.iNonViolent),
        iTotalNonViolentAccumulated(copy.iTotalNonViolentAccumulated),
        iTotalViolentAccumulated(copy.iTotalViolentAccumulated) {
    }
    CrimeGoldStruct() : iViolent(0), iNonViolent(0), iTotalNonViolentAccumulated(0), iTotalViolentAccumulated(0) {}
    unsigned int iViolent;  // 0x0
    unsigned int iNonViolent;  // 0x4
    unsigned int iTotalNonViolentAccumulated;  // 0x8
    unsigned int iTotalViolentAccumulated;  // 0xc
};

struct PerkPointIncreaseEvent {
    PerkPointIncreaseEvent(unsigned char aNewCount) : _PerkCount(aNewCount) {}
    unsigned char _PerkCount;  // 0x0
};

struct StolenItemValueStruct {
    StolenItemValueStruct(const StolenItemValueStruct & copy) :
        iStolenItemValueNoCrime(copy.iStolenItemValueNoCrime),
        iStolenItemValueCrime(copy.iStolenItemValueCrime) {
    }
    StolenItemValueStruct() : iStolenItemValueNoCrime(0), iStolenItemValueCrime(0) {}
    unsigned int iStolenItemValueNoCrime;  // 0x0
    unsigned int iStolenItemValueCrime;  // 0x4
};

struct FriendshipFactionsStruct {
    FriendshipFactionsStruct(const FriendshipFactionsStruct & copy) {
        iFriendCountArray[0] = copy.iFriendCountArray[0];
        iFriendCountArray[1] = copy.iFriendCountArray[1];
        iFriendCountArray[2] = copy.iFriendCountArray[2];
        iFriendCountArray[3] = copy.iFriendCountArray[3];
    }
    FriendshipFactionsStruct() {
        iFriendCountArray[0] = 0;
        iFriendCountArray[1] = 0;
        iFriendCountArray[2] = 0;
        iFriendCountArray[3] = 0;
    }
    unsigned short iFriendCountArray[4];  // 0x0
};

namespace FirstThirdPersonSwitch {

struct Event {
    FirstThirdPersonSwitch::Perspective eWas;  // 0x0
    FirstThirdPersonSwitch::Perspective eIs;  // 0x4
};

}  // namespace FirstThirdPersonSwitch

namespace PlayerActiveEffectChanged {

struct Event {
    Event(ActiveEffect *apEffect, PlayerActiveEffectChanged::Status aeStatus) : spEffect(apEffect), eStatus(aeStatus) {}
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;  // 0x0
    PlayerActiveEffectChanged::Status eStatus;  // 0x8
};

}  // namespace PlayerActiveEffectChanged

struct PlayerCoverData {
    enum PEEK_STATE {
        NONE,
        OVER,
        LEFT,
        RIGHT,
    };
    PlayerCoverData()
        : CoverLocation(NiPoint3::ZERO), PeekLocation(NiPoint3::ZERO), fPeekTimer(-FLT_MAX), fUpdateTimer(0.0f), fBlockedTimer(0.0f),
          ePeekState(static_cast<PEEK_STATE>(0)), bGunBlocked(false) {}

    void Clear() {
        CoverLocation = NiPoint3::ZERO;
        PeekLocation = NiPoint3::ZERO;
        fPeekTimer = -FLT_MAX;
        fUpdateTimer = 0.0f;
        fBlockedTimer = 0.0f;
        ePeekState = static_cast<PEEK_STATE>(0);
        bGunBlocked = false;
    }

    NiPoint3 CoverLocation;  // 0x0
    NiPoint3 PeekLocation;  // 0xc
    float fPeekTimer;  // 0x18
    float fUpdateTimer;  // 0x1c
    float fBlockedTimer;  // 0x20
    PlayerCoverData::PEEK_STATE ePeekState;  // 0x24
    bool bGunBlocked;  // 0x28
};

struct PLAYER_TARGET_LOC {
    PLAYER_TARGET_LOC()
        : pWorld(0), pInterior(0), pTransitionTel(0), Location(NiPoint3::ZERO), Angle(NiPoint3::ZERO), pWalkThroughDoor(0), pfnArrivalFunc(0), iArrivalFuncData(0),
          hFurnitureRef(BSUntypedPointerHandle<>::hNull), hFastTravelMarker(BSUntypedPointerHandle<>::hNull), fFastTravelDist(0.0f), bResetWeather(false),
          bAllowAutoSave(true), bPreventLoadMenu(false), bSkyTransition(false), bIsValid(true) {}
    bool QIsValid() const { return bIsValid; }
    void SaveData(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadData(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    void Reset() {
        pWorld = 0;
        pInterior = 0;
        pTransitionTel = 0;
        Location = NiPoint3::ZERO;
        Angle = NiPoint3::ZERO;
        pWalkThroughDoor = 0;
        pfnArrivalFunc = 0;
        iArrivalFuncData = 0;
        hFurnitureRef = BSUntypedPointerHandle<21, 5>::hNull;
        hFastTravelMarker = BSUntypedPointerHandle<21, 5>::hNull;
        fFastTravelDist = 0.0f;
        bResetWeather = false;
        bAllowAutoSave = true;
        bSkyTransition = false;
        bIsValid = false;
        bPreventLoadMenu = false;
    }
public:
    TESWorldSpace * pWorld;  // 0x0
    TESObjectCELL * pInterior;  // 0x8
    DoorTeleportData * pTransitionTel;  // 0x10
    NiPoint3 Location;  // 0x18
    NiPoint3 Angle;  // 0x24
    TESObjectREFR * pWalkThroughDoor;  // 0x30
    void (*pfnArrivalFunc)(__int64);  // 0x38
    __int64 iArrivalFuncData;  // 0x40
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurnitureRef;  // 0x48
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFastTravelMarker;  // 0x4c
    float fFastTravelDist;  // 0x50
    bool bResetWeather;  // 0x54
    bool bAllowAutoSave;  // 0x55
    bool bPreventLoadMenu;  // 0x56
    bool bSkyTransition;  // 0x57
private:
    bool bIsValid;  // 0x58
};

namespace PlayerCharacterQuestEvent {

struct Event {
    Event(PlayerCharacterQuestEvent::Type aChangeType, BGSInstancedQuestObjective * aQuestObjective) :
        ChangeType(aChangeType),
        pQuestObjective(aQuestObjective) {
    }
    PlayerCharacterQuestEvent::Type ChangeType;  // 0x0
    BGSInstancedQuestObjective * pQuestObjective;  // 0x8
};

}  // namespace PlayerCharacterQuestEvent

class PlayerCharacter : public Actor, public BSTEventSource<BGSActorCellEvent>, public BSTEventSource<BGSActorDeathEvent>, public BSTEventSource<PositionPlayerEvent>, public BSTEventSource<PickRefUpdateEvent>, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<MenuModeChangeEvent>, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>, public BSTEventSink<TESHitEvent>, public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>, public IMovementPlayerControlsFilter {
public:
    enum GrabbingType {
        GRAB_NONE,
        GRAB_NORMAL,
        GRAB_TELEKINESIS,
    };
    enum PROGRESS_EVENT {
        LEVEL_UP,
        DEATH,
        CHARGEN,
        EVENT_COUNT,
    };
    enum CHAR_GEN_DISABLE_FLAGS {
        CGDF_DISABLE_SAVE = 1,
        CGDF_DISABLE_WAIT,
        CGDF_SHOW_CONTROLS_DISABLED_MESSAGE = 4,
    };
    struct PlayerActionObject {
        PlayerActionObject() : fTimer(-1.0f), hRefObj(BSUntypedPointerHandle<>::hNull), eNext(static_cast<PLAYER_ACTION>(16)) {}
        float fTimer;  // 0x0
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefObj;  // 0x4
        PLAYER_ACTION eNext;  // 0x8
    };
    struct ScopedInventoryChangeMessageContext {
    private:
        ScopedInventoryChangeMessageContext(const PlayerCharacter::ScopedInventoryChangeMessageContext &);
    public:
        ScopedInventoryChangeMessageContext(bool aSuppressMessages, bool aSuppressAudio);
        ~ScopedInventoryChangeMessageContext();
        static bool IsMessageSuppressed();
        static bool IsAudioSuppressed();
    private:
        PlayerCharacter::ScopedInventoryChangeMessageContext & operator=(const PlayerCharacter::ScopedInventoryChangeMessageContext &);
        __declspec(thread) static unsigned int SuppressMessageCounter;
        __declspec(thread) static unsigned int SuppressAudioCounter;
        const bool SuppressMessages;  // 0x0
        const bool SuppressAudio;  // 0x1
    };
    typedef BSScrapArray<BGSHeadPart *> ScrapHeadPartArray;
    typedef BSTTuple<NiPoint3, AITimeStamp> VelocitySample;
    typedef BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator> VelocitySampleArray;
    typedef BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> TerminalLockoutData;
    virtual void InitiateSpectator(Actor *) {}
    virtual unsigned int GetViolentCrimeGoldValue(const TESFaction * apFaction) const;
    virtual unsigned int GetNonViolentCrimeGoldValue(const TESFaction * apFaction) const;
    virtual void ClearAllCrimeGold(TESFaction * apFaction);
    NiAlignedNewDelete
    PlayerCharacter();
    virtual ~PlayerCharacter();
    void CreateJunkContainer();
    bool IsSleepingorResting();
    bool IsSleeping() { return bIsSleeping; }
    void Sleep(int aiHours);
    void Wait(int aiHours);
    void InterruptSleep();
    void WakeUp();
    void PassTime(int aiHours, bool abAllowAutoSave);
    int GetSleepingHours() { return (uiSleepSeconds + 3599) / 3600; }
    void HideShield();
    void ShowShield();
    void SetReportCrime(bool abVal);
    bool QReportCrime() const { return bCrimeReporting; }
    void CheckGetAwayFromGuards();
    virtual bool GetCannibal();
    virtual void SetCannibal(bool) {}
    virtual bool GetVampireFeed();
    virtual void SetVampireFeed(bool) {}
    void InitiateWalkThroughDoor(TESObjectREFR * apDoor);
    virtual void InitiateVampireFeedPackage(Actor * apTarget, TESObjectREFR * apFurniture);
    virtual void InitiateCannibalPackage(Actor * apTarget);
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    void GetInventoryEncumbrance(float & afCurrentEncumbrance, float & afMaxEncumbrance);
    void CheckForClosestConversation(Actor * apSpeaker, Actor * apTarget, DialoguePackage * apDialogPack);
    TESObjectCELL * GetWaterCell(float afCheckRadius);
    bool CenterOnCell(const char * apCellID, TESObjectCELL * apCellIn);
    bool HandlePositionPlayerRequest();
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon() const { return Actor::GetCurrentWeapon(BGSEquipIndex::DEFAULT); }
    AlchemyItem * GetCurrentWeaponPoison() const { return Actor::GetCurrentWeaponPoison(BGSEquipIndex::DEFAULT); }
    TESAmmo * GetCurrentAmmo() const { return Actor::GetCurrentAmmo(BGSEquipIndex::DEFAULT); }
    unsigned int GetCurrentAmmoCount() const { return Actor::GetCurrentAmmoCount(BGSEquipIndex::DEFAULT); }
    void SetCurrentAmmoCount(unsigned int auiCount, BGSEquipIndex aEquipIndex);
    void SetEquippingAmmoCount(int aCount) { EquippingAmmoCount = aCount; }
    virtual bool ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex);
    void AdjustArrowsInQuiver(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped) {
        Actor::AdjustArrowsInQuiver(aspBiped, BGSEquipIndex::DEFAULT, 0);
    }
    AimModel * GetAimModel() const { return Actor::GetAimModel(BGSEquipIndex::DEFAULT); }
    NiAVObject * GetFireNode() const { return Actor::GetFireNode(BGSEquipIndex::DEFAULT); }
    ATTACK_STATE_ENUM GetAttackState() const { return Actor::GetAttackState(BGSEquipIndex::DEFAULT); }
    void SetAttackState(ATTACK_STATE_ENUM aeAttackState) { Actor::SetAttackState(BGSEquipIndex::DEFAULT, aeAttackState); }
    NiPoint3 UpdateMagnetism(const NiPoint3 &, const NiPoint3 &);
    void CopyToInventoryActor(Actor * apInvActor);
    virtual void CreateInventoryList(const TESContainer * apContainer);
    virtual void DestroyInventoryList();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState(ACTOR_LIFE_STATE aeLifeState);
    int GetVampireFeedDetectionValue() const;
    void RequestPositionPlayer(const PLAYER_TARGET_LOC & arkTargetLoc);
    bool HasRequestedPositionPlayer() const;
    bool CanPassTime(TESObjectREFR * apBedRef, bool abShowFailureMessage, bool aAllowWaitWhileJumping);
    bool CanFastTravel(unsigned int auiMarkerID, BSStringT<char, -1, DynamicMemoryManagementPol> & arFailureMessage);
    void FastTravel(TESObjectREFR * apRef, PLAYER_TARGET_LOC & arTargetLocationData);
    void QueueFastTravel(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahMarkerRef, bool abAllowAutoSave);
    void ClearCellsIfTargetNotLoaded(TESObjectCELL *, TESWorldSpace *);
    virtual void Update(float afDelta);
    void UpdateHeadingAndLooking();
    void UpdateCamera();
    void UpdateFreeCamera(float afDelta, bool abFreezeTime);
    virtual void ModifyMovementData(float afDelta, NiPoint3 & arMoveDelta, NiPoint3 & arAngleDelta);
    void UpdateISM(unsigned short aIndex, float afValue);
    BGSLocation * QCurrentLocation() const { return pCurrentLocation; }
    void ForceCurrentLocation(BGSLocation * apLoc) { pCurrentLocation = apLoc; }
    NiPoint3A & QFlightGridCenter() { return FlightGridCenter; }
    const BSPathingSolution * QFlightMountPathingSolution() const { return pFlightMountPathingSolution; }
    void SetFlightMountPathingSolution(BSPathingSolution * apSolution) { pFlightMountPathingSolution = apSolution; }
    const TESObjectCELL * QFlightMountPreloadCell() const { return pFlightMountPreloadCell; }
    void SetFlightMountPreloadCell(const TESObjectCELL * apCell) { pFlightMountPreloadCell = apCell; }
    void SelectPerk(unsigned int auiPerkID, unsigned int auiRank);
    virtual void UpdateAlpha();
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance & arObject, BSTSmallArray<unsigned int, 4> * apStackDataA, int aiNumber, const NiPoint3 * apPoint, const NiPoint3 * apRotate);
    void AddPlayerRemoveItemEvent(TESObject * pObject, TESObjectREFR * apRef, TESObjectREFR * apOwner, REMOVE_TYPE aeType);
    void AddPlayerAddItemEvent(TESObject * pObject, TESForm * apOwner, TESObjectREFR * apContainer, AQUIRE_TYPE aeType);
    void CheckedAddRelationshipRankChangeEvent(Actor * apActor, unsigned int aiOldLevel);
    virtual void ResetHavokPhysics();
    virtual NiAVObject * Load3D(bool abBackgroundLoading);
    void Setup3rdPerson3D(NiAVObject * ap3rdPerson3D, bool abCull3rdPerson3D);
    void Generate1stTo3rdBoneMap(NiAVObject * ap3rdAV, BSFlattenedBoneTree * ap1stBoneTree, BSFlattenedBoneTree * ap3rdBoneTree, NiAVObject * apNeckAV);
    virtual NiAVObject * Get3D(bool abFirstPerson) const;
    virtual NiAVObject * Get3D() const;
    virtual NiAVObject * GetCurrent3D() const;
    virtual void Set3D(NiAVObject * apObject, bool abQueue3DTasks);
    virtual void SetParentCell(TESObjectCELL * apCell);
    void UpdatePlayer3d();
    virtual void SetRefraction(bool abEnable, float afRefractionPower);
    void ReturnToLastKnownGoodPosition(bool abPositionPlayer);
    void SetLastKnownGoodPosition();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & GetCurrentBiped() const;
    bool Is1stPersonBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> & aspBiped);
    void Show1stPerson(bool abFirstPerson);
    float GetEyeHeight() { return fEyeHeight; }
    virtual float GetCurrentEyeLevel() const;
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks);
    virtual void DrawWeaponMagicHands(bool abDraw);
    virtual bool ShouldHandleEquipNow() const;
    void CheckPoisonWeapon(AlchemyItem * apPoison);
    static void PoisonWeapon(char acButtonPressed);
    bool QCurrentAlchemyIsPoison() const { return bCurrentAlchemyIsPoison; }
    void SetCurrentAlchemyIsPoison(bool);
    EffectSetting * QCurrentAlchemyEffect() const { return pCurrentAlchemyEffect; }
    void SetCurrentAlchemyEffect(EffectSetting *);
    void PlayerSleep();
    void SetHoursToSleep(int);
    int GetHoursToSleep();
    bool InitiateSitSleepPackage(TESObjectREFR * apCurrentFurniture);
    virtual void InitiateGetUpPackage();
    virtual bool PutActorInChairBedQuick(TESObjectREFR * apFurniture, unsigned int aiIndex);
    virtual void UseSkill(const ActorValueInfo *, float, TESForm *);
    void IncrementSkill(const ActorValueInfo *, unsigned int);
    float GetLevelProgress() const;
    float GetLevelProgressPct(float afProgress) const;
    float GetLevelThreshold() const;
    bool IsReadyToLevelUp() const;
    void BeginLevelUp();
    void SetLevel(unsigned short ausLevel);
    void FinishLevelUp();
    bool UpdateLevel();
    void RaiseLevelTo(unsigned int aDesiredLevel);
    virtual void Resurrect(bool, bool);
    virtual void ResetInventory(bool abLeveledOnly);
    bool IsActorFollowingEscortingPlayer(Actor * apActor);
    bool IsActorFollowingPlayer(Actor * apActor);
    virtual void UpdateCombat() {}
    virtual void StopCombat() { StopPlayerCombat(); }
    virtual bool InitiateDialogue(Actor *, PackageLocation *, PackageLocation *) { return false; }
    void ModAwarePlayerTimer(float afValue);
    float GetPlayerAwareTimer() const;
    virtual void EndDialogue() {}
    void StartDialogueRotation(TESObjectREFR * apRef, bool abForce);
    void UpdateDialogueRotation();
    float GetDialogueViewingOffsetAngle();
    bool UseLeftSideDialogueCameras() const;
    bool TryDialogueCamera(bool abForceResume, bool abPlayerIsSpeaker);
    void StopDialogueCamera(bool abConsiderResume, bool abSwitchingTo1stP);
    void StartDialogueCameraOrCenterOnTarget(TESObjectREFR * apRef);
    void SetDialogueCameraConsiderResume(bool abConsiderResume) { bDialogueCameraConsiderResume = abConsiderResume; }
    bool QDialogueCameraConsiderResume() const { return bDialogueCameraConsiderResume; }
    bool QUpdatingDialogueRotation() const;
    void StopRotation();
    bool CanSendFireWeaponEvent() const { return 0.0f >= fFireWeaponEventTimer; }
    void SetFireWeaponEventTimer() { fFireWeaponEventTimer = fPlayerFireWeaponEvent.Float(); }
    virtual bool IsInCombat() const { return bPlayerInCombat; }
    void RemoveActorFromPlayercombatList(Actor * apActor);
#ifdef BETAVERSION
    void ExportProgressData(PlayerCharacter::PROGRESS_EVENT aeEvent);
    void DialogueCameraDrawDebug(const NiPointer<TESObjectREFR> &arpSpeaker, const NiPointer<NiNode> &arpMidLookAt) const;
    void Set1stPersonHandsCulled(bool abCullhands);
#endif
    void AddActorToPlayerCombatList(Actor * apActor);
    virtual CombatGroup * GetCombatGroup() const { return pCombatGroup; }
    virtual void SetCombatGroup(CombatGroup * apGroup) { pCombatGroup = apGroup; }
    void UpdatePlayerCombat(float afDelta);
    void StopPlayerCombat();
    void FindActorsToDisplayOnTheHUD();

    template <class T>
    void ForEachActorToDisplayOnTheHUD(T &arFunc) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> spinLock(ActorToDisplayOnHUDLock);
        ActorsToDisplayOnTheHUDArray.ForEach(arFunc);
    }

    virtual bool CheckValidTarget(TESObjectREFR &) const;
    bool CanUseCover() const;
    bool IsPeekingFromCover() const { return CoverData.ePeekState != PlayerCoverData::NONE; }
    bool IsUsingCover() const { return CoverData.ePeekState != PlayerCoverData::NONE || 0.0f <= CoverData.fPeekTimer; }
    void UpdateCover(float afDelta);
    void UpdateGunBlocked(float afUpdateTime);
    bool CanEnterIronSights();
    void EnterIronSights();
    void ExitIronSights();
    bool IsAlarmForPlayerCharacter() const;
    static void SetGodMode(bool abGodMode);
    static bool IsGodMode();
    static void SetImmortal(bool abValue);
    static bool IsImmortal();
    virtual bool IsInvulnerable() const;
    virtual float GetEyeHeading() const;
    virtual void GetEyeAngles(float & arfEyeHeading, float & arfEyeLooking) const;
    virtual void GetEyeVector(NiPoint3 & aOrigin, NiPoint3 & aDirection, bool abIncludeCameraOffset) const;
    static bool AllowHitEffects(const ActiveEffect & arEffect);
    BSSimpleList<TESQuestStageItem *> * GetQuestLog() { return &listQuestLog; }
    bool AddQuestStageItem(TESQuestStageItem * apNewItem);
    void OnQuestCompleted(TESQuest & arQuest);
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> & QObjectiveList() { return listObjectives; }
    void UpdateInstancedQuestObjective(BGSQuestObjective * apObj, unsigned int auiInstanceID);
    bool HasActiveQuests() const;
    void CheckForQuestTargetUpdate(TESObjectREFR * apMovingRef);
    bool GetQuestTargetArray(TESQuest * const & arQuest, QuestTargetArray *& arpOutArray);
    void RemoveQuestObjectives(TESQuest * apQuest);
    void RefreshQuestTargets();
    void RemoveQuestTargets(TESQuest * apQuest);

    template <class T>
    void ForEachQuestTarget(T &arFunc) {
        BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> spinLock(QuestTargetLock);
        QuestTargets.ForEach(arFunc);
    }

    float GetTotalDistanceToTarget(TESObjectREFR * apTargetRef);
    bool HasLOSToTarget(TESObjectREFR * apTargetRef, bool & arbPickPerformed);
    virtual void UpdateAnimation(float afDelta);
    void UpdateScenegraph();
    void Update3rdPSceneGraph();
    void UpdateMainThread();
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject * ap3D, BSScrapArray<BSStaticStringT<260> > & arProjectFilenameA) const;
    bool Get1stPersonSkeletonModelName(BSFixedString & arSkeletonModelName) const;
    bool Get1stPersonGraphName(BSFixedString & arAnimationGraphName) const;
    bool GetPlayerGreetFlag() { return bGreetingPlayer; }
    void SetPlayerGreetFlag() { bGreetingPlayer = true; }
    void ResetPlayerGreetFlag();
    void CheckPlayerGreetFlag();
    void ModPlayerGreetTimer();
    bool GetCanForceGreet();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QHelloActor() const { return hHelloActor; }
    void SetHelloActor(Actor * apActor) {
        if (apActor)
            hHelloActor = apActor->GetActorHandle();
    }
    virtual float GetHeading() const;
    void ClearSitHeadingDelta() { fSitHeadingDelta = 0; }
    bool IsAMurderer() const;
    void SetIsAMurderer();
    virtual bool HasBeenAttacked();
    virtual void SetBeenAttacked(bool abFlag);
    virtual void PickUpObject(TESObjectREFR * apObjREFR, int aiCount, bool abPlayPickUpSounds);
    static void GetPickUpChoices();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QPlayerMapMarker() { return hPlayerMapMarker; }
    TeleportPath * QPlayerMarkerPath() { return pPlayerMarkerPath; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QPlayerMarkerTrackingRef() const;
    void SetPlayerMapMarker(const NiPoint3 & aLocation, TESForm * apSpace);
    void RemovePlayerMapMarker();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLastUsedPowerArmor() { return hLastUsedPowerArmor; }
    TeleportPath * QLastUsedPowerArmorMarkerPath() { return pLastUsedPowerArmorMarkerPath; }
    void SetLastUsedPowerArmor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & arLastPowerArmorRef);
    void RemoveLastUsedPowerArmor();
    void SetLastUsedThrownWeapon(TESObjectWEAP * apThrownWeapon) { pLastUsedThrownWeapon = apThrownWeapon; }
    void EnablePowerArmorInteriorSounds();
    void DisablePowerArmorInteriorSounds();
    void SetActorInSneakRange(bool);
    bool GetActorInSneakRange();
    int GetAmountStolenSold() { return iAmountStolenSold; }
    void ModAmountStolenSold(int aiAmount) { iAmountStolenSold += aiAmount; }
    void CheckOverEncumbered(bool abInventoryChange);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SynchronizePlayerLevelAndExperience();
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveSharedPlayerData() const;
    static void LoadSharedPlayerDataOnActor(Actor & arActor);
    void RequestQueueDoorAutosave();
    bool ActivatePickRef();
    void DoLoopingActivate();
    bool ActivateReference(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > & aspActivateRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetForceActivateRef() const { return hForceActivateRef; }

    void SetForceActivateRef(TESObjectREFR *apRef) {
        hForceActivateRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef);
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLoopingActivateRef() const { return hLoopingActivateRef; }
    void SetLoopingActivateRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) { hLoopingActivateRef = ahRef; }
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP> & arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiShotCount);
    bool TryUnlockObject(TESObjectREFR * apLockedRef, bool abAutoAttempt);
    TESClass * CalculateClassCharGen();
    void SetInChargen(bool abDisableSaving, bool abDisableWaiting, bool abShowControlsDisabledMessage) {
        if (abDisableSaving)
            byCharGenFlag |= 1;
        else
            byCharGenFlag &= ~0x1;
        if (abDisableWaiting)
            byCharGenFlag |= 2;
        else
            byCharGenFlag &= ~0x2;
        if (abShowControlsDisabledMessage)
            byCharGenFlag |= 4;
        else
            byCharGenFlag &= ~0x4;
    }
    bool GetInChargen(PlayerCharacter::CHAR_GEN_DISABLE_FLAGS aeFlag) { return (byCharGenFlag & aeFlag) != 0; }
    bool GetAllowEGMCacheClear() const;
    void SetAllowEGMCacheClear(bool);
    void ComputeSkillAdvancesInChargen();
    void ExpireAIControlTimer();
    bool GetUnderAIControl();
    static void ForceRestart();
    void SetTelekinesis(float afTelekinesisValue);
    float QTelekinesisDistance() const { return fTelekinesisDistance; }
    void StartGrabObject();
    void EndGrabObject();
    void ThrowGrabObject(const float aStrength);
    bool GetDropPoint(TESBoundObject * apObject, NiPoint3 & aPoint, bool abAllowBackupPoint, bool abAdvanceExtraRotate);
    bool CreateMouseSpring(TESObjectREFR * apObject, PlayerCharacter::GrabbingType aeGrabType, float afHoldDistance, NiAVObject * apFuzzyAVObject, const NiPoint3 & arPickContactPoint);
    void UpdateMouseSprings();
    void DestroyMouseSprings();
    template <class T> void ForEachMouseSpring(T &arVisitor) const { GrabSpringA.ForEach(arVisitor); }
    template <class T> void ForEachMouseSpring(const T &arVisitor) const { GrabSpringA.ForEach(arVisitor); }
    bool HasMouseSprings() const { return GrabSpringA.QSize() != 0; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetGrabObject() { return hGrabbedObject; }
    float QGrabObjectWeight() const { return fGrabObjectWeight; }
    void ClearGrabObject();
    PlayerCharacter::GrabbingType QGrabType() const { return eGrabType; }
    float QGrabDistance() const { return fGrabDistance; }
    void SetGrabDistance(float afGrabDistance) { fGrabDistance = afGrabDistance; }
    void ModGrabUserRotation(const unsigned char ucAxis, const float aAngle);
    void SetPlayerStartSpells();
    static void DeathMenu(char acButtonPressed);

    void ResetLastPlayingTimeUpdate() {
        if (!bPlayingTimeFrozen)
            iLastPlayingTimeUpdate = GetTickCount64();
    }

    void UpdateTotalPlayingTime() {
        if (!bPlayingTimeFrozen)
            iTotalPlayingTime += GetTickCount64() - iLastPlayingTimeUpdate;
        ResetLastPlayingTimeUpdate();
    }

    unsigned __int64 GetTotalPlayingTime() {
        UpdateTotalPlayingTime();
        return iTotalPlayingTime;
    }

    void TogglePlayingTimeFreezing(bool freeze) {
        UpdateTotalPlayingTime();
        bPlayingTimeFrozen = freeze;
        ResetLastPlayingTimeUpdate();
    }

    bool IsPlayingTimeFrozen() const { return bPlayingTimeFrozen; }
    unsigned int GetCharacterSeed();
    void CheckBorderRegion();
    bool CheckInBorderRegion(bool * apbOutClose) const;
    DifficultyLevel GetDifficultyLevel() const;
    void SetDifficultyLevel(DifficultyLevel aDifficulty, bool aForceUpdate, bool aExpectGameDataLoaded);
    DifficultyLevel ConstrainDifficultyLevel(DifficultyLevel aDifficulty) const;
    void OnMiscStatsLoaded();
    void OnLoadGameCompleted();
    void ApplyDifficultyForNewGame();
private:
    void StoreGameDifficulty(const DifficultyLevel aDifficulty);
    void LoadGameDifficultyLevel();
    void UpdateHardcoreSettingsFormList() const;
public:
    void IncNumCrimes(PackageNS::CRIME_TYPE aiCrimeType, int aiAmount) { pCrimeCounts[aiCrimeType] += aiAmount; }
    int GetNumCrimes(PackageNS::CRIME_TYPE);
    const NiPoint3 & GetLastKnownGoodPosition() const { return LastKnownGoodPosition; }
    TESForm * GetLastKnownGoodLocation();
    void PlayMagicFailureSound(MagicSystem::SpellType aeSpellType);
    void PlayImpactBasedHitShader(TESObjectREFR * apRef);
    bool GetShowQuestItems();
    void SetShowQuestItems(bool abflag) { bShowQuestItemsInInventory = abflag; }
    void HavokActivateDroppedReference();
    void ClearDroppedReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    void Update1stPersonLights(NiPoint3 & arOffset);
    void EnableTorchLight();
    virtual void UpdateRefLight(float afDelta);
    void SetLightPointer(BSLight * apLight, bool abFirstPerson);
    void ReAddLights();
    void AdjustFirstPersonLight(const NiPoint3 & arAdjustPos);
    void OnPlayerAction(DEFAULT_OBJECT aeAction, TESActionData * apActionData);
    int GetNumberActorsInCombat();
    int GetNumberOfFollowers();
    bool IsPlayerFollower(Actor * apActor);
    bool ShouldFollowerSupressIdleChatter() const { return bShouldFollowerSupressIdleChatter; }
    void SetShouldFollowersSupressIdleChatter(bool abFlag) { bShouldFollowerSupressIdleChatter = abFlag; }
    void CheckIncrementedSkillAdvanceCount();
    void ResetInsufficientChargeMessage(unsigned char acWhich);
    void ShowInsufficientChargeMessage(BGSEquipIndex aEquipIndex);
    void HaveFollowersRecheckPackages();
    unsigned char GetLastSpaceForDoor(TESObjectDOOR * apDoor);
    void SetLastSpaceForDoor(TESObjectDOOR * apDoor, unsigned char acSpaceIndex);
    int GetStealWarning() { return iNumberofStealWarnings; }
    int GetPickPocketWarning();
    void ModStealWarning();
    void ModPickPocketWarning();
    bool QWarnToLeave() const;
    void ModWarnToLeave();
    bool QIsBusyActivatingTeleportDoor() const;
    void SetBusyActivatingTeleportDoor();
    void SetAIControlledPackage(bool abTF);
    bool GetAIControlledPackage() { return bAiControlledPackage; }
    bool IsStandingOnFurniture();
    TESObjectREFR * GetBumpedRef();
    Actor * GetBumpedActor();
    void StartPivotToFaceCamera();
    virtual bool ShouldPivotToFaceCamera() const;
    unsigned int AttemptYield(bool abArrestYield);
    Crime * QResistArrestCrime() const { return pResistArrestCrime; }
    void SetResistArrestCrime(Crime * apCrime) { pResistArrestCrime = apCrime; }
    bool QAttemptYield() const { return bAttemptedYieldInCurrentCombat; }
    void SetAttemptYield(bool abFlag) { bAttemptedYieldInCurrentCombat = abFlag; }
    void YieldRequest(bool abYield);
    DialoguePackage * GetImportantConversationRunning() { return pAIConversationRunning; }
    bool IsImportantConversationRunning();
    void SetImportantConversationRunning(DialoguePackage * appack) { pAIConversationRunning = appack; }
    void SetHostileDetection(bool);
    bool GetHostileDetection();
    void ShowStealthMeter(float afDelta);
    void StealthMeterChanged(bool abHidden);
    virtual void PlayPickUpSound(TESBoundObject * apBoundObj, bool abPickUp, bool abUse);
    bool GetAIControlledToPosition();
    void SetAIControlledToPosition(bool abTF);
    bool GetAIControlledFromPosition();
    void SetAIControlledFromPosition(bool abTF);
    bool IsActionInList(PLAYER_ACTION aeAction) const;
    PLAYER_ACTION GetRecentAction() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRecentActionObject() const;
    float GetTimerforAction(PLAYER_ACTION aeAction) const;
    void AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR * apActObject);
    void RemovePlayerAction(PLAYER_ACTION aeAction, TESObjectREFR * apActObject);
    void RemoveAllActionsForObject(TESObjectREFR * apActObject);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QHomingTarget() const { return hHomingTarget; }
    void UpdateHomingTargetActor();
    void UpdateAutoAimActor(float afMaxDistanceOverride, bool abScreenPercentageOverride);
    void GetAutoAimActor(NiPointer<Actor> & arAutoAimActor) const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetAutoAimActorSimple() const;
    void ApplyAutoAimActor(Projectile * apProjectile, NiAVObject * apReleaseObj, float & apHeading, float & apLooking, NiPoint3 * apOrigin, float afStartHeading, float afStartLooking);
    void ClearAutoAim();
    const NiPoint3 & QBulletAutoAim() { return BulletAutoAim; }
    float GetAutoAimDistance() const;
    void UpdateImageSpaceIronsights(float afPickDistance);
    void StopIronSightsImageSpace();
    void UpdateLowHealthIMod(float afHealthPct);
    void StopLowHealthIMod();
    void UpdateConcussionIMod(bool abPlay);
    static void ClearLowHealthIMod();
    void AddNote(TESForm * apNote);
    void UpdatePickRef();
    void UpdateActorDoingPlayerCommand(Actor &);
    bool IsSpeaking();
    void SetSpeaking(bool abValue) { bSpeaking = abValue; }
    static void SpeakDoneCallback(void *, bool);
    void AddTeammate() { ++iTeammateCount; }
    void RemoveTeammate() { --iTeammateCount; }
    unsigned int GetTeammateCount() { return iTeammateCount; }
    int GetRelationshipValue(Actor * apActor);
    bool CalculateRelationshipShouldIgnoreCrime(const Actor * apActor, unsigned int aiCrimeGold);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QLightTarget() const { return hLightTarget; }
    void SetLightTarget(Actor * apTarget);
    virtual void SetCrimeGoldValue(TESFaction * apFaction, bool abViolent, unsigned int aiValue);
    virtual unsigned int ModCrimeGoldValue(TESFaction * apFaction, bool abViolent, int aiValue);
    virtual void RemoveCrimeGoldValue(TESFaction * apFaction, bool abViolent, int aiValue);
    virtual unsigned int GetCrimeGoldValue(const TESFaction * apFaction) const;
    unsigned int GetTotalAccumulatedCrimeGold(const TESFaction * apFaction) const;
    unsigned int GetViolentAccumulatedCrimeGoldValue(const TESFaction * apFaction) const;
    unsigned int GetNonViolentAccumulatedCrimeGoldValue(const TESFaction * apFaction) const;
    unsigned int GetStolenItemValueNoCrime(const TESFaction * apFaction) const;
    unsigned int GetStolenItemValueCrime(const TESFaction * apFaction) const;
    void SetStolenItemValueNoCrime(TESFaction * apFaction, unsigned int aiValue);
    void ModStolenItemValueNoCrime(TESFaction * apFaction, int aiValue);
    void SetStolenItemValueCrime(TESFaction * apFaction, unsigned int aiValue);
    void ModStolenItemValueCrime(TESFaction * apFaction, int aiValue);
    bool AttemptPickpocket(TESObjectREFR * apContainerRef, const InventoryUserUIInterfaceEntry & arEntry, const BGSInventoryItem & arItem, int aiNumber, bool abFromContainer);
    virtual void GoToPrison(TESFaction * apFaction, bool abRemoveItems, bool abRealJail);
    void GoToInteriorPrison();
    virtual void ServePrisonTime();
    virtual void PayFine(TESFaction * apFaction, bool abMovetoMarker, bool abRemoveStolenItems);
    bool QPrisonQueued() { return bGoToJailQueued; }
    void SetEscaping(bool abFlag, bool abEscaped);
    const bool QEscaping() const { return bEscaping; }
    void GoToOutsidePrisonMarker();
    unsigned int QDaysInJail() const { return iJailSentence; }
    unsigned int CalculateDaysInJail(TESFaction * apFaction);
    TESFaction * QPrisonCrimeFaction() const { return pCurrentPrisonFaction; }
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
    bool Q3rdPersonVisible() const { return bIs3rdPersonModelShown; }
    virtual bool Is3rdPersonVisible() const { return bIs3rdPersonModelShown; }
    virtual NiPoint3 GetLookingAtLocation() const;
    void SetHideFirstPersonGeometry(bool abState) { bHideFirstPersonGeometry = abState; }
    bool QHideFirstPersonGeometry() const { return bHideFirstPersonGeometry; }
    virtual void AttachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &, BGSEquipIndex);
    virtual void DetachArrow(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &, BGSEquipIndex);
    const Actor * GetActorDoingPlayerCommand() const;
    Actor * GetActorDoingPlayerCommand();
    bool QPlayerHasActorDoingCommand() const { return hActorDoingPlayerCommand != BSUntypedPointerHandle<>::hNull; }
    void SetActorDoingPlayerCommand(Actor * apActor);
    TESObjectREFR * GetCurrentCommandTarget() const { return pCommandTarget; }
    void SetCurrentCommandTarget(TESObjectREFR * apTarget);
    COMMAND_TYPE QCurrentTargetCommandType() const { return eCurrentCommand; }
    void ClearCurrentTargetCommandType();
    COMMAND_TYPE QCommandType() const { return PlayerCurrentCommandType.QValue(); }
    void ClearCommandType() { PlayerCurrentCommandType.SetValueIfDifferent(COMMAND_NONE); }
    float QCommandTimer() const;
    void SetCommandTimer(float afTimer) { fCommandTimer = afTimer; }
    void UpdateCommandTimer() { fCommandTimer -= appTimer.QDeltaSeconds(); }
    void SayCommand();
    void EvaluateAndSetCommandTypeForTarget(TESObjectREFR * apTarget);
    COMMAND_TYPE EvaluateForCommandType(Actor * apActor, TESObjectREFR * apTarget) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FindTravelCommandLocation();
    bool ObjectCloseEnoughToPickUp(const TESObjectREFR * apRef) const;
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR * apRef) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QCommandWaitMarker() { return hCommandWaitMarker; }
    void AddOwnerFactionFriendship(TESFaction * apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel);
    void RemoveOwnerFactionFriendship(TESFaction * apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel);
    int GetOwnerFactionFriendshipValue(TESFaction * apFaction) const;
    bool IsFriendAnOwner(TESForm * apOwner, int aiValue) const;
    void RefreshMapMarkerArray();
    void ClearMapMarkerArray();
    void GetMapMarkerArray(BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > & arMarkers) const;
    template <class T> void ForEachMapMarker(const T &arFunc) { CurrentMapMarkers.ForEach(arFunc); }

    template <class T>
    void ForEachRune(T &aFunctor) const {
        for (unsigned int i = 0; i < RunesCast.QSize(); ++i) {
            if (aFunctor(RunesCast[i], i) == BSContainer::Stop)
                break;
        }
    }

    virtual void SetLastRiddenMount(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahMount) { hLastRiddenMount = ahMount; }
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QLastRiddenMount() const { return hLastRiddenMount; }
    unsigned int QActiveCombatantCount() const { return uiActiveCombatantCount; }
    void TrackRune(GrenadeProjectile * apRune);
    void ClearLastOneHandItems();
    void AddLastOneHandItem(const EquippedItem & arEquippedItem);
    unsigned int GetLastOneHandItemCount() const { return LastOneHandItemArray.QSize(); }
    const EquippedItem & GetLastOneHandItem(unsigned int auiIndex) const;
    void SetAssumedIdentity(Actor * apAssumedIdentity);
    bool ClearAssumedIdentity(Actor * apActorMatch);
    Actor * GetAssumedIdentity() const;
    virtual bool IsInFaction(const TESFaction * apFaction) const;
    TESWorldSpace * QCachedWorldSpace() const { return pCachedWorldspace; }
    const NiPoint3 & QExteriorPosition() const { return ExteriorPosition; }
    virtual float CheckClampDamageModifier(const ActorValueInfo & arInfo, float afDelta);
    void HandleAttributeDamaged(const ActorValueInfo & arInfo, float afPercentage);
    virtual bool DrinkPotion(AlchemyItem * apPotion, unsigned int auiStackID);
    unsigned int QSkillTrainings() const;
    void SetSkillTrainings(unsigned int auiTrainings) { uiSkillTrainingsThisLevel = auiTrainings; }
    virtual bool GetIsPlayerOwner() const;
    void AddSayOnceTopicInfo(const TESTopicInfo * apTopicInfo);
    void RemoveSayOnceTopicInfo(const TESTopicInfo * apTopicInfo);
    bool HasSaidTopicInfo(const TESTopicInfo * apTopicInfo) const;
    void UpdateTopicInfoSayOnce();
    void AddRepeatableSpeechChallengeTopicInfo(const TESTopicInfo * apTopicInfo);
    void UpdateRepeatableSpeechChallengeTopicInfo();
    void AddRumorInfo(TESTopicInfo * apInfo);
    void ClearRumorInfos();
    bool HasRumorInfo(TESTopicInfo * apInfo) const;
    unsigned int GetTintingMaskCount(BGSCharacterTint::EntrySlot) const;
    BGSCharacterTint::Entry * GetFirstEntryForSlot(BGSCharacterTint::EntrySlot, unsigned int) const;
    BGSCharacterTint::Entries & QTintingData() const { return *pTintingData; }
    void CopyTintingDataFrom(const BGSCharacterTint::Entries & arEntries);
    void FreeTintingData();
    void SetTintingData(unsigned short ausID, float afValue, unsigned int auiColor);
    void SetComplexionTextureSet(BGSTextureSet *);
    BGSTextureSet * QComplexionTextureSet() const;
    void SetCharGenRace(TESRace * apRace) { pCharGenRace = apRace; }
    TESRace * QCharGenRace() const { return pCharGenRace; }
    virtual bool QCanUpdateSync() const { return !bPositioning; }
    void RefreshMagicForUI();
    bool IsPlayerMovingIntoNewSpace() { return bPositioning || bTransporting; }
    unsigned char QPerkCount() const { return _PerkCount; }
    void SetPerkCount(unsigned char aCount);
    TESTopicInfo * GetChallengeTestInfo() const;
    void SetChallengeTestInfo(TESTopicInfo * apInfo);
    SCENE_ACTION_PLAYER_RESPONSE_TYPE QLastDialogueInput() const { return ePlayerDialogueInput; }
    void SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeInput);
    bool CanSaveOnPause();
    virtual void StartPowerAttackCoolDown();
    virtual bool IsPowerAttackCoolingDown() const;
    virtual bool AddWornItem(TESBoundObject * apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void WornArmorChanged(const BGSObjectInstance &);
    void ClearPrison();
    virtual bool GetAllowPromoteToPersistent() const;
    void ToggleControllerSprint();
    void UpdateHighSpeedLoadingFlag();
    bool QShouldUseHighSpeedLoading() const { return bUseHighSpeedLoading; }
    bool QSprinting() const { return bSprintToggled; }
    void SetActiveSceneAction(bool abFlag) { bSceneActionActive = abFlag; }
    bool QActiveSceneAction() const { return bSceneActionActive; }
    bool QSayingHello() const { return bSayingHello; }
    void SetSayingHello(bool abFlag) { bSayingHello = abFlag; }
    void SetDisabledRadio(bool);
    bool UpdateDialogueMenuFOV(bool abClose);
    void TogglePipboyLight();
    bool IsPipboyLightOn() const;
    void ShowPipboyLight(bool abShow, bool abSkipEffects);
    void UpdatePipboyRadNeedle();
    const BGSNote * QHolotape() const { return pCurrHolotape; }
    void SetHolotape(BGSNote * apHolotape) { pCurrHolotape = apHolotape; }
    const BGSScene * QHoloTapeScene() const;
    bool IsHolotapePlaying(BGSNote * apHolotape) const;
    void PlayHolotape(BGSNote * apHolotape);
    bool PauseHolotape(BGSNote * apHolotape);
    void StopHolotape(BGSNote * apHolotape);
    void PlayHoloTapeSound(bool abPlay);
    void EnableRadio(bool abEnable);
    void NotifyOnLoadItemsInInventory();
    void StartHolotapeSoundfile(BGSSoundDescriptorForm & apSound, const BGSSoundOutput * apOutputModel, const BGSSoundCategory * apCategory);
    bool IsHolotapeSoundFilePlaying() const { return soundHand.IsValid(); }
    void SetStimpakTarget(const ActorValueInfo * apInfo);
    void ClearStimpakTarget() { SetStimpakTarget(0); }
    const ActorValueInfo * QStimpakTarget() const;
    void StartCommandHealTarget(Actor & arActor);
    bool FinishCommandHealTarget();
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY & arePriority) const;
    void SetUpdateAutoAimActor(bool abUpdate) { bUpdateAutoAimActor = abUpdate; }
    void SetAutoReload(bool abAutoReload) { bAutoReload = abAutoReload; }
    void SetVATSCriticalCharge(float afCharge);
    float QVATSCriticalCharge() const { return fVATSCriticalCharge; }
    void SetVATSCriticalCount(const unsigned int auiCriticalCount);
    unsigned int QVATSCriticalCount() const { return uiVATSCriticalCount; }
    unsigned int QMaxVATSCriticalCount() const { return uiMaxVATSCriticalCount; }
    void SetUsingScopeWithOverlay(bool abValue) { bUsingScopeWithOverlay = abValue; }
    bool QUsingScopeWithOverlay() const { return bUsingScopeWithOverlay; }
    void SetSpeechChallengeReward(bool abValue) { bSpeechChallengeReward = abValue; }
    bool QSpeechChallengeReward() const { return bSpeechChallengeReward; }
    void SetBlendingOutFirstPersonRotationOffset(bool abEnable);
    bool QBlendingOutFirstPersonRotationOffset() const { return bBlendOutFirstPersonOffset; }
    bool QQueuedTargetLocIsValid() const { return kQueuedTargetLoc.QIsValid(); }
    NiAVObject * GetVoiceFollowNode();
    void LockOutOfTerminal(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTerminal);
    bool IsLockedOutOfTerminal(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTerminal);
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;
    bool CanActivateAtADistance(TESObjectREFR * apPickRef);
    BGSScene * QSceneAllowsDialogueCamera() {
        if (GetCurrentScene())
            return GetCurrentScene();
        return pAllowDialogueCameraScene;
    }
    BGSScene * QOnlyGetAllowDialogueCameraScene() const { return pAllowDialogueCameraScene; }
    void SetSceneAllowsDialogueCamera(BGSScene * apScene) { pAllowDialogueCameraScene = apScene; }
    unsigned int QDialogueCameraLastSceneID() const { return uiDialogueCameraLastSceneID; }
    void SetDialogueCameraLastSceneID(unsigned int auiSceneID) { uiDialogueCameraLastSceneID = auiSceneID; }
    void SetOnElevator(bool abFlag);
    bool QOnElevator() const { return bOnElevator; }
    TESObjectREFR * QWeaponAmmoRef() const { return pWeaponAmmoRef; }
    void UpdateLoadedAmmoRefCount();
    bool GetCanTravelToDestByFlyingMount(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahDest) const;
    void AddPlayerLight(const NiPointer<NiLight> & aspLight, bool abFirstPerson);
    void RemovePlayerLight(const NiPointer<NiLight> & aspLight, bool abFirstPerson);
    void RemovePlayerLights();
    void SetSteadyingWeapon(bool abSteadying) { bSteadyingWeapon = abSteadying; }
    bool QSteadyingWeapon() const { return bSteadyingWeapon; }
    bool QIdleChatter() { return bIdleChatter; }
    void SetIdleChatter(bool abChatter) { bIdleChatter = abChatter; }
    bool QSwichingPerspectives() { return bSwitchingPerspectives; }
    void UpdateLastKnownGoodNavmeshPosition();
    const NiPoint3A & QLastKnownGoodNavmeshPosition() const { return LastKnownGoodNavmeshPosition; }
    const PlayerCoverData & QCoverData() const { return CoverData; }
    static void RequestSpellExpiredFeedback(MagicItem * apSpell);
    static void ProcessSpellExpiredFeedback();
protected:
    virtual void KillImpl(Actor * apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
    virtual void DoReparentWeapon(const TESObjectWEAP * apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn);
    void DoShow1stPerson(bool abFirstPerson);
    virtual void CreateMovementController();
    virtual void UpdateMotionDrivenState();

    void SetSleeping(int aiHours) {
        aiHours *= 3600;
        if (aiHours < 0)
            aiHours = 0;
        uiSleepSeconds = aiHours;
        bIsSleeping = uiSleepSeconds != 0;
    }

    void SwitchBehaviorGraph();
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event & arEvtC, BSTEventSource<BGSInventoryListEvent::Event> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent & arEvtC, BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const OtherEventEnabledEvent & arEvtC, BSTEventSource<OtherEventEnabledEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent & arEvtC, BSTEventSource<UserEventEnabledEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent & arEvtC, BSTEventSource<TESHitEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const MenuModeChangeEvent & arEvtC, BSTEventSource<MenuModeChangeEvent> * apSrc);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent & arEvtC, BSTEventSource<MenuOpenCloseEvent> * apSrc);
    virtual void DoGetEulerAngles(NiPoint3 & arRetAngles) const;
    virtual bool ShouldRespondToActorCollision(const MovementMessageActorCollision &, const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > &) const {
        return false;
    }
    void PositionPlayer(const NiPoint3 & aPos, const NiPoint3 & aAngle, TESObjectCELL * apCell, bool abResetWeather);
    void PositionPlayerExterior(const NiPoint3 & aPos, const NiPoint3 & aAngle, TESWorldSpace * apWorld, bool abResetWeather);
    void RemoveItemsInJail(bool abOnlyStolen);
    void UpdateTimers(float afDelta);
    void UpdateWhenAIControlledOrDead(float afDelta);
    bool AIControlledActivate();
    virtual bool ShouldDoCharacterUpdate() const { return Is3rdPersonVisible(); }
    void UpdateNearbyMapMarkers();
    void PreloadLinkedAreas();
    virtual void UpdateActor3DPosition();
    virtual bool SetWeaponMagicDrawn(bool abDrawn);
    virtual bool SetSneaking(bool abSneaking);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspAnimGraph);
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> > & arChannelA);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgr);
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject *> & arNodeToAnimateA) const;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspAnimGraph) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr);
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgrC);
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspAnimGraphMgrC) const;
    virtual bool GetAnimationCanBeInterpolated() const;
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData & arUpdateData);
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString> & arBehaviorRootA) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString & arRootNameReplacement) const;
    virtual bool GetBehaviorRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData> & arBehaviorRootA) const;
    virtual const BSFixedString & GetResponseString() const;
    virtual void UpdateCombatControllerSettings() {}
    virtual void UpdateFadeSettings(bhkCharacterController *) {}
    virtual void UpdateCharacterControllerSimulationSettings(bhkCharacterController &) {}
    virtual void PotentiallyFixRagdollState() {}
    void UpdateControllerSprint();
    virtual bool ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData & arData, float afDelta, ActorMotionFeedbackOutput & arRetData);
    virtual void EffectAdded(ActiveEffect * apEffect);
    virtual void EffectRemoved(ActiveEffect * apEffect);
    virtual void EffectActiveStatusChanged(ActiveEffect * apEffect);
    void UpdatePlayerActions();
    virtual bool SetInIronSightsImpl(bool abSighted);
    virtual void SetReloadingImpl(bool abReloading);
    void SetSwitchingPerspectives(bool abSwitchingPerspectives) { bSwitchingPerspectives = abSwitchingPerspectives; }
    void ShowHidePipboyFX(bool abShow);
public:
    void SetCommandActorShouldRespond(bool abTalk) { bSayCommandResponse = abTalk; }
    bool QCommandActorShouldRespond() { return bSayCommandResponse; }
    void SetInLooksMenu(bool abMenu) { bInLooksMenu = abMenu; }
    bool QInLooksMenu() { return bInLooksMenu; }
protected:
    virtual void FilterControllerOutput(const MovementData & arPreviousFrameData, MovementData & arInOutData, float afTimeDelta) const;
    virtual bool ShouldPlayLargeDeltas() const;
    virtual bool IsInCombatStance() const;
    virtual bool DampenRotationInput() const;
    virtual bool DampenInput(float & arAcceleration, float & arDeceleration) const;
    virtual bool IsInThirdPerson() const;
    virtual void FilterDampenedOutput(const MovementData &, MovementData &) const;
    virtual bool ForceWalkBeforeRun() const;
    virtual float GetNormalizedAngleAccelerationMultiplier() const;
    virtual void ValidateNewPath(const MovementMessageNewPath & arNewPathMessage);
public:
    void OnExperienceModified(float aOriginalValue, float aDelta);
    void OnInventoryItemRemoved(TESObjectREFR::RemoveItemData & arData);
    void SetTransporting(bool abTransporting) { bTransporting = abTransporting; }
    bool QTravelUseDoor() const { return bTravelUseDoor; }
    bool QTransporting() const { return bTransporting; }
    bool QOverAutoAimTarget() const { return bOverAutoAimTarget; }
    unsigned int QCharGenHUDMode() const { return CharGenHUDMode; }
    void SetCharGenHUDMode(unsigned int aValue) { CharGenHUDMode = aValue; }
    bool QInsideMemoryHUDMode() const { return bInsideMemoryHUDMode; }
    void SetInsideMemoryHUDMode(bool aValue) { bInsideMemoryHUDMode = aValue; }
    bool QEverModded() const { return bEverModded; }
    void SetEverModded(bool abVal) { bEverModded = abVal; }
    static const char * pProgressEventNames[3];
protected:
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPrisonContainer;
public:
    BSSpinLock ActorToDisplayOnHUDLock;  // 0x628
    BSSpinLock QuestTargetLock;  // 0x630
protected:
    BSTHashMap<const TESFaction *, CrimeGoldStruct, BSTDefaultScatterTable> CrimeGoldMap;  // 0x638
    BSTHashMap<const TESFaction *, StolenItemValueStruct, BSTDefaultScatterTable> StolenItemValueMap;  // 0x668
    PlayerCoverData CoverData;  // 0x698
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCommandWaitMarker;  // 0x6c4
    BSTHashMap<const TESFaction *, FriendshipFactionsStruct, BSTDefaultScatterTable> FactionOwnerFriendsMap;  // 0x6c8
    NiPoint3A LastKnownGoodPosition;  // 0x700
    NiPoint3A LastKnownGoodNavmeshPosition;  // 0x710
    NiPoint3 BulletAutoAim;  // 0x720
    NiPoint3 CachedVelocity;  // 0x72c
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> CurrentMapMarkers;  // 0x738
    BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator> VelocityArray;  // 0x750
    BSTArray<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> RunesCast;  // 0x768
    BSTArray<TESImageSpaceModifier *, BSTArrayHeapAllocator> pAnimationImageSpaceModifierA;  // 0x780
    BSTArray<ImageSpaceModifierInstanceForm *, BSTArrayHeapAllocator> pAnimationImageSpaceInstanceA;  // 0x798
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> PlayerLights;  // 0x7b0
    BSSimpleList<TESQuestStageItem *> listQuestLog;  // 0x7c8
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;  // 0x7d8
    BSTHashMap<TESQuest *, QuestTargetArray *, BSTDefaultScatterTable> QuestTargets;  // 0x7f0
    BSTHashMap<unsigned int, SayOnceTimeStampStruct, BSTDefaultScatterTable> CurrentSayOnceInfosMap;  // 0x820
    BSTHashMap<unsigned int, SayOnceTimeStampStruct, BSTDefaultScatterTable> CurrentSpeechRepeatMap;  // 0x850
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > DroppedRefList;  // 0x880
    NiTMap<unsigned int, unsigned char> RandomDoorSpaceMap;  // 0x890
    TESWorldSpace * pCachedWorldspace;  // 0x8b0
    NiPoint3 ExteriorPosition;  // 0x8b8
    BSTSmallArray<SubgraphHandle, 2> PipboyAnimSubGraph;  // 0x8c8
    PLAYER_TARGET_LOC kQueuedTargetLoc;  // 0x8e8
    PLAYER_TARGET_LOC QueuedFlightLoc;  // 0x948
    NiPoint3A FlightGridCenter;  // 0x9b0
    BSPathingSolution * pFlightMountPathingSolution;  // 0x9c0
    const TESObjectCELL * pFlightMountPreloadCell;  // 0x9c8
    BSSoundHandle MagicFailureSound;  // 0x9d0
    BSTArray<unsigned int, BSTArrayHeapAllocator> RumorTopicInfoList;  // 0x9d8
    unsigned int TestChallangeInfoID;  // 0x9f0
public:
    DialoguePackage * pClosestConversation;  // 0x9f8
protected:
    DialoguePackage * pAIConversationRunning;  // 0xa00
    int iNumberofStealWarnings;  // 0xa08
    float fStealWarningTimer;  // 0xa0c
    int iNumberofPickpocketWarnings;  // 0xa10
    float fPickPocketWarningTimer;  // 0xa14
    AITimeStamp WarnToLeaveTimeStamp;  // 0xa18
    AITimeStamp UsingTeleportDoorTimeStamp;  // 0xa1c
    NiPointer<ImageSpaceModifierInstanceDOF> spIronsightsDOFInstance;  // 0xa20
    TESFaction * pCurrentPrisonFaction;  // 0xa28
    unsigned int iJailSentence;  // 0xa30
    NiPointer<NiAVObject> spAutoAimDebugSphere;  // 0xa38
    BGSNote * pCurrHolotape;  // 0xa40
    BSSoundHandle soundHand;  // 0xa48
    int iVampireFeedDetection;  // 0xa50
    unsigned int uiMapMarkerIterator;  // 0xa54
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hForceActivateRef;  // 0xa58
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLoopingActivateRef;  // 0xa5c
    unsigned int uiDialogueCameraLastSceneID;  // 0xa60
    PlayerCharacter::PlayerActionObject PlayerActionObjectsA[15];  // 0xa64
    PLAYER_ACTION eMostRecentAction;  // 0xb18
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorDoingPlayerCommand;  // 0xb1c
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;  // 0xb20
    BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator> GrabSpringA;  // 0xb38
    NiPoint3 GrabUserRotation;  // 0xb50
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGrabbedObject;  // 0xb5c
    float fGrabObjectWeight;  // 0xb60
    float fGrabDistance;  // 0xb64
    unsigned int uiSecondsToSleepPerUpdate;  // 0xb68
    unsigned int uiSleepSeconds;  // 0xb6c
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> sp1stPersonBipedAnim;  // 0xb70
    NiPointer<NiNode> sp1stPerson3D;  // 0xb78
    NiAVObject * p1stPersonTorso;  // 0xb80
    NiAVObject * p1stPersonEye;  // 0xb88
    float fEyeHeight;  // 0xb90
    float fGreetTimer;  // 0xb94
    float fEncumberedTimer;  // 0xb98
    float fPowerAttackTimer;  // 0xb9c
    float fAutoReloadTimer;  // 0xba0
    float fPivotToFaceCamera;  // 0xba4
    int ihourstosleep;  // 0xba8
    int iAmountStolenSold;  // 0xbac
    unsigned int uiValueStolen;  // 0xbb0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastRiddenMount;  // 0xbb4
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLightTarget;  // 0xbb8
    float fSortActorDistanceTimer;  // 0xbbc
    float fSitHeadingDelta;  // 0xbc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;  // 0xbc4
    TeleportPath * pPlayerMarkerPath;  // 0xbc8
    unsigned int uiSkillTrainingsThisLevel;  // 0xbd0
    TESClass * pDefaultClass;  // 0xbd8
    unsigned int pCrimeCounts[7];  // 0xbe0
    AlchemyItem * pPendingPoison;  // 0xc00
    unsigned __int64 iLastPlayingTimeUpdate;  // 0xc08
    unsigned __int64 iTotalPlayingTime;  // 0xc10
    unsigned int iCharacterSeed;  // 0xc18
    TESForm * pLastKnownGoodLocation;  // 0xc20
    NiPointer<BSLight> sp1stPersonLight;  // 0xc28
    NiPointer<BSLight> sp3rdPersonLight;  // 0xc30
    NiPointer<BSLight> spPipboyLight;  // 0xc38
    NiPointer<NiLight> spNiPipboyLight;  // 0xc40
    float fDropAngleMod;  // 0xc48
    float fLastDropAngleMod;  // 0xc4c
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;  // 0xc50
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHomingTarget;  // 0xc68
    float fHomingTargetTimer;  // 0xc6c
    NiPointer<NiAVObject> spTargeted3D;  // 0xc70
    CombatGroup * pCombatGroup;  // 0xc78
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> ActorsToDisplayOnTheHUDArray;  // 0xc80
    BSTArray<EquippedItem, BSTArrayHeapAllocator> LastOneHandItemArray;  // 0xc98
    unsigned int iTeammateCount;  // 0xcb0
    float fCombatTimer;  // 0xcb4
    float fYieldTimer;  // 0xcb8
    float fChaseTimer;  // 0xcbc
    float fDrawSheatheSafetyTimer;  // 0xcc0
    unsigned int uiActiveCombatantCount;  // 0xcc4
    BGSLocation * pCurrentLocation;  // 0xcc8
    AITimeStamp fCachedVelocityTimeStamp;  // 0xcd0
    float fTelekinesisDistance;  // 0xcd4
    float fCommandTimer;  // 0xcd8
    float fDialogueCameraChangeRate;  // 0xcdc
    float fFireWeaponEventTimer;  // 0xce0
    DEFAULT_OBJECT aeAnimationObjectAction;  // 0xce4
    PlayerCharacter::GrabbingType eGrabType;  // 0xce8
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAssumedIdentity;  // 0xcec
    char cMurder;  // 0xcf0
    unsigned char _PerkCount;  // 0xcf1
    unsigned char byCharGenFlag;  // 0xcf2
    Crime * pResistArrestCrime;  // 0xcf8
    BGSCharacterTint::Entries * pTintingData;  // 0xd00
    BGSTextureSet * pComplexion;  // 0xd08
    TESRace * pCharGenRace;  // 0xd10
    EffectSetting * pCurrentAlchemyEffect;  // 0xd18
    ItemChange * pCurrentTemperingInventoryItem;  // 0xd20
    TESObjectREFR * pCommandTarget;  // 0xd28
    TESObjectREFR * pWalkThroughDoor;  // 0xd30
    COMMAND_TYPE eCurrentCommand;  // 0xd38
    SCENE_ACTION_PLAYER_RESPONSE_TYPE ePlayerDialogueInput;  // 0xd3c
    const ActorValueInfo * pStimpakTarget;  // 0xd40
    float fVATSCriticalCharge;  // 0xd48
    unsigned int uiVATSCriticalCount;  // 0xd4c
    unsigned int uiMaxVATSCriticalCount;  // 0xd50
    float fTimeBlendingOutFirstPersonOffset;  // 0xd54
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastMagnetismActor;  // 0xd58
    NiPoint3 MagnetismActorPos;  // 0xd5c
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorkstationBeingLeft;  // 0xd68
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorLeavingWorkstation;  // 0xd6c
    BGSScene * pAllowDialogueCameraScene;  // 0xd70
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHelloActor;  // 0xd78
    TESObjectREFR * pWeaponAmmoRef;  // 0xd80
    int EquippingAmmoCount;  // 0xd88
    float fDialogueCameraResumeTimer;  // 0xd8c
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;  // 0xd90
    TeleportPath * pLastUsedPowerArmorMarkerPath;  // 0xd98
    TESObjectWEAP * pLastUsedThrownWeapon;  // 0xda0
    BSSoundHandle hPowerArmorInteriorSoundHandle;  // 0xda8
    BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float>, BSTArrayHeapAllocator> LockedTerminalsA;  // 0xdb0
    BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator> BoneMapping1stTo3rdA;  // 0xdc8
#ifdef BETAVERSION
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> a1stPersonCulledNodes;  // 0xe10
#endif
    BSTOptional<XPChangeData> SyncedXPChange;  // 0xde0
    DialogueQueuedControlsSwitch eQueuedSwitch;  // 0xdf4
    unsigned int CharGenHUDMode;  // 0xdf8
    bool bInsideMemoryHUDMode : 1;  // 0xdfc
    bool bXPSyncedWithHUDNotification : 1;  // 0xdfc
    bool bTravelUseDoor : 1;  // 0xdfc
    bool bTransporting : 1;  // 0xdfc
    bool bOverAutoAimTarget : 1;  // 0xdfc
    bool bShowQuestItemsInInventory : 1;  // 0xdfc
    bool bHostileDetection : 1;  // 0xdfc
    bool bEscaping : 1;  // 0xdfc
    bool bForceQuestTargetRepath : 1;  // 0xdfd
    bool bSpeaking : 1;  // 0xdfd
    bool bIsSleeping : 1;  // 0xdfd
    bool bActorinSneakRange : 1;  // 0xdfd
    bool bGreetingPlayer : 1;  // 0xdfd
    bool bBeenAttacked : 1;  // 0xdfd
    bool bAllowEGMCacheClear : 1;  // 0xdfd
    bool bAiControlledToPos : 1;  // 0xdfd
    bool bAiControlledFromPos : 1;  // 0xdfe
    bool bAiControlledPackage : 1;  // 0xdfe
    bool bReturnToLastKnownGoodPosition : 1;  // 0xdfe
    bool bBeingChased : 1;  // 0xdfe
    bool bIs3rdPersonModelShown : 1;  // 0xdfe
    bool bHideFirstPersonGeometry : 1;  // 0xdfe
    bool bInsufficientChargeMessageShownL : 1;  // 0xdfe
    bool bInsufficientChargeMessageShownR : 1;  // 0xdfe
    bool bTarget3DDistant : 1;  // 0xdff
    bool bPlayerInCombat : 1;  // 0xdff
    bool bAttemptedYieldInCurrentCombat : 1;  // 0xdff
    bool bCurrentAlchemyIsPoison : 1;  // 0xdff
    bool bPositioning : 1;  // 0xdff
    bool bCrimeReporting : 1;  // 0xdff
    bool bHealthTutorialShown : 1;  // 0xdff
    bool bMagickaTutorialShown : 1;  // 0xdff
    bool bStaminaTutorialShown : 1;  // 0xe00
    bool bGoToJailQueued : 1;  // 0xe00
    bool bDoorAutosaveQueued : 1;  // 0xe00
    bool bSprintToggled : 1;  // 0xe00
    bool bUseHighSpeedLoading : 1;  // 0xe00
    bool bSceneActionActive : 1;  // 0xe00
    bool bSayingHello : 1;  // 0xe00
    bool bDisabledRadio : 1;  // 0xe00
    bool bUpdateAutoAimActor : 1;  // 0xe01
    bool bAutoReload : 1;  // 0xe01
    bool bUsingScopeWithOverlay : 1;  // 0xe01
    bool bSteadyingWeapon : 1;  // 0xe01
    bool bSpeechChallengeReward : 1;  // 0xe01
    bool bBlendOutFirstPersonOffset : 1;  // 0xe01
    bool bDialogueCameraConsiderResume : 1;  // 0xe01
    bool bShouldFollowerSupressIdleChatter : 1;  // 0xe01
    bool bIdleChatter : 1;  // 0xe02
    bool bSwitchingPerspectives : 1;  // 0xe02
    bool bOnElevator : 1;  // 0xe02
    bool bSayCommandResponse : 1;  // 0xe02
    bool bInLooksMenu : 1;  // 0xe02
    bool bPlayingTimeFrozen : 1;  // 0xe02
    bool bEverModded : 1;  // 0xe02
};

extern NiPointer<PlayerCharacter> pPlayer;
