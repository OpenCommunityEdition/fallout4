#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;
namespace Json { class Value; }

class UseItemCommand : public PipboyCommand {
public:
    UseItemCommand(unsigned int auiId);
    virtual void Init(Json::Value & arParams);
    virtual const PipboyCommandResult * DoValidate() const;
    virtual const PipboyCommandResult * DoExecute();
private:
    unsigned int uiItemHandleId;  // 0x28
    unsigned int uiStackId;  // 0x2c
    unsigned int uiInventoryVersion;  // 0x30
};
