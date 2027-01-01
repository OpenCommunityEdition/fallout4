#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/interface/uimessagedata.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

namespace `anonymous-namespace' {

class ScriptMessageBoxCallback : public IMessageBoxCallback {
public:
    ScriptMessageBoxCallback(unsigned int, BSScript::IVirtualMachine *);
    virtual void operator()(char);
private:
    unsigned int uiStackID;  // 0x10
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
