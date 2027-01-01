#include "bsmain/xinisetting.h"
#include "game/ai/aitimer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedurewander.h"
#include "shared/ai/iaiworldlocation.h"

SettingT<INISettingCollection> iFramesBetweenClosePointRequests("iFramesBetweenClosePointRequests:AI", 10);

unsigned int BGSProcedureWander::GetNumParamsExpected() const {
    return 4;
}

void BGSProcedureWanderExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    const IAIWorldLocation *pIAIWorldLocation = pLocation;
    if (pIAIWorldLocation)
        const_cast<IAIWorldLocation *>(pIAIWorldLocation)->InitLoadGame(apLoadGameBuffer);
}

void BGSProcedureWanderExecState::SetTimeRemaining(float afTime) {
    if (fDelayTimer.RemainingTime() > 0.0f)
        fDelayTimer.SetRemainingTime(afTime);
}
