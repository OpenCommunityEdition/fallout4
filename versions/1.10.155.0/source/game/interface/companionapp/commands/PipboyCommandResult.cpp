#include "bssystem/bsfixedstring.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"

const BSFixedStringCS PipboyCommandResult::CommandIdKeySC("id");
const BSFixedStringCS PipboyCommandResult::CommandSuccessKeySC("success");

PipboyCommandResult::PipboyCommandResult(unsigned int auiCommandId, bool abSucceeded, bool abShouldReply) : uiCommandId(auiCommandId),
                                         bSucceeded(abSucceeded), bShouldReply(abShouldReply) {}
