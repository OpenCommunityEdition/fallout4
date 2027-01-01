#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> bregisterAllVDBViewersS("bRegisterAllVDBViewers:HAVOK", false);

}  // namespace

SettingT<INISettingCollection> bhavokDebugS("bHavokDebug:HAVOK", true);
SettingT<INISettingCollection> bshowDisabledAsserts("bshowDisabledAsserts:HAVOK", false);

namespace bhkVisualDebugger {

void InitSDM() {}

}  // namespace bhkVisualDebugger
