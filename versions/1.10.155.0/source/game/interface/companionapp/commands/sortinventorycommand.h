#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;
namespace Json { class Value; }

class SortInventoryCommand : public PipboyCommand {
public:
    SortInventoryCommand(unsigned int auiId);
    virtual void Init(Json::Value & arParams);
    virtual const PipboyCommandResult * DoValidate() const;
    virtual const PipboyCommandResult * DoExecute();
private:
    int CurrentFilterIndex;  // 0x28
};
