#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.local.h"

namespace GameScript { namespace {

ScriptWithStage::ScriptWithStage() : bSetStageOnStart(false), uiStageToSet(0), uiStackID(0) {
    pVM = 0;
}

ScriptWithStage::ScriptWithStage(bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID,
                                 BSScript::IVirtualMachine *apVM) : bSetStageOnStart(abSetStageOnStart), uiStageToSet(auiStageToSet),
                                 uiStackID(auiStackID), pVM(apVM) {}

SaveItemsDoneFunctor::SaveItemsDoneFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SaveItemsDoneFunctor::QSuccess() const {
    return bSuccess;
}

WriteScriptsWithStageFunctor::WriteScriptsWithStageFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool WriteScriptsWithStageFunctor::QSuccess() const {
    return bSuccess;
}

UnregisterAliasForEventsFunctor::UnregisterAliasForEventsFunctor(BSScript::IObjectHandlePolicy &arkHandlePolicy) :
                                                                 rkHandlePolicy(arkHandlePolicy) {}

}}  // namespace GameScript

namespace GameScript { namespace QuestMgrInternal {

WaitingOnQuestStartScripts::WaitingOnQuestStartScripts() {}

}}  // namespace GameScript::QuestMgrInternal
