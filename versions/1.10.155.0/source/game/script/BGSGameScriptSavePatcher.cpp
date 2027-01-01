#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptstack.h"
#include "game/script/bgsgamescriptsavepatcher.h"

namespace GameScript {

SavePatcher::~SavePatcher() {}

void SavePatcher::PatchStackFrame(BSScript::StackFrame &arStackFrame, BSScript::IVirtualMachine &arIVirtualMachine) {}

}  // namespace GameScript
