#include "bsmain/xinisetting.h"
#include "bssystem/bsstorage.h"
#include "game/script/bgsgamescriptutils.local.h"

SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");

namespace GameScript { namespace {

SaveSuspendedScriptArrayFunctor::SaveSuspendedScriptArrayFunctor(BSStorage &arStorage) : bSuccess(true), rStorage(arStorage) {}

bool SaveSuspendedScriptArrayFunctor::QSuccess() const {
    return bSuccess;
}

EmptyStoryEventArgConverter::EmptyStoryEventArgConverter(unsigned int auiValue, const char *apString) {}

bool EmptyStoryEventArgConverter::QExists() const {
    return false;
}

bool StoryEventArgConverterBase::QExists() const {
    return true;
}

}}  // namespace GameScript
