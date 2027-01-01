#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmenu/ui.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/lockpickingmenu.h"
#include "game/interface/menus/sleepwaitmenu.h"
#include "game/misc/calendar.h"
#include "game/misc/testrackedevents.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/ingredientitem.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/handletypes.h"
#include "shared/misc/workshop.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectbook.h"
#include "shared/tesforms/objects/tesobjectcont.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesworldspace.h"

extern BGSDefaultObject FeaturedItem_DO;
namespace TESTrackedEvents { extern BSFixedString strSkillBooksRead; }
namespace MiscStatManager { int Increment(const BSFixedString &, bool); }
namespace TESTrackedEvents { extern BSFixedString strFusionCoresConsumed; }
namespace TESTrackedEvents { extern BSFixedString strCoresEjected; }
namespace TESTrackedEvents { extern BSFixedString strTimesAddicted; }
namespace TESTrackedEvents { extern BSFixedString strJunkCollected; }
namespace MiscStatManager { int ModVal(const BSFixedString &, int, bool); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace TESTrackedEvents { extern BSFixedString strPantsExploded; }
namespace TESTrackedEvents { extern BSFixedString strDaysPassed; }
namespace TESTrackedEvents { extern BSFixedString strDaysSurvived; }
namespace TESTrackedEvents { extern BSFixedString strSpeechSuccesses; }
namespace TESTrackedEvents { extern BSFixedString strComputersHacked; }
namespace TESTrackedEvents { extern BSFixedString strItemsStolen; }
namespace TESTrackedEvents { extern BSFixedString strItemsScrapped; }
namespace TESTrackedEvents { extern BSFixedString strObjectsBuilt; }
namespace TESTrackedEvents { extern BSFixedString strMinesDisarmed; }
namespace TESTrackedEvents { extern BSFixedString strMysteriousStrangerVisits; }
namespace TESTrackedEvents { extern BSFixedString strSurvivalLevelUps; }
namespace TESTrackedEvents { extern const BSFixedString strPlantsHarvested; }
extern BGSDefaultObject ActorTypeCreatureDLC03_DO;
extern BGSDefaultObject ActorTypeCreatureNukaWorld_DO;
namespace ActorUtils { bool IsLegendaryNPC(const TESObjectREFR &); }
extern BGSDefaultObject NukaColaSpell_DO;
namespace TESTrackedEvents { extern const BSFixedString strCreaturesKilled; }
namespace TESTrackedEvents { extern const BSFixedString strCreaturesKilledDLC03; }
namespace TESTrackedEvents { extern const BSFixedString strCreaturesKilledNukaWorld; }
namespace TESTrackedEvents { extern const BSFixedString strLegendaryEnemiesKilled; }
extern BGSDefaultObject ActorTypeHuman_DO;
extern BGSDefaultObject ActorTypeSynth_DO;
extern BGSDefaultObject ActorTypeTurret_DO;
namespace TESTrackedEvents { extern const BSFixedString strAnimalsKilled; }
namespace TESTrackedEvents { extern const BSFixedString strPeopleKilled; }
namespace TESTrackedEvents { extern const BSFixedString strRobotsKilled; }
namespace TESTrackedEvents { extern const BSFixedString strSynthsKilled; }
namespace TESTrackedEvents { extern const BSFixedString strTurretsKilled; }
extern BGSDefaultObject KeywordStimpakObject;
extern BGSDefaultObject RadAwayObject;
extern BGSDefaultObject RadXObject;
namespace TESTrackedEvents { extern const BSFixedString strChemsTaken; }
namespace TESTrackedEvents { extern const BSFixedString strFoodEaten; }
namespace TESTrackedEvents { extern const BSFixedString strRadAwayTaken; }
namespace TESTrackedEvents { extern const BSFixedString strRadXTaken; }
namespace TESTrackedEvents { extern const BSFixedString strStimpaksTaken; }
extern BGSDefaultObject LootableChestKeyword_DO;
namespace TESTrackedEvents { extern const BSFixedString strChestsLooted; }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
namespace TESTrackedEvents { extern const BSFixedString strCapsFound; }
namespace TESTrackedEvents { extern const BSFixedString strMostCapsCarried; }
namespace TESTrackedEvents { extern const BSFixedString strBoSQuestsCompleted; }
namespace TESTrackedEvents { extern const BSFixedString strDLC01QuestsCompleted; }
namespace TESTrackedEvents { extern const BSFixedString strInstQuestsCompleted; }
namespace TESTrackedEvents { extern const BSFixedString strMMQuestsCompleted; }
namespace TESTrackedEvents { extern const BSFixedString strMainQuestsCompleted; }
namespace TESTrackedEvents { extern const BSFixedString strQuestsCompleted; }
namespace TESTrackedEvents { extern const BSFixedString strRRQuestsCompleted; }
namespace TESTrackedEvents { extern const BSFixedString strSideQuestsCompleted; }
namespace TESTrackedEvents { extern const BSFixedString strMiscObjectivesCompleted; }
namespace TESTrackedEvents { extern const BSFixedString strTrespasses; }
namespace TESTrackedEvents { extern const BSFixedString strFatmanDeaths; }
namespace TESTrackedEvents { extern const BSFixedString strHoursSlept; }
namespace TESTrackedEvents { extern const BSFixedString strHoursWaiting; }
namespace TESTrackedEvents { extern const BSFixedString strBackstabs; }
namespace TESTrackedEvents { extern const BSFixedString strCriticalStrikes; }
namespace TESTrackedEvents { extern const BSFixedString strSneakAttacks; }
namespace TESTrackedEvents { extern const BSFixedString strWeaponsDisarmed; }
namespace TESTrackedEvents { extern const BSFixedString strPocketsPicked; }
extern BGSDefaultObject CraftedItemDLC03_DO;
extern BGSDefaultObject NukaColaRecipe_DO;
extern BGSDefaultObject WorkbenchChemlabKeyword_DO;
extern BGSDefaultObject WorkbenchCookingKeyword_DO;
namespace TESTrackedEvents { extern const BSFixedString strArmorImproved; }
namespace TESTrackedEvents { extern const BSFixedString strChemsCrafted; }
namespace TESTrackedEvents { extern const BSFixedString strFoodCooked; }
namespace TESTrackedEvents { extern const BSFixedString strItemsCraftedDLC03; }
namespace TESTrackedEvents { extern const BSFixedString strNukaColaFlavorsCreated; }
namespace TESTrackedEvents { extern const BSFixedString strRobotsImproved; }
namespace TESTrackedEvents { extern const BSFixedString strWeaponsImproved; }
extern BGSDefaultObject WorldSpaceDLC03_DO;
namespace TESTrackedEvents { extern const BSFixedString strLocationsDiscovered; }
namespace TESTrackedEvents { extern const BSFixedString strLocationsDiscoveredDLC03; }
namespace { extern HarvestToMiscStatHandler HarvestHandler; }
namespace { extern ActorKillToMiscStatHandler ActorKillHandler; }
namespace { extern ActorItemEquippedToMiscStatHandler ActorItemEquippedHandler; }
namespace { extern FusionCoreConsumedToMiscStatHandler FusionCoreConsumedHandler; }
namespace { extern FusionCoreEjectedToMiscStatHandler FusionCoreEjectedHandler; }
namespace { extern PlayerAddictedToMiscStatHandler PlayerAddictedHandler; }
namespace { extern BookReadToMiscStatHandler BookReadHandler; }
namespace { extern ChestLootedToMiscStatHandler ChestLootedHandler; }
namespace { extern InventoryToMiscStatHandler InventoryMiscStatHandler; }
namespace { extern JunkItemFoundStatHandler JunkItemFoundHandler; }
namespace { extern InventoryKillStatHandler InventoryKillHandler; }
namespace { extern QuestStatusToMiscStatHandler QuestStatusHandler; }
namespace { extern ObjectiveStateToMiscStatHandler ObjectiveStateHandler; }
namespace { extern TrespassToMiscStatHandler TrespassHandler; }
namespace { extern FatmanDeathsToMiscStatHandler FatmanDeathsHandler; }
namespace { extern HoursPassedToMiscStatHandler HoursPassedHandler; }
namespace { extern DaysPassedToMiscStatHandler DaysPassedMiscHandler; }
namespace { extern CriticalHitToMiscStatHandler CriticalHitMiscHandler; }
namespace { extern DisarmedToMiscStatHandler DisarmedMiscHandler; }
namespace { extern SpeechChallengeSucceededStatHandler SpeechChallengeSucceededMiscHandler; }
namespace { extern ItemsPickpocketedToMiscStatHandler ItemsPickpocketedMiscHandler; }
namespace { extern TerminalsHackedToMiscStatHandler TerminalsHackedMiscHandler; }
namespace { extern ItemsStolenToMiscStatHandler ItemsStolenMiscHandler; }
namespace { extern ItemCraftedToMiscStatHandler ItemCraftedMiscHandler; }
namespace { extern ItemScrappedToMiscStatHandler ItemScrappedMiscHandler; }
namespace { extern ItemPlacedToMiscStatHandler ItemPlacedMiscHandler; }
namespace { extern MineDisarmedToMiscStatHandler MineDisarmedMiscHandler; }
namespace { extern MysteriousStrangerToMiscStatHandler MysteriousStrangerMiscHandler; }
namespace { extern LevelIncreaseToMiscStatHandler LevelIncreaseMiscHandler; }
namespace { extern LocationDiscoveryMiscStatHandler LocationDiscoveryHandler; }
namespace { extern MiscStatIncrementer<CorpseEaten::Event> CorpseEatenMiscHandler; }
namespace TESTrackedEvents { extern const BSFixedString strCorpsesEaten; }
namespace { extern MiscStatIncrementer<SandmanKill::Event> SandmanKillMiscHandler; }
namespace TESTrackedEvents { extern const BSFixedString strSandmanKills; }
namespace { extern MiscStatIncrementer<BobbleheadCollected::Event> BobbleheadCollectedMiscHandler; }
namespace TESTrackedEvents { extern const BSFixedString strBobbleheadsCollected; }
namespace { extern MiscStatIncrementer<AssaultCrime::Event> AssaultsMiscHandler; }
namespace TESTrackedEvents { extern const BSFixedString strAssaults; }
namespace { extern MiscStatIncrementer<MurderCrime::Event> MurdersMiscHandler; }
namespace TESTrackedEvents { extern const BSFixedString strMurders; }
namespace { extern MiscStatIncrementer<LocksPicked::Event> LocksPickedMiscHandler; }
namespace TESTrackedEvents { extern const BSFixedString strLocksPicked; }
namespace { extern MiscStatIncrementer<LocationCleared::Event> DungeonClearedHandler; }
namespace TESTrackedEvents { extern const BSFixedString strDungeonsCleared; }
namespace { extern MiscStatIncrementer<InvestmentMade::Event> InvestmentMadeHandler; }
namespace TESTrackedEvents { extern const BSFixedString strInvestmentsMade; }
namespace { extern MiscStatIncrementer<RicochetHit::Event> RicochetHandler; }
namespace TESTrackedEvents { extern const BSFixedString strRicochets; }
#undef BS_FILE
#define BS_FILE "Misc\\TESTrackedEvents.cpp"
namespace ActorItemEquipped { void RegisterSink(BSTEventSink<ActorItemEquipped::Event> *); void UnregisterSink(BSTEventSink<ActorItemEquipped::Event> *); }
namespace ActorKill { void RegisterSink(BSTEventSink<ActorKill::Event> *); void UnregisterSink(BSTEventSink<ActorKill::Event> *); }
namespace AssaultCrime { void RegisterSink(BSTEventSink<AssaultCrime::Event> *); void UnregisterSink(BSTEventSink<AssaultCrime::Event> *); }
namespace BobbleheadCollected { void RegisterSink(BSTEventSink<BobbleheadCollected::Event> *); void UnregisterSink(BSTEventSink<BobbleheadCollected::Event> *); }
namespace BooksRead { void RegisterSink(BSTEventSink<BooksRead::Event> *); void UnregisterSink(BSTEventSink<BooksRead::Event> *); }
namespace ChestLooted { void RegisterSink(BSTEventSink<ChestLooted::Event> *); void UnregisterSink(BSTEventSink<ChestLooted::Event> *); }
namespace CorpseEaten { void RegisterSink(BSTEventSink<CorpseEaten::Event> *); void UnregisterSink(BSTEventSink<CorpseEaten::Event> *); }
namespace CriticalHitEvent { void RegisterSink(BSTEventSink<CriticalHitEvent::Event> *); void UnregisterSink(BSTEventSink<CriticalHitEvent::Event> *); }
namespace DaysPassed { void RegisterSink(BSTEventSink<DaysPassed::Event> *); void UnregisterSink(BSTEventSink<DaysPassed::Event> *); }
namespace DisarmedEvent { void RegisterSink(BSTEventSink<DisarmedEvent::Event> *); void UnregisterSink(BSTEventSink<DisarmedEvent::Event> *); }
namespace FatmanDeaths { void RegisterSink(BSTEventSink<FatmanDeaths::Event> *); void UnregisterSink(BSTEventSink<FatmanDeaths::Event> *); }
namespace FusionCoreConsumed { void RegisterSink(BSTEventSink<FusionCoreConsumed::Event> *); void UnregisterSink(BSTEventSink<FusionCoreConsumed::Event> *); }
namespace FusionCoreEjected { void RegisterSink(BSTEventSink<FusionCoreEjected::Event> *); void UnregisterSink(BSTEventSink<FusionCoreEjected::Event> *); }
namespace HoursPassed { void RegisterSink(BSTEventSink<HoursPassed::Event> *); void UnregisterSink(BSTEventSink<HoursPassed::Event> *); }
namespace InventoryKill { void RegisterSink(BSTEventSink<InventoryKill::Event> *); void UnregisterSink(BSTEventSink<InventoryKill::Event> *); }
namespace InvestmentMade { void RegisterSink(BSTEventSink<InvestmentMade::Event> *); void UnregisterSink(BSTEventSink<InvestmentMade::Event> *); }
namespace ItemCrafted { void RegisterSink(BSTEventSink<ItemCrafted::Event> *); void UnregisterSink(BSTEventSink<ItemCrafted::Event> *); }
namespace ItemPickpocketed { void RegisterSink(BSTEventSink<ItemPickpocketed::Event> *); void UnregisterSink(BSTEventSink<ItemPickpocketed::Event> *); }
namespace ItemSteal { void RegisterSink(BSTEventSink<ItemSteal::Event> *); void UnregisterSink(BSTEventSink<ItemSteal::Event> *); }
namespace JunkItemFound { void RegisterSink(BSTEventSink<JunkItemFound::Event> *); void UnregisterSink(BSTEventSink<JunkItemFound::Event> *); }
namespace LevelIncrease { void RegisterSink(BSTEventSink<LevelIncrease::Event> *); void UnregisterSink(BSTEventSink<LevelIncrease::Event> *); }
namespace LocationCleared { void RegisterSink(BSTEventSink<LocationCleared::Event> *); void UnregisterSink(BSTEventSink<LocationCleared::Event> *); }
namespace LocksPicked { void RegisterSink(BSTEventSink<LocksPicked::Event> *); void UnregisterSink(BSTEventSink<LocksPicked::Event> *); }
namespace MineDisarmed { void RegisterSink(BSTEventSink<MineDisarmed::Event> *); void UnregisterSink(BSTEventSink<MineDisarmed::Event> *); }
namespace MurderCrime { void RegisterSink(BSTEventSink<MurderCrime::Event> *); void UnregisterSink(BSTEventSink<MurderCrime::Event> *); }
namespace MysteriousStrangerVisits { void RegisterSink(BSTEventSink<MysteriousStrangerVisits::Event> *); void UnregisterSink(BSTEventSink<MysteriousStrangerVisits::Event> *); }
namespace ObjectiveState { void RegisterSink(BSTEventSink<ObjectiveState::Event> *); void UnregisterSink(BSTEventSink<ObjectiveState::Event> *); }
namespace PlayerAddicted { void RegisterSink(BSTEventSink<PlayerAddicted::Event> *); void UnregisterSink(BSTEventSink<PlayerAddicted::Event> *); }
namespace QuestStatus { void RegisterSink(BSTEventSink<QuestStatus::Event> *); void UnregisterSink(BSTEventSink<QuestStatus::Event> *); }
namespace RicochetHit { void RegisterSink(BSTEventSink<RicochetHit::Event> *); void UnregisterSink(BSTEventSink<RicochetHit::Event> *); }
namespace SandmanKill { void RegisterSink(BSTEventSink<SandmanKill::Event> *); void UnregisterSink(BSTEventSink<SandmanKill::Event> *); }
namespace SpeechChallengeSucceeded { void RegisterSink(BSTEventSink<SpeechChallengeSucceeded::Event> *); void UnregisterSink(BSTEventSink<SpeechChallengeSucceeded::Event> *); }
namespace TESHarvestEvent { void RegisterSink(BSTEventSink<TESHarvestEvent::ItemHarvested> *); void UnregisterSink(BSTEventSink<TESHarvestEvent::ItemHarvested> *); }
namespace TerminalHacked { void RegisterSink(BSTEventSink<TerminalHacked::Event> *); void UnregisterSink(BSTEventSink<TerminalHacked::Event> *); }
namespace TravelMarkerStateChange { void RegisterSink(BSTEventSink<TravelMarkerStateChange::Event> *); void UnregisterSink(BSTEventSink<TravelMarkerStateChange::Event> *); }
namespace Trespass { void RegisterSink(BSTEventSink<Trespass::Event> *); void UnregisterSink(BSTEventSink<Trespass::Event> *); }
namespace TESTrackedEvents { void InstallStats(); }

namespace {

template <class T>
MiscStatIncrementer<T>::MiscStatIncrementer(const BSFixedString &arStatID, bool abShouldSendUpdateEvent)
    : rStatID(arStatID), bShouldSendUpdateEvent(abShouldSendUpdateEvent) {}

template <class T>
BSEventNotifyControl MiscStatIncrementer<T>::ProcessEvent(const T &, BSTEventSource<T> *) {
    MiscStatManager::Increment(rStatID, bShouldSendUpdateEvent);
    return Continue;
}

BSEventNotifyControl HarvestToMiscStatHandler::ProcessEvent(const TESHarvestEvent::ItemHarvested &arEvt,
                                                            BSTEventSource<TESHarvestEvent::ItemHarvested> *) {
    if (arEvt.pHarvestedBy && arEvt.pHarvestedBy->QIsPlayer() && arEvt.pItemHarvested)
        MiscStatManager::Increment(TESTrackedEvents::strPlantsHarvested, true);
    return Continue;
}

HarvestToMiscStatHandler HarvestHandler;

ActorKillToMiscStatHandler::ActorKillToMiscStatHandler() {
    bSpecialKeywordMatch = false;
}

BSEventNotifyControl ActorKillToMiscStatHandler::ProcessEvent(const ActorKill::Event &arEvt, BSTEventSource<ActorKill::Event> *) {
    if (arEvt.pVictim && arEvt.pKiller && arEvt.pKiller->QIsPlayer()) {
        TESRace *pvictimRace = arEvt.pVictim->GetRace();
        if (pvictimRace) {
            bSpecialKeywordMatch = false;
            pvictimRace->ForEachKeyword(*this);
            if (!bSpecialKeywordMatch)
                MiscStatManager::Increment(TESTrackedEvents::strCreaturesKilled, true);

            BGSKeyword *pactorTypeCreatureNukaWorld = ActorTypeCreatureNukaWorld_DO.QFormT<BGSKeyword>();
            if (arEvt.pVictim->HasKeyword(ActorTypeCreatureDLC03_DO.QFormT<BGSKeyword>(), nullptr))
                MiscStatManager::Increment(TESTrackedEvents::strCreaturesKilledDLC03, true);
            if (arEvt.pVictim->HasKeyword(pactorTypeCreatureNukaWorld, nullptr)) {
                SpellItem *pitem = NukaColaSpell_DO.QFormT<SpellItem>();
                if (pitem && pPlayer->IsSpellTarget(pitem))
                    MiscStatManager::Increment(TESTrackedEvents::strCreaturesKilledNukaWorld, true);
            }
        }

        if (ActorUtils::IsLegendaryNPC(*arEvt.pVictim))
            MiscStatManager::Increment(TESTrackedEvents::strLegendaryEnemiesKilled, true);
    }
    return Continue;
}

BSContainer::ForEachResult ActorKillToMiscStatHandler::operator()(const BGSKeyword *apKeyword) {
    const BGSKeyword *pkwPerson = static_cast<BGSKeyword *>(ActorTypeHuman_DO.QForm());
    const BGSKeyword *pkwAnimal = static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_ANIMAL_KEYWORD));
    const BGSKeyword *pkwRobot = static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_ROBOT_KEYWORD));

    if (apKeyword == ActorTypeSynth_DO.QForm()) {
        MiscStatManager::Increment(TESTrackedEvents::strSynthsKilled, true);
        bSpecialKeywordMatch = true;
    } else if (apKeyword == pkwPerson) {
        MiscStatManager::Increment(TESTrackedEvents::strPeopleKilled, true);
        bSpecialKeywordMatch = true;
    } else if (apKeyword == pkwAnimal) {
        MiscStatManager::Increment(TESTrackedEvents::strAnimalsKilled, true);
        bSpecialKeywordMatch = true;
    } else if (apKeyword == pkwRobot) {
        MiscStatManager::Increment(TESTrackedEvents::strRobotsKilled, true);
        bSpecialKeywordMatch = true;
    } else if (apKeyword == ActorTypeTurret_DO.QForm()) {
        MiscStatManager::Increment(TESTrackedEvents::strTurretsKilled, true);
        bSpecialKeywordMatch = true;
    }
    return BSContainer::Continue;
}

