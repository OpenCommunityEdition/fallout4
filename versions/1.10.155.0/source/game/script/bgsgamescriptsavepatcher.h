#pragma once
#include "bsscript/bsscriptivirtualmachine.h"

namespace BSScript {
class IVirtualMachine;
class StackFrame;
}

namespace GameScript {

class SavePatcher : public BSScript::ISavePatcherInterface {
public:
    virtual ~SavePatcher();
    virtual void PatchStackFrame(BSScript::StackFrame &, BSScript::IVirtualMachine &);
};

}  // namespace GameScript
