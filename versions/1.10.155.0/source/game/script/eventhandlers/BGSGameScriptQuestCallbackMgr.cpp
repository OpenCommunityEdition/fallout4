#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bsstorage.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.local.h"

namespace GameScript { namespace {

ScriptWithStage::ScriptWithStage() : bSetStageOnStart(false), uiStageToSet(0), uiStackID(0) {
    pVM = 0;
}

ScriptWithStage::ScriptWithStage(bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID,
                                 BSScript::IVirtualMachine *apVM) : bSetStageOnStart(abSetStageOnStart), uiStageToSet(auiStageToSet),
                                 uiStackID(auiStackID), pVM(apVM) {}

SaveItemsDoneFunctor::SaveItemsDoneFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

WriteScriptsWithStageFunctor::WriteScriptsWithStageFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

UnregisterAliasForEventsFunctor::UnregisterAliasForEventsFunctor(BSScript::IObjectHandlePolicy &arkHandlePolicy) :
                                                                 rkHandlePolicy(arkHandlePolicy) {}

}}  // namespace GameScript