ActorKillToMiscStatHandler ActorKillHandler;

BSEventNotifyControl ActorItemEquippedToMiscStatHandler::ProcessEvent(const ActorItemEquipped::Event &arEvt,
                                                                      BSTEventSource<ActorItemEquipped::Event> *) {
    if (arEvt.pItem && arEvt.pEquipper && arEvt.pEquipper->QIsPlayer()) {
        if (arEvt.pItem->GetFormType() == ALCH_ID) {
            const AlchemyItem *palchItem = static_cast<const AlchemyItem *>(arEvt.pItem);
            if (palchItem->HasKeyword(static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_FOOD_KEYWORD)), nullptr))
                MiscStatManager::Increment(TESTrackedEvents::strFoodEaten, true);
            else if (palchItem->HasKeyword(static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_CHEM_KEYWORD)), nullptr))
                MiscStatManager::Increment(TESTrackedEvents::strChemsTaken, true);

            if (palchItem->HasKeyword(KeywordStimpakObject.QFormT<BGSKeyword>(), nullptr))
                MiscStatManager::Increment(TESTrackedEvents::strStimpaksTaken, true);
            else if (palchItem == RadAwayObject.QForm())
                MiscStatManager::Increment(TESTrackedEvents::strRadAwayTaken, true);
            else if (palchItem == RadXObject.QForm())
                MiscStatManager::Increment(TESTrackedEvents::strRadXTaken, true);
        } else if (arEvt.pItem->GetFormType() == INGR_ID) {
            if (static_cast<const IngredientItem *>(arEvt.pItem)->IsFood())
                MiscStatManager::Increment(TESTrackedEvents::strFoodEaten, true);
        }
    }
    return Continue;
}

