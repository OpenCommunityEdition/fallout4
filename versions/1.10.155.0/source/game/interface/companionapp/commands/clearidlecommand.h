#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;

class ClearIdleCommand : public PipboyCommand {
public:
    ClearIdleCommand(unsigned int aId);
    virtual const PipboyCommandResult * DoExecute();
};
