#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;
namespace Json { class Value; }

class ToggleRadioStationCommand : public PipboyCommand {
public:
    ToggleRadioStationCommand(unsigned int auiId);
    virtual void Init(Json::Value & arParams);
    virtual const PipboyCommandResult * DoValidate() const;
    virtual const PipboyCommandResult * DoExecute();
private:
    unsigned int uiRadioStationId;  // 0x28
};
