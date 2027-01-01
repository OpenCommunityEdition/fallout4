#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"

PipboyCommand::PipboyCommand(unsigned int auiId) : uiId(auiId), pValidationResult(0), pExecutionResult(0), IsReadOnly(false) {}

PipboyCommand::~PipboyCommand() {
    delete pValidationResult;
    delete pExecutionResult;
}

const PipboyCommandResult *PipboyCommand::Execute() {
    const PipboyCommandResult *pDoExecute = DoExecute();
    pExecutionResult = pDoExecute;
    return pDoExecute;
}

const PipboyCommandResult *PipboyCommand::DoValidate() const {
    return new PipboyCommandResult(uiId, true, false);
}
