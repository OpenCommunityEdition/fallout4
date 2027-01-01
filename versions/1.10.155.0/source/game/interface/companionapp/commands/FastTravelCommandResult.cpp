#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/companionapp/commands/fasttravelcommandresult.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"

const BSFixedStringCS FastTravelCommandResult::FastTravelAllowedKeySC("allowed");
const BSFixedStringCS FastTravelCommandResult::FailureMessageKeySC("message");

FastTravelCommandResult::FastTravelCommandResult(unsigned int auiCommandId, bool abSucceeded, bool abFastTravelAllowed,
    const BSStringT<char, -1, DynamicMemoryManagementPol> &arFailureMessage) : PipboyCommandResult(auiCommandId, abSucceeded, true),
    bFastTravelAllowed(abFastTravelAllowed), FailureMessage(arFailureMessage) {
}
