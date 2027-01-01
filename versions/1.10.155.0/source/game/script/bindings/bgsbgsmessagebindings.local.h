#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/interface/uimessagedata.h"

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

namespace {

class ScriptMessageBoxCallback : public IMessageBoxCallback {
public:
    ScriptMessageBoxCallback(unsigned int, BSScript::IVirtualMachine *);
    virtual void operator()(char);
private:
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

}  // namespace

}  // namespace GameScript
