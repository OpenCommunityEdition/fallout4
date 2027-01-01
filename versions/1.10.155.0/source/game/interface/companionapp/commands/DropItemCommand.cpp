#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/dropitemcommand.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/menus/pipboyinventorymenu.h"

DropItemCommand::DropItemCommand(unsigned int auiId) : PipboyCommand(auiId), uiItemHandleId(0), uiInventoryVersion(0), uiCount(0) {}

const PipboyCommandResult *DropItemCommand::DoExecute() {
    PipboyInventoryMenu::DropItem(uiItemHandleId, StackIds, uiCount);
    return new PipboyCommandResult(uiId, true, false);
}
