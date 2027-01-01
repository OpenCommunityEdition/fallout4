#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/dropitemcommand.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/menus/pipboyinventorymenu.h"

const PipboyCommandResult *DropItemCommand::DoExecute() {
    PipboyInventoryMenu::DropItem(uiItemHandleId, StackIds, uiCount);
    return new PipboyCommandResult(uiId, true, false);
}
