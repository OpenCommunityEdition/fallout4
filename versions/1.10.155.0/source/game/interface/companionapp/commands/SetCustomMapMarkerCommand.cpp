#include "game/interface/companionapp/commands/pipboycommand.h"
#include "game/interface/companionapp/commands/setcustommapmarkercommand.h"

SetCustomMapMarkerCommand::SetCustomMapMarkerCommand(unsigned int auiId) : PipboyCommand(auiId), fPositionX(0.0f), fPositionY(0.0f),
                                                     isLocalMap(false) {}
