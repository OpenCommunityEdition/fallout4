#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;
namespace Json { class Value; }

class FastTravelCommand : public PipboyCommand {
public:
    FastTravelCommand(unsigned int auiId);
    virtual void Init(Json::Value & arParams);
    virtual const PipboyCommandResult * DoValidate() const;
    virtual const PipboyCommandResult * DoExecute();
private:
    unsigned int uiMarkerId;  // 0x28
};

class CheckHardcoreFastTravelCommand : public PipboyCommand {
public:
    CheckHardcoreFastTravelCommand(unsigned int auiId);
    virtual void Init(Json::Value & arParams);
    virtual const PipboyCommandResult * DoExecute();
private:
    unsigned int uiMarkerId;  // 0x28
};
