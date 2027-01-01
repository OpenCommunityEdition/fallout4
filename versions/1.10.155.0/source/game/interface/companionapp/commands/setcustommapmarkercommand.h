#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;
namespace Json { class Value; }

class SetCustomMapMarkerCommand : public PipboyCommand {
public:
    SetCustomMapMarkerCommand(unsigned int auiId);
    virtual void Init(Json::Value & arParams);
    virtual const PipboyCommandResult * DoExecute();
private:
    float fPositionX;  // 0x28
    float fPositionY;  // 0x2c
    bool isLocalMap;  // 0x30
};