ActorItemEquippedToMiscStatHandler ActorItemEquippedHandler;

BSEventNotifyControl FusionCoreConsumedToMiscStatHandler::ProcessEvent(const FusionCoreConsumed::Event &arEvent,
                                                                       BSTEventSource<FusionCoreConsumed::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strFusionCoresConsumed, true);
    return Continue;
}

FusionCoreConsumedToMiscStatHandler FusionCoreConsumedHandler;

BSEventNotifyControl FusionCoreEjectedToMiscStatHandler::ProcessEvent(const FusionCoreEjected::Event &arEvent,
                                                                      BSTEventSource<FusionCoreEjected::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strCoresEjected, true);
    return Continue;
}

FusionCoreEjectedToMiscStatHandler FusionCoreEjectedHandler;

BSEventNotifyControl PlayerAddictedToMiscStatHandler::ProcessEvent(const PlayerAddicted::Event &arEvent,
                                                                   BSTEventSource<PlayerAddicted::Event> *apTEventSource) {
    if (arEvent.pChem)
        MiscStatManager::Increment(TESTrackedEvents::strTimesAddicted, true);
    return Continue;
}

PlayerAddictedToMiscStatHandler PlayerAddictedHandler;

BSEventNotifyControl BookReadToMiscStatHandler::ProcessEvent(const BooksRead::Event &arEvent,
                                                             BSTEventSource<BooksRead::Event> *apTEventSource) {
    if (arEvent.pBook && arEvent.pBook->HasKeyword(static_cast<const BGSKeyword *>(FeaturedItem_DO.QForm()), 0))
        MiscStatManager::Increment(TESTrackedEvents::strSkillBooksRead, true);
    return Continue;
}

