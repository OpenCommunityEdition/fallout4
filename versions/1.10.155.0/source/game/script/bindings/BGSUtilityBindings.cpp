#include "bsscript/bsscriptivirtualmachine.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.h"

namespace GameScript { namespace {

unsigned int st_Utility_GetCurrentStackID(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return auiValue;
}

bool latentST_Utility_Wait(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, float afValue) {
    TimerEventHandler::QInstance().WaitLatent(afValue, auiValue, apIVirtualMachine);
    return true;
}

bool latentST_Utility_WaitGameTime(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, float afValue) {
    TimerEventHandler::QInstance().WaitGameTimeLatent(afValue, auiValue, apIVirtualMachine);
    return true;
}

bool latentST_Utility_WaitMenuMode(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, float afValue) {
    TimerEventHandler::QInstance().WaitMenuModeLatent(afValue, auiValue, apIVirtualMachine);
    return true;
}

}}  // namespace GameScript
