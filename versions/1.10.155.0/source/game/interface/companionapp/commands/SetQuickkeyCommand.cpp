#include "bscore/memorymanager.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/companionapp/commands/setquickkeycommand.h"
#include "game/interface/menus/favoritesmenu.h"
#include "shared/misc/bgsinventoryinterface.h"

const PipboyCommandResult *SetQuickkeyCommand::DoExecute() {
    FavoritesManager::QInstance().SetQuickkeyItem(uiItemHandleId, StackIds, iQuickkeySlot);
    return new PipboyCommandResult(uiId, true, false);
}
