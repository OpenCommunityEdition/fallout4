#pragma once
#include "bscore/bstarray.h"
#include "game/interface/companionapp/commands/pipboycommand.h"

class BSTArrayHeapAllocator;
class PipboyCommandResult;
namespace Json { class Value; }

class SetQuickkeyCommand : public PipboyCommand {
public:
    SetQuickkeyCommand(unsigned int auiId);
    virtual void Init(Json::Value &arParams);
    virtual const PipboyCommandResult *DoValidate() const;
    virtual const PipboyCommandResult *DoExecute();
private:
    unsigned int uiItemHandleId;
    unsigned int uiInventoryVersion;
    unsigned int iQuickkeySlot;
    BSTArray<unsigned int, BSTArrayHeapAllocator> StackIds;
};
