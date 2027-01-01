#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/companionapp/commands/sortinventorycommand.h"
#include "game/interface/menus/pipboyinventorymenu.h"

SortInventoryCommand::SortInventoryCommand(unsigned int auiId) : PipboyCommand(auiId), CurrentFilterIndex(0x7FFFFFFF) {}

const PipboyCommandResult *SortInventoryCommand::DoExecute() {
    PipboyInventoryMenu::SortItems(CurrentFilterIndex);
    return new PipboyCommandResult(uiId, true, false);
}
