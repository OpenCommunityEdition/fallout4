#include "bsmain/xinisetting.h"
#include "game/misc/seendata.h"

SettingT<INISettingCollection> iNumBitsForFullySeen("iNumBitsForFullySeen:General", 248);

float SeenData::GetSeenPosSize() {
    return fPosSize;
}
