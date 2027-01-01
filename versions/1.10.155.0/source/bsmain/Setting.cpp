#include "bsmain/setting.h"
#include "bsmain/setting.local.h"

bool Setting::IsPrefSetting() {
    return false;
}

namespace SettingHandlerMap { namespace {

RemoveAtFunctor::RemoveAtFunctor(void (*apFn)(const Setting &)) : pFn(apFn) {}

bool RemoveAtFunctor::operator()(const Setting *apSetting, void (*apValue)(const Setting &)) {
    return pFn == apValue;
}

}}  // namespace SettingHandlerMap