BookReadToMiscStatHandler BookReadHandler;

BSEventNotifyControl ChestLootedToMiscStatHandler::ProcessEvent(const ChestLooted::Event &arEvent, BSTEventSource<ChestLooted::Event> *) {
    TESObjectREFRPtr spchest(arEvent.hChest);
    if (!spchest->CheckFormFlags(0x10000)) {
        TESObjectCONT *pcontainer = static_cast<TESObjectCONT *>(spchest->GetObjectReference());
        if (pcontainer->GetFormType() == CONT_ID &&
            pcontainer->HasKeyword(static_cast<BGSKeyword *>(LootableChestKeyword_DO.QForm()), spchest->QExtra().GetInstanceData())) {
            MiscStatManager::Increment(TESTrackedEvents::strChestsLooted, true);
            // Each chest counts only once.
            spchest->SetFormFlags(0x10000, true);
            spchest->AddChange(1);
        }
    }
    return Continue;
}

ChestLootedToMiscStatHandler ChestLootedHandler;

BSEventNotifyControl InventoryToMiscStatHandler::ProcessEvent(const InventoryInterface::CountChangedEvent &arEvt,
                                                              BSTEventSource<InventoryInterface::CountChangedEvent> *) {
    TESBoundObject *pobj = BGSInventoryInterface::QInstance().GetObject(arEvt.uiItemID);
    if (arEvt.uiInventoryOwnerID == pPlayer->GetFormID() && pobj && pobj == BGSDefaultObjectManager::GetDefaultObject(DO_GOLD)) {
        UpdateMaxGold();
        if (arEvt.iNewCount > arEvt.iOldCount)
            MiscStatManager::ModVal(TESTrackedEvents::strCapsFound, arEvt.iNewCount - arEvt.iOldCount, true);
    }
    return Continue;
}

