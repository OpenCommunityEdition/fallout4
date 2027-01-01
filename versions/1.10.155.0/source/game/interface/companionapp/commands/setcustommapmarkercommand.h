#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;
namespace Json { class Value; }

class SetCustomMapMarkerCommand : public PipboyCommand {
public:
    SetCustomMapMarkerCommand(unsigned int auiId);
    virtual void Init(Json::Value &arParams);
    virtual const PipboyCommandResult *DoExecute();
private:
    float fPositionX;
    float fPositionY;
    bool isLocalMap;
};
