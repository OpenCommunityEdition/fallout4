#include "bscore/bsspinlock.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresource.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bgsgamevm.local.h"

SettingT<INISettingCollection> fVMUpdateBudgetMS("fUpdateBudgetMS:Papyrus", 1.2f);
SettingT<INISettingCollection> fVMExtraTaskletBudgetMS("fExtraTaskletBudgetMS:Papyrus", 1.2f);
SettingT<INISettingCollection> fVMPostLoadUpdateTimeMS("fPostLoadUpdateTimeMS:Papyrus", 500.0f);
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);

namespace {

ScriptFoundCallback::ScriptFoundCallback() {}

BaseCallbackAdapter::BaseCallbackAdapter() : WaitingCalls(0) {}

UserLogDeleteFunctor::UserLogDeleteFunctor() {}

SaveUserLogFunctor::SaveUserLogFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SaveUserLogFunctor::QSuccess() const {
    return bSuccess;
}

SaveDelayedFunctorsFunctor::SaveDelayedFunctorsFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SaveDelayedFunctorsFunctor::QSuccess() const {
    return bSuccess;
}

}  // namespace

BSResource::ArchiveFoundStreamCB *GameVM::GetArchiveFoundStreamCB() {
    return &BSTSingletonImplicit<ScriptFoundCallback>::QInstance();
}