void InventoryToMiscStatHandler::UpdateMaxGold() {
    int imax = MiscStatManager::ModVal(TESTrackedEvents::strMostCapsCarried, 0, true);
    int iwholeCount = pPlayer->GetInventoryObjectCount(BSBetaDyncast<TESBoundObject *>(BGSDefaultObjectManager::GetDefaultObject(DO_GOLD)));
    if (iwholeCount > imax)
        MiscStatManager::ModVal(TESTrackedEvents::strMostCapsCarried, iwholeCount - imax, true);
}

InventoryToMiscStatHandler InventoryMiscStatHandler;

BSEventNotifyControl JunkItemFoundStatHandler::ProcessEvent(const JunkItemFound::Event &arEvent,
                                                            BSTEventSource<JunkItemFound::Event> *apTEventSource) {
    MiscStatManager::ModVal(TESTrackedEvents::strJunkCollected, arEvent.Amount, true);
    return Continue;
}

JunkItemFoundStatHandler JunkItemFoundHandler;

BSEventNotifyControl InventoryKillStatHandler::ProcessEvent(const InventoryKill::Event &arEvent,
                                                            BSTEventSource<InventoryKill::Event> *apTEventSource) {
    if (arEvent.pPlacer == pPlayer)
        MiscStatManager::ModVal(TESTrackedEvents::strPantsExploded, 1, true);
    return Continue;
}

InventoryKillStatHandler InventoryKillHandler;

BSEventNotifyControl QuestStatusToMiscStatHandler::ProcessEvent(const QuestStatus::Event &arEvt, BSTEventSource<QuestStatus::Event> *) {
    BSFixedString strCompletedStatID;
    switch (arEvt.pQuest->QQuestType()) {
    case QTYPE_BROTHERHOOD: strCompletedStatID = TESTrackedEvents::strBoSQuestsCompleted; break;
    case QTYPE_INSTITUTE: strCompletedStatID = TESTrackedEvents::strInstQuestsCompleted; break;
    case QTYPE_MINUTEMEN: strCompletedStatID = TESTrackedEvents::strMMQuestsCompleted; break;
    case QTYPE_RAILROAD: strCompletedStatID = TESTrackedEvents::strRRQuestsCompleted; break;
    case QTYPE_MAINQUEST: strCompletedStatID = TESTrackedEvents::strMainQuestsCompleted; break;
    case QTYPE_SIDEQUESTS: strCompletedStatID = TESTrackedEvents::strSideQuestsCompleted; break;
    case QTYPE_DLC01: strCompletedStatID = TESTrackedEvents::strDLC01QuestsCompleted; break;
    }

    if (arEvt.pQuest->QQuestType() != QTYPE_MISCELLANEOUS && arEvt.eStatus == QuestStatus::Completed) {
        if (strCompletedStatID.QLength())
            MiscStatManager::Increment(strCompletedStatID, true);
        MiscStatManager::Increment(TESTrackedEvents::strQuestsCompleted, true);
    }
    return Continue;
}

QuestStatusToMiscStatHandler QuestStatusHandler;

BSEventNotifyControl ObjectiveStateToMiscStatHandler::ProcessEvent(const ObjectiveState::Event &arEvt,
                                                                   BSTEventSource<ObjectiveState::Event> *) {
    if (!arEvt.pObj->QNoStatsTracking() && arEvt.ePrevState != arEvt.eNewState && arEvt.eNewState == QOS_COMPLETED_DISPLAYED &&
        arEvt.pObj->GetOwner()->QQuestType() == QTYPE_MISCELLANEOUS)
        MiscStatManager::Increment(TESTrackedEvents::strMiscObjectivesCompleted, true);
    return Continue;
}

