#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/companionapp/commands/togglecomponentfavoritecommand.h"
#include "game/interface/menus/pipboyinventorymenu.h"

ToggleComponentFavoriteCommand::ToggleComponentFavoriteCommand(unsigned int auiId) : PipboyCommand(auiId), uiInventoryVersion(0),
                                                               uiComponentID(0) {}

const PipboyCommandResult *ToggleComponentFavoriteCommand::DoExecute() {
    PipboyInventoryMenu::ToggleComponentFavorite(uiComponentID);
    return new PipboyCommandResult(uiId, true, false);
}
