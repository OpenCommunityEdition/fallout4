#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;

class RemoveCustomMapMarkerCommand : public PipboyCommand {
public:
    RemoveCustomMapMarkerCommand(unsigned int auiId);
    virtual const PipboyCommandResult * DoExecute();
};
