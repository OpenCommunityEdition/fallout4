#include "bscore/bsassert.h"
#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"

#undef BS_FILE
#define BS_FILE "Interface\\CompanionApp\\Commands\\PipboyCommand.cpp"

PipboyCommand::PipboyCommand(unsigned int auiId) : uiId(auiId), pValidationResult(0), pExecutionResult(0), IsReadOnly(false) {}

PipboyCommand::~PipboyCommand() {
    delete pValidationResult;
    delete pExecutionResult;
}

const PipboyCommandResult *PipboyCommand::Execute() {
    BSASSERT(67, pValidationResult && pValidationResult->Succeeded(), "Executing an invalid command!");
    BSASSERT(68, !pExecutionResult, "Command already executed!");
    const PipboyCommandResult *pDoExecute = DoExecute();
    pExecutionResult = pDoExecute;
    return pDoExecute;
}

const PipboyCommandResult *PipboyCommand::DoValidate() const {
    return new PipboyCommandResult(uiId, true, false);
}
