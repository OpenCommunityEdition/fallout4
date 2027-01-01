#include "game/interface/companionapp/commands/pipboycommandresult.h"

PipboyCommandResult::PipboyCommandResult(unsigned int auiCommandId, bool abSucceeded, bool abShouldReply) : uiCommandId(auiCommandId),
                                         bSucceeded(abSucceeded), bShouldReply(abShouldReply) {}