ObjectiveStateToMiscStatHandler ObjectiveStateHandler;

BSEventNotifyControl TrespassToMiscStatHandler::ProcessEvent(const Trespass::Event &arEvt, BSTEventSource<Trespass::Event> *) {
    if (arEvt.pTrespasser && arEvt.pTrespasser->QIsPlayer())
        MiscStatManager::Increment(TESTrackedEvents::strTrespasses, true);
    return Continue;
}

TrespassToMiscStatHandler TrespassHandler;

BSEventNotifyControl FatmanDeathsToMiscStatHandler::ProcessEvent(const FatmanDeaths::Event &arEvt, BSTEventSource<FatmanDeaths::Event> *) {
    if (arEvt.pVictim && arEvt.pVictim->QIsPlayer())
        MiscStatManager::Increment(TESTrackedEvents::strFatmanDeaths, true);
    return Continue;
}

FatmanDeathsToMiscStatHandler FatmanDeathsHandler;

BSEventNotifyControl HoursPassedToMiscStatHandler::ProcessEvent(const HoursPassed::Event &arEvt, BSTEventSource<HoursPassed::Event> *) {
    if (arEvt.bSleeping)
        MiscStatManager::Increment(TESTrackedEvents::strHoursSlept, true);
    else
        MiscStatManager::Increment(TESTrackedEvents::strHoursWaiting, true);
    return Continue;
}

HoursPassedToMiscStatHandler HoursPassedHandler;

BSEventNotifyControl DaysPassedToMiscStatHandler::ProcessEvent(const DaysPassed::Event &arEvent,
                                                               BSTEventSource<DaysPassed::Event> *apTEventSource) {
    MiscStatManager::ModVal(TESTrackedEvents::strDaysPassed, arEvent.iDaysPassed, true);
    if (pPlayer->GetDifficultyLevel() == DIFFICULTY_TRUE_SURVIVAL)
        MiscStatManager::ModVal(TESTrackedEvents::strDaysSurvived, arEvent.iDaysPassed, true);
    return Continue;
}

DaysPassedToMiscStatHandler DaysPassedMiscHandler;

BSEventNotifyControl CriticalHitToMiscStatHandler::ProcessEvent(const CriticalHitEvent::Event &arEvt,
                                                                BSTEventSource<CriticalHitEvent::Event> *) {
    MiscStatManager::Increment(TESTrackedEvents::strCriticalStrikes, true);
    if (arEvt.bSneakAttack) {
        MiscStatManager::Increment(TESTrackedEvents::strSneakAttacks, true);
        if (arEvt.pAttacker && arEvt.pWeapon && arEvt.pWeapon->IsOneHandedWeapon() && arEvt.pWeapon->IsMeleeWeapon())
            MiscStatManager::Increment(TESTrackedEvents::strBackstabs, true);
    }
    return Continue;
}

CriticalHitToMiscStatHandler CriticalHitMiscHandler;

BSEventNotifyControl DisarmedToMiscStatHandler::ProcessEvent(const DisarmedEvent::Event &arEvt, BSTEventSource<DisarmedEvent::Event> *) {
    if (arEvt.pAttacker && arEvt.pAttacker->QIsPlayer())
        MiscStatManager::Increment(TESTrackedEvents::strWeaponsDisarmed, true);
    return Continue;
}

DisarmedToMiscStatHandler DisarmedMiscHandler;

BSEventNotifyControl SpeechChallengeSucceededStatHandler::ProcessEvent(const SpeechChallengeSucceeded::Event &arEvent,
                                                                       BSTEventSource<SpeechChallengeSucceeded::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strSpeechSuccesses, true);
    return Continue;
}

SpeechChallengeSucceededStatHandler SpeechChallengeSucceededMiscHandler;

BSEventNotifyControl ItemsPickpocketedToMiscStatHandler::ProcessEvent(const ItemPickpocketed::Event &arEvt,
                                                                      BSTEventSource<ItemPickpocketed::Event> *) {
    if (arEvt.pVictim && arEvt.pPickpocket && arEvt.pPickpocket->QIsPlayer()) {
        if (arEvt.bFirstItemTaken)
            MiscStatManager::Increment(TESTrackedEvents::strPocketsPicked, true);
        MiscStatManager::Increment(TESTrackedEvents::strItemsStolen, true);
    }
    return Continue;
}

ItemsPickpocketedToMiscStatHandler ItemsPickpocketedMiscHandler;

BSEventNotifyControl TerminalsHackedToMiscStatHandler::ProcessEvent(const TerminalHacked::Event &arEvent,
                                                                    BSTEventSource<TerminalHacked::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strComputersHacked, true);
    return Continue;
}

TerminalsHackedToMiscStatHandler TerminalsHackedMiscHandler;

BSEventNotifyControl ItemsStolenToMiscStatHandler::ProcessEvent(const ItemSteal::Event &arEvent,
                                                                BSTEventSource<ItemSteal::Event> *apTEventSource) {
    MiscStatManager::ModVal(TESTrackedEvents::strItemsStolen, arEvent.uiNumStolen, true);
    return Continue;
}

ItemsStolenToMiscStatHandler ItemsStolenMiscHandler;

