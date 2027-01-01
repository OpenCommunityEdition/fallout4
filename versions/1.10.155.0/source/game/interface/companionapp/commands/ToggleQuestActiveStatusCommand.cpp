#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/companionapp/commands/togglequestactivestatuscommand.h"
#include "game/interface/questmenuutils.h"
#include "shared/tesforms/character/tesquest.h"

ToggleQuestActiveStatusCommand::ToggleQuestActiveStatusCommand(unsigned int auiId) : PipboyCommand(auiId), uiQuestId(0), uiInstanceId(0),
                                                               eQuestType(QTYPE_NONE) {}

const PipboyCommandResult *ToggleQuestActiveStatusCommand::DoExecute() {
    QuestMenuUtils::ToggleQuestActiveStatus(uiQuestId, uiInstanceId, eQuestType);
    return new PipboyCommandResult(uiId, true, false);
}
