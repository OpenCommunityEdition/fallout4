#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsstorage.h"
#include "game/script/eventhandlers/bgsgamescriptpathingcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptpathingcallbackmgr.local.h"

namespace GameScript { namespace {

SavePathingCallbackFunctor::SavePathingCallbackFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SavePathingCallbackFunctor::QSuccess() const {
    return bSuccess;
}

}}  // namespace GameScript

namespace GameScript { namespace Internal {

LatentPathingCallback::LatentPathingCallback() : uiStackID(0) {
    spVM = 0;
}

LatentPathingCallback::LatentPathingCallback(unsigned int auiStackID, BSScript::IVirtualMachine *apVM) : uiStackID(auiStackID),
                                             spVM(apVM) {}

}}  // namespace GameScript::Internal
