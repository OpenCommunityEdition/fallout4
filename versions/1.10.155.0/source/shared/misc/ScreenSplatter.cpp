#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/screensplatter.h"

SettingT<INISettingCollection> bBloodSplatterEnabled("bBloodSplatterEnabled:ScreenSplatter", true);

void BSSplatterExtraData::InitSDM() {
    sTag = BSFixedString("SPD");
}

void BSSplatterExtraData::KillSDM() {
    sTag = BSFixedString(0);
}

void ScreenSplatter::Clear() {
    if (bEnabled) {
        spRoot->DetachAllChildren();
        uiCount = 0;
    }
}
