#include "bsmain/xinisetting.h"
#include "game/interface/bsidleinputwatcher.h"

SettingT<INISettingCollection> fSecsBeforeIdle("fSecsBeforeIdle:General", 120.0f);

BSIdleInputWatcher::BSIdleInputWatcher() : uiLastInputTime(0xffffffffffffffff), byDisableCount(0), bIsInputIdle(false) {
}
