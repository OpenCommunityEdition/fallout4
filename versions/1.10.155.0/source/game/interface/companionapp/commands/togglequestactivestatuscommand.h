#pragma once
#include "game/interface/companionapp/commands/pipboycommand.h"
#include "shared/tesforms/character/tesquest.h"

class PipboyCommandResult;
namespace Json { class Value; }

class ToggleQuestActiveStatusCommand : public PipboyCommand {
public:
    ToggleQuestActiveStatusCommand(unsigned int auiId);
    virtual void Init(Json::Value & arParams);
    virtual const PipboyCommandResult * DoValidate() const;
    virtual const PipboyCommandResult * DoExecute();
private:
    unsigned int uiQuestId;  // 0x28
    unsigned int uiInstanceId;  // 0x2c
    QUEST_TYPE eQuestType;  // 0x30
};
