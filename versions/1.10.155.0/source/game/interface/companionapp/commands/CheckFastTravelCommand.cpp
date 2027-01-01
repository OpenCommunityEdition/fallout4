#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "game/ai/playercharacter.h"
#include "game/interface/companionapp/commands/checkfasttravelcommand.h"
#include "game/interface/companionapp/commands/fasttravelcommandresult.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

CheckFastTravelCommand::CheckFastTravelCommand(unsigned int auiId) : PipboyCommand(auiId) {}

const PipboyCommandResult *CheckFastTravelCommand::DoExecute() {
    FastTravelCommandResult *pFastTravelCommandResult = 0;
    BSStringT<char, -1, DynamicMemoryManagementPol> fastTravelFailureMessage;
    bool bcanFastTravel = pPlayer->CanFastTravel(-1, fastTravelFailureMessage);
    pFastTravelCommandResult = new FastTravelCommandResult(uiId, true, bcanFastTravel, fastTravelFailureMessage);
    return pFastTravelCommandResult;
}
