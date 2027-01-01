#include "bscore/memorymanager.h"
#include "game/interface/bsidleinputwatcher.h"
#include "game/interface/companionapp/commands/clearidlecommand.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"

ClearIdleCommand::ClearIdleCommand(unsigned int aId) : PipboyCommand(aId) {
    IsReadOnly = true;
}

const PipboyCommandResult *ClearIdleCommand::DoExecute() {
    if (&BSIdleInputWatcher::QInstance())
        BSIdleInputWatcher::QInstance().ResetInputTime();
    return new PipboyCommandResult(uiId, true, false);
}
