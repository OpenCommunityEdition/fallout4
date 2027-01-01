#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;

class CheckFastTravelCommand : public PipboyCommand {
public:
    CheckFastTravelCommand(unsigned int auiId);
    virtual const PipboyCommandResult * DoExecute();
};
