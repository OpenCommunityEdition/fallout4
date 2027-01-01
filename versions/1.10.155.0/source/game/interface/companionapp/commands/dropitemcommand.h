#pragma once
#include "bscore/bstarray.h"
#include "game/interface/companionapp/commands/pipboycommand.h"

class BSTArrayHeapAllocator;
class PipboyCommandResult;
namespace Json { class Value; }

class DropItemCommand : public PipboyCommand {
public:
    DropItemCommand(unsigned int auiId);
    virtual void Init(Json::Value &arParams);
    virtual const PipboyCommandResult *DoValidate() const;
    virtual const PipboyCommandResult *DoExecute();
private:
    unsigned int uiItemHandleId;
    unsigned int uiInventoryVersion;
    unsigned int uiCount;
    BSTArray<unsigned int, BSTArrayHeapAllocator> StackIds;
};