BSEventNotifyControl ItemCraftedToMiscStatHandler::ProcessEvent(const ItemCrafted::Event &arEvt, BSTEventSource<ItemCrafted::Event> *) {
    if (arEvt.pWorkbench) {
        const BSFixedString *pstat = nullptr;
        switch (arEvt.pWorkbench->QWorkbenchType()) {
        case WorkbenchData::ALCHEMY:
            if (arEvt.pWorkbench->HasKeyword(WorkbenchCookingKeyword_DO.QFormT<BGSKeyword>(), nullptr))
                pstat = &TESTrackedEvents::strFoodCooked;
            else if (arEvt.pWorkbench->HasKeyword(WorkbenchChemlabKeyword_DO.QFormT<BGSKeyword>(), nullptr))
                pstat = &TESTrackedEvents::strChemsCrafted;
            break;
        case WorkbenchData::SMITHING_ARMOR:
            pstat = &TESTrackedEvents::strArmorImproved;
            break;
        case WorkbenchData::SMITHING_WEAPON:
            pstat = &TESTrackedEvents::strWeaponsImproved;
            break;
        case WorkbenchData::ROBOT_MOD:
            pstat = &TESTrackedEvents::strRobotsImproved;
            break;
        }
        if (pstat)
            MiscStatManager::Increment(*pstat, true);
    }

    if (arEvt.pRecipe && arEvt.pRecipe->QCreatedItem()) {
        BGSKeywordForm *pkeywordForm = BGSKeywordForm::GetFormAsKeywordForm(arEvt.pRecipe->QCreatedItem());
        if (pkeywordForm) {
            if (pkeywordForm->HasKeyword(CraftedItemDLC03_DO.QFormT<BGSKeyword>(), nullptr))
                MiscStatManager::Increment(TESTrackedEvents::strItemsCraftedDLC03, true);
            else if (pkeywordForm->HasKeyword(NukaColaRecipe_DO.QFormT<BGSKeyword>(), nullptr))
                MiscStatManager::Increment(TESTrackedEvents::strNukaColaFlavorsCreated, true);
        }
    }
    return Continue;
}

ItemCraftedToMiscStatHandler ItemCraftedMiscHandler;

BSEventNotifyControl ItemScrappedToMiscStatHandler::ProcessEvent(const Workshop::ItemScrappedEvent &arItemScrappedEvent,
                                                                 BSTEventSource<Workshop::ItemScrappedEvent> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strItemsScrapped, true);
    return Continue;
}

ItemScrappedToMiscStatHandler ItemScrappedMiscHandler;

BSEventNotifyControl ItemPlacedToMiscStatHandler::ProcessEvent(const Workshop::ItemPlacedEvent &arItemPlacedEvent,
                                                               BSTEventSource<Workshop::ItemPlacedEvent> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strObjectsBuilt, true);
    return Continue;
}

ItemPlacedToMiscStatHandler ItemPlacedMiscHandler;

BSEventNotifyControl MineDisarmedToMiscStatHandler::ProcessEvent(const MineDisarmed::Event &arEvent,
                                                                 BSTEventSource<MineDisarmed::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strMinesDisarmed, true);
    return Continue;
}

MineDisarmedToMiscStatHandler MineDisarmedMiscHandler;

BSEventNotifyControl MysteriousStrangerToMiscStatHandler::ProcessEvent(const MysteriousStrangerVisits::Event &arEvent,
                                                                       BSTEventSource<MysteriousStrangerVisits::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strMysteriousStrangerVisits, true);
    return Continue;
}

MysteriousStrangerToMiscStatHandler MysteriousStrangerMiscHandler;

BSEventNotifyControl LevelIncreaseToMiscStatHandler::ProcessEvent(const LevelIncrease::Event &arEvent,
                                                                  BSTEventSource<LevelIncrease::Event> *apTEventSource) {
    if (pPlayer->GetDifficultyLevel() == DIFFICULTY_TRUE_SURVIVAL)
        MiscStatManager::Increment(TESTrackedEvents::strSurvivalLevelUps, true);
    return Continue;
}

LevelIncreaseToMiscStatHandler LevelIncreaseMiscHandler;

BSEventNotifyControl LocationDiscoveryMiscStatHandler::ProcessEvent(const TravelMarkerStateChange::Event &arEvent,
                                                                    BSTEventSource<TravelMarkerStateChange::Event> *) {
    TESObjectREFRPtr spref(arEvent.hMarkerRef);
    TESObjectCELL *pcell = spref ? spref->GetParentCell() : nullptr;
    TESWorldSpace *pworld = pcell ? pcell->GetWorldSpace() : nullptr;
    if (arEvent.Discovered) {
        if (pworld && pworld == WorldSpaceDLC03_DO.QForm())
            MiscStatManager::Increment(TESTrackedEvents::strLocationsDiscoveredDLC03, true);
        MiscStatManager::Increment(TESTrackedEvents::strLocationsDiscovered, true);
    }
    return Continue;
}

LocationDiscoveryMiscStatHandler LocationDiscoveryHandler;
MiscStatIncrementer<CorpseEaten::Event> CorpseEatenMiscHandler(TESTrackedEvents::strCorpsesEaten, true);
MiscStatIncrementer<SandmanKill::Event> SandmanKillMiscHandler(TESTrackedEvents::strSandmanKills, true);
MiscStatIncrementer<BobbleheadCollected::Event> BobbleheadCollectedMiscHandler(TESTrackedEvents::strBobbleheadsCollected, true);
MiscStatIncrementer<AssaultCrime::Event> AssaultsMiscHandler(TESTrackedEvents::strAssaults, true);
MiscStatIncrementer<MurderCrime::Event> MurdersMiscHandler(TESTrackedEvents::strMurders, true);
MiscStatIncrementer<LocksPicked::Event> LocksPickedMiscHandler(TESTrackedEvents::strLocksPicked, true);
MiscStatIncrementer<LocationCleared::Event> DungeonClearedHandler(TESTrackedEvents::strDungeonsCleared, true);
MiscStatIncrementer<InvestmentMade::Event> InvestmentMadeHandler(TESTrackedEvents::strInvestmentsMade, true);
MiscStatIncrementer<RicochetHit::Event> RicochetHandler(TESTrackedEvents::strRicochets, true);

}  // namespace

