#include "bscore/bscoremath.h"
#include "bsmain/setting.h"
#include "game/magic/scripteffect.h"
#include "game/magic/slowtimeeffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> sMagicSlowTimeNoRecast;

const char *SlowTimeEffect::GetNoRecastString() {
    return sMagicSlowTimeNoRecast.String();
}

void SlowTimeEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ScriptEffect::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->GetVersion() >= 12) {
        int iValue = 0;
        apLoadGameBuffer->LoadDataEndian(&iValue, 4, 4);
        CurrUpdateStatus = iValue;
    }
}
