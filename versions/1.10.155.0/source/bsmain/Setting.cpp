#include "bsmain/setting.h"
#include "bsmain/setting.local.h"

namespace SettingHandlerMap { namespace {

RemoveAtFunctor::RemoveAtFunctor(void (*apFn)(const Setting &)) : pFn(apFn) {}

bool RemoveAtFunctor::operator()(const Setting *apSetting, void (*apValue)(const Setting &)) {
    return pFn == apValue;
}

}}  // namespace SettingHandlerMap
