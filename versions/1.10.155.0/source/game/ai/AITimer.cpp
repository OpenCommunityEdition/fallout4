#include <float.h>
#include "game/ai/aitimer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"

void AITimer::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fTargetTime, 4, 4);
    if (fStartTime < FLT_MAX && fStartTime > -FLT_MAX)
        fStartTime += fTimer;
}

void AITimeStamp::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
    if (fTimeStamp < FLT_MAX && fTimeStamp > -FLT_MAX)
        fTimeStamp += AITimer::QTimer();
}
