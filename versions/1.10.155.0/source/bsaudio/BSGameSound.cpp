#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsisoundcategory.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

void BSGameSound::Play() {
    PlayImpl();
}

void BSGameSound::Stop(bool abImmediate) {
    uiStateFlags &= ~GSF_INAUDIBLE_STOP;
    StopImpl(abImmediate);
}

void BSGameSound::SetEmitterPosition(const NiPoint3 &arPosition) {
    BackupPosition = arPosition;
    SetEmitterPositionImpl(arPosition);
}

void BSGameSound::GetEmitterPosition(NiPoint3 &arPosition) const {
    GetEmitterPositionImpl(arPosition);
}

bool BSGameSound::IsInCategory(const BSISoundCategory *apCategory, bool abExclusive) const {
    return pCategory && pCategory->Matches(apCategory, abExclusive);
}

float BSGameSound::CalcEffectiveVolumeAmplitude() const {
    return powf(10.0f, static_cast<float>(CalcEffectiveVolumeMillibels()) * 0.0005f);
}

void BSGameSound::OutputModelChangedImpl() {}

void BSGameSound::StartSyncedPlayback(BSGameSound &arBossSound) {
    StartSyncedPlaybackImpl(arBossSound);
}

void BSGameSound::StopSyncedPlayback(BSGameSound &arBossSound) {
    StopSyncedPlaybackImpl(arBossSound);
}
