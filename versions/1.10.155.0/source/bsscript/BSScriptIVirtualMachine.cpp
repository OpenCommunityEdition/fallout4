#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptvariable.h"

namespace BSScript {

bool ZeroFunctionArguments(BSScrapArray<Variable> &arArgs) {
    return arArgs.SetSize(0);
}

IClientVM::~IClientVM() {}

IStackCallbackSaveInterface::~IStackCallbackSaveInterface() {}

ISavePatcherInterface::~ISavePatcherInterface() {}

ITypeLinkedCallback::~ITypeLinkedCallback() {}

IVMSaveLoadInterface::~IVMSaveLoadInterface() {}

IVMDebugInterface::~IVMDebugInterface() {}

IVirtualMachine::~IVirtualMachine() {}

}  // namespace BSScript
