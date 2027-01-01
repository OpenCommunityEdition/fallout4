#include "bscore/memorymanager.h"
#include "game/ai/playercharacter.h"
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/pipboycommandresult.h"
#include "game/interface/companionapp/commands/removecustommapmarkercommand.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

extern NiPointer<PlayerCharacter> pPlayer;

RemoveCustomMapMarkerCommand::RemoveCustomMapMarkerCommand(unsigned int auiId) : PipboyCommand(auiId) {}

const PipboyCommandResult *RemoveCustomMapMarkerCommand::DoExecute() {
    pPlayer->RemovePlayerMapMarker();
    return new PipboyCommandResult(uiId, true, false);
}
