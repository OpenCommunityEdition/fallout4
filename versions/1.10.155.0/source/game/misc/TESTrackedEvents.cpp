#include "bscore/bstevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/playercharacter.h"
#include "game/misc/calendar.h"
#include "game/misc/testrackedevents.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/workshop.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesobjectbook.h"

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

namespace {

ActorKillToMiscStatHandler::ActorKillToMiscStatHandler() {
    bSpecialKeywordMatch = false;
}

BSEventNotifyControl FusionCoreConsumedToMiscStatHandler::ProcessEvent(const FusionCoreConsumed::Event &arEvent,
                                                                       BSTEventSource<FusionCoreConsumed::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strFusionCoresConsumed, true);
    return Continue;
}

BSEventNotifyControl FusionCoreEjectedToMiscStatHandler::ProcessEvent(const FusionCoreEjected::Event &arEvent,
                                                                      BSTEventSource<FusionCoreEjected::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strCoresEjected, true);
    return Continue;
}

BSEventNotifyControl PlayerAddictedToMiscStatHandler::ProcessEvent(const PlayerAddicted::Event &arEvent,
                                                                   BSTEventSource<PlayerAddicted::Event> *apTEventSource) {
    if (arEvent.pChem)
        MiscStatManager::Increment(TESTrackedEvents::strTimesAddicted, true);
    return Continue;
}

BSEventNotifyControl BookReadToMiscStatHandler::ProcessEvent(const BooksRead::Event &arEvent,
                                                             BSTEventSource<BooksRead::Event> *apTEventSource) {
    if (arEvent.pBook && arEvent.pBook->HasKeyword(static_cast<const BGSKeyword *>(FeaturedItem_DO.QForm()), 0))
        MiscStatManager::Increment(TESTrackedEvents::strSkillBooksRead, true);
    return Continue;
}

BSEventNotifyControl JunkItemFoundStatHandler::ProcessEvent(const JunkItemFound::Event &arEvent,
                                                            BSTEventSource<JunkItemFound::Event> *apTEventSource) {
    MiscStatManager::ModVal(TESTrackedEvents::strJunkCollected, arEvent.Amount, true);
    return Continue;
}

BSEventNotifyControl InventoryKillStatHandler::ProcessEvent(const InventoryKill::Event &arEvent,
                                                            BSTEventSource<InventoryKill::Event> *apTEventSource) {
    if (arEvent.pPlacer == pPlayer)
        MiscStatManager::ModVal(TESTrackedEvents::strPantsExploded, 1, true);
    return Continue;
}

BSEventNotifyControl DaysPassedToMiscStatHandler::ProcessEvent(const DaysPassed::Event &arEvent,
                                                               BSTEventSource<DaysPassed::Event> *apTEventSource) {
    MiscStatManager::ModVal(TESTrackedEvents::strDaysPassed, arEvent.iDaysPassed, true);
    if (pPlayer->GetDifficultyLevel() == DIFFICULTY_TRUE_SURVIVAL)
        MiscStatManager::ModVal(TESTrackedEvents::strDaysSurvived, arEvent.iDaysPassed, true);
    return Continue;
}

BSEventNotifyControl SpeechChallengeSucceededStatHandler::ProcessEvent(const SpeechChallengeSucceeded::Event &arEvent,
                                                                       BSTEventSource<SpeechChallengeSucceeded::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strSpeechSuccesses, true);
    return Continue;
}

BSEventNotifyControl TerminalsHackedToMiscStatHandler::ProcessEvent(const TerminalHacked::Event &arEvent,
                                                                    BSTEventSource<TerminalHacked::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strComputersHacked, true);
    return Continue;
}

BSEventNotifyControl ItemsStolenToMiscStatHandler::ProcessEvent(const ItemSteal::Event &arEvent,
                                                                BSTEventSource<ItemSteal::Event> *apTEventSource) {
    MiscStatManager::ModVal(TESTrackedEvents::strItemsStolen, arEvent.uiNumStolen, true);
    return Continue;
}

BSEventNotifyControl ItemScrappedToMiscStatHandler::ProcessEvent(const Workshop::ItemScrappedEvent &arItemScrappedEvent,
                                                                 BSTEventSource<Workshop::ItemScrappedEvent> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strItemsScrapped, true);
    return Continue;
}

BSEventNotifyControl ItemPlacedToMiscStatHandler::ProcessEvent(const Workshop::ItemPlacedEvent &arItemPlacedEvent,
                                                               BSTEventSource<Workshop::ItemPlacedEvent> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strObjectsBuilt, true);
    return Continue;
}

BSEventNotifyControl MineDisarmedToMiscStatHandler::ProcessEvent(const MineDisarmed::Event &arEvent,
                                                                 BSTEventSource<MineDisarmed::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strMinesDisarmed, true);
    return Continue;
}

BSEventNotifyControl MysteriousStrangerToMiscStatHandler::ProcessEvent(const MysteriousStrangerVisits::Event &arEvent,
                                                                       BSTEventSource<MysteriousStrangerVisits::Event> *apTEventSource) {
    MiscStatManager::Increment(TESTrackedEvents::strMysteriousStrangerVisits, true);
    return Continue;
}

BSEventNotifyControl LevelIncreaseToMiscStatHandler::ProcessEvent(const LevelIncrease::Event &arEvent,
                                                                  BSTEventSource<LevelIncrease::Event> *apTEventSource) {
    if (pPlayer->GetDifficultyLevel() == DIFFICULTY_TRUE_SURVIVAL)
        MiscStatManager::Increment(TESTrackedEvents::strSurvivalLevelUps, true);
    return Continue;
}

}  // namespace
