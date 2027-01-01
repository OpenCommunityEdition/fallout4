#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;

class LocalMapSnapshotCommand : public PipboyCommand {
public:
    LocalMapSnapshotCommand(unsigned int auiId);
    virtual const PipboyCommandResult * DoExecute();
};
