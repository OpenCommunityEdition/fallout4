#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/interface/uimessagedata.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

namespace {

class ScriptMessageBoxCallback : public IMessageBoxCallback {
public:
    ScriptMessageBoxCallback(unsigned int, BSScript::IVirtualMachine *);
    virtual void operator()(char);
private:
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

}  // namespace

}  // namespace GameScript
