#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"

class PipboyCommandResult;
namespace Json { class Value; }

class ToggleComponentFavoriteCommand : public PipboyCommand {
public:
    ToggleComponentFavoriteCommand(unsigned int auiId);
    virtual void Init(Json::Value &arParams);
    virtual const PipboyCommandResult *DoValidate() const;
    virtual const PipboyCommandResult *DoExecute();
private:
    unsigned int uiInventoryVersion;
    unsigned int uiComponentID;
};
