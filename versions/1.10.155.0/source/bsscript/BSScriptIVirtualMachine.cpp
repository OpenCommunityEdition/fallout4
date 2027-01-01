#include "bsscript/bsscriptivirtualmachine.h"

namespace BSScript {

IClientVM::~IClientVM() {}

IStackCallbackSaveInterface::~IStackCallbackSaveInterface() {}

ISavePatcherInterface::~ISavePatcherInterface() {}

ITypeLinkedCallback::~ITypeLinkedCallback() {}

IVMSaveLoadInterface::~IVMSaveLoadInterface() {}

IVMDebugInterface::~IVMDebugInterface() {}

IVirtualMachine::~IVirtualMachine() {}

}  // namespace BSScript
