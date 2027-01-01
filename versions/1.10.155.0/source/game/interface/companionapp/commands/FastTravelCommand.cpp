#include "game/interface/companionapp/commands/fasttravelcommand.h"
#include "game/interface/companionapp/commands/pipboycommand.h"

FastTravelCommand::FastTravelCommand(unsigned int auiId) : PipboyCommand(auiId), uiMarkerId(0xFFFFFFFF) {}

CheckHardcoreFastTravelCommand::CheckHardcoreFastTravelCommand(unsigned int auiId) : PipboyCommand(auiId), uiMarkerId(0xFFFFFFFF) {}
