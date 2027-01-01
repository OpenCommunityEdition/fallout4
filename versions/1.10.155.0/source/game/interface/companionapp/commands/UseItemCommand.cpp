#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/useitemcommand.h"

UseItemCommand::UseItemCommand(unsigned int auiId) : PipboyCommand(auiId), uiItemHandleId(0), uiStackId(0), uiInventoryVersion(0) {}
