#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudnotificationevents.h"
#include "game/interface/menus/hudtypes.h"
#include "shared/tesforms/character/bgsquestobjective.h"

namespace HUDCRC32 { extern BSFixedString HDT_OBJECTIVE_ADDED; }

namespace {

BSFixedString strNewQuestSound("UIQuestNew");
BSFixedString strCompleteQuestSound("UIQuestComplete");
BSFixedString strUpdateQuestSound("UIQuestUpdate");
BSFixedString strUpdateSkillSound("UISkillIncrease");
BSFixedString strMarkerSoundTown("MUSDiscoveryTown");
BSFixedString strMarkerSoundCity("MUSDiscoveryCity");
BSFixedString strMarkerSoundDungeon("MUSDiscoveryDungeon");
BSFixedString strMarkerSoundSanctuary("MUSDiscoveryTownSanctuaryReturn");
BSFixedString strMarkerSoundBoS("MUSDiscoveryBrotherhood");
BSFixedString strMarkerSoundInstitute("MUSDiscoveryInstitute");
BSFixedString strMarkerSoundMinutemen("MUSDiscoveryMinutemen");
BSFixedString strMarkerSoundRailroad("MUSDiscoveryRailroad");
BSFixedString strMarkerSoundGeneric("MUSDiscoveryGeneric");
BSFixedString strMUSQuestComplete_BoS("MUSQuestCompleteBrotherhood");
BSFixedString strMUSQuestComplete_Inst("MUSQuestCompleteInstitute");
BSFixedString strMUSQuestComplete_MQ("MUSQuestCompleteMainQuest");
BSFixedString strMUSQuestComplete_MM("MUSQuestCompleteMinutemen");
BSFixedString strMUSQuestComplete_RR("MUSQuestCompleteRailroad");

}  // namespace

nsHUDTypes::ObjectiveData::ObjectiveData(const HUDNotificationEvent &arEvent) : strObjectiveName(arEvent.MessageTitle),
    bCompleted(operator!=(arEvent.MessageType, HUDCRC32::HDT_OBJECTIVE_ADDED)) {
    if (operator==(arEvent.MessageType, HUDCRC32::HDT_OBJECTIVE_ADDED) && arEvent.pObjective->QOrWithPrevious()) {
        OrWithPrevious = true;
        return;
    }
    OrWithPrevious = false;
}