namespace TESTrackedEvents {

void InitSDM() {
    AutoMemContext memContext(MC_GAME_MISC, true, BS_FILE, 829);
    InstallStats();

    TravelMarkerStateChange::RegisterSink(&LocationDiscoveryHandler);
    LocationCleared::RegisterSink(&DungeonClearedHandler);
    DaysPassed::RegisterSink(&DaysPassedMiscHandler);
    HoursPassed::RegisterSink(&HoursPassedHandler);
    BGSInventoryInterface::QInstance().BSTEventSource<InventoryInterface::CountChangedEvent>::RegisterSink(&InventoryMiscStatHandler);
    InventoryMiscStatHandler.UpdateMaxGold();
    JunkItemFound::RegisterSink(&JunkItemFoundHandler);
    ChestLooted::RegisterSink(&ChestLootedHandler);
    BooksRead::RegisterSink(&BookReadHandler);
    ActorItemEquipped::RegisterSink(&ActorItemEquippedHandler);
    FusionCoreConsumed::RegisterSink(&FusionCoreConsumedHandler);
    FusionCoreEjected::RegisterSink(&FusionCoreEjectedHandler);
    PlayerAddicted::RegisterSink(&PlayerAddictedHandler);
    MineDisarmed::RegisterSink(&MineDisarmedMiscHandler);
    InventoryKill::RegisterSink(&InventoryKillHandler);
    CorpseEaten::RegisterSink(&CorpseEatenMiscHandler);
    SpeechChallengeSucceeded::RegisterSink(&SpeechChallengeSucceededMiscHandler);
    BobbleheadCollected::RegisterSink(&BobbleheadCollectedMiscHandler);
    SandmanKill::RegisterSink(&SandmanKillMiscHandler);
    FatmanDeaths::RegisterSink(&FatmanDeathsHandler);
    InvestmentMade::RegisterSink(&InvestmentMadeHandler);
    LevelIncrease::RegisterSink(&LevelIncreaseMiscHandler);
    QuestStatus::RegisterSink(&QuestStatusHandler);
    ObjectiveState::RegisterSink(&ObjectiveStateHandler);
    ActorKill::RegisterSink(&ActorKillHandler);
    CriticalHitEvent::RegisterSink(&CriticalHitMiscHandler);
    DisarmedEvent::RegisterSink(&DisarmedMiscHandler);
    RicochetHit::RegisterSink(&RicochetHandler);
    MysteriousStrangerVisits::RegisterSink(&MysteriousStrangerMiscHandler);
    ItemCrafted::RegisterSink(&ItemCraftedMiscHandler);
    TESHarvestEvent::RegisterSink(&HarvestHandler);
    Workshop::RegisterForItemScrappedEvent(&ItemScrappedMiscHandler);
    Workshop::RegisterForItemPlaced(&ItemPlacedMiscHandler);
    LocksPicked::RegisterSink(&LocksPickedMiscHandler);
    ItemPickpocketed::RegisterSink(&ItemsPickpocketedMiscHandler);
    TerminalHacked::RegisterSink(&TerminalsHackedMiscHandler);
    ItemSteal::RegisterSink(&ItemsStolenMiscHandler);
    AssaultCrime::RegisterSink(&AssaultsMiscHandler);
    MurderCrime::RegisterSink(&MurdersMiscHandler);
    Trespass::RegisterSink(&TrespassHandler);
}

void KillSDM() {
    TESHarvestEvent::UnregisterSink(&HarvestHandler);
    TravelMarkerStateChange::UnregisterSink(&LocationDiscoveryHandler);
    LocationCleared::UnregisterSink(&DungeonClearedHandler);
    DaysPassed::UnregisterSink(&DaysPassedMiscHandler);
    HoursPassed::UnregisterSink(&HoursPassedHandler);
    BGSInventoryInterface::QInstance().BSTEventSource<InventoryInterface::CountChangedEvent>::UnregisterSink(&InventoryMiscStatHandler);
    JunkItemFound::UnregisterSink(&JunkItemFoundHandler);
    ChestLooted::UnregisterSink(&ChestLootedHandler);
    BooksRead::UnregisterSink(&BookReadHandler);
    ActorItemEquipped::UnregisterSink(&ActorItemEquippedHandler);
    FusionCoreConsumed::UnregisterSink(&FusionCoreConsumedHandler);
    FusionCoreEjected::UnregisterSink(&FusionCoreEjectedHandler);
    PlayerAddicted::UnregisterSink(&PlayerAddictedHandler);
    MineDisarmed::UnregisterSink(&MineDisarmedMiscHandler);
    InventoryKill::UnregisterSink(&InventoryKillHandler);
    CorpseEaten::UnregisterSink(&CorpseEatenMiscHandler);
    SpeechChallengeSucceeded::UnregisterSink(&SpeechChallengeSucceededMiscHandler);
    BobbleheadCollected::UnregisterSink(&BobbleheadCollectedMiscHandler);
    SandmanKill::UnregisterSink(&SandmanKillMiscHandler);
    FatmanDeaths::UnregisterSink(&FatmanDeathsHandler);
    InvestmentMade::UnregisterSink(&InvestmentMadeHandler);
    LevelIncrease::UnregisterSink(&LevelIncreaseMiscHandler);
    QuestStatus::UnregisterSink(&QuestStatusHandler);
    ObjectiveState::UnregisterSink(&ObjectiveStateHandler);
    ActorKill::UnregisterSink(&ActorKillHandler);
    CriticalHitEvent::UnregisterSink(&CriticalHitMiscHandler);
    DisarmedEvent::UnregisterSink(&DisarmedMiscHandler);
    RicochetHit::UnregisterSink(&RicochetHandler);
    MysteriousStrangerVisits::UnregisterSink(&MysteriousStrangerMiscHandler);
    ActorItemEquipped::UnregisterSink(&ActorItemEquippedHandler);
    TESHarvestEvent::UnregisterSink(&HarvestHandler);
    Workshop::UnregisterForItemScrappedEvent(&ItemScrappedMiscHandler);
    Workshop::UnregisterForItemPlaced(&ItemPlacedMiscHandler);
    LocksPicked::UnregisterSink(&LocksPickedMiscHandler);
    ItemPickpocketed::UnregisterSink(&ItemsPickpocketedMiscHandler);
    TerminalHacked::UnregisterSink(&TerminalsHackedMiscHandler);
    ItemSteal::UnregisterSink(&ItemsStolenMiscHandler);
    AssaultCrime::UnregisterSink(&AssaultsMiscHandler);
    MurderCrime::UnregisterSink(&MurdersMiscHandler);
    Trespass::UnregisterSink(&TrespassHandler);
}

}  // namespace TESTrackedEvents
