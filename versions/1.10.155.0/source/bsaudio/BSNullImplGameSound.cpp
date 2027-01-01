#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsnullimplgamesound.h"
#include "bsresource/bsresourceid.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

BSNullImplGameSound::BSNullImplGameSound(const BSResource::ID &arFile) : BSGameSound(arFile), Position(NiPoint3::ZERO) {}

bool BSNullImplGameSound::Prepare() {
    uiStateFlags |= GSF_PREPARED;
    return true;
}

void BSNullImplGameSound::StopImpl(bool abValue) {
    uiStateFlags &= ~0x280;
}

void BSNullImplGameSound::StartSyncedPlaybackImpl(BSGameSound &arGameSound) {
    PlayImpl();
}

void BSNullImplGameSound::StopSyncedPlaybackImpl(BSGameSound &arGameSound) {
    StopImpl(true);
}

bool BSNullImplGameSound::Update() {
    BSGameSound::Update();
    if ((uiSoundTypeFlags & GSF_FADING) == 0 && (uiSoundTypeFlags & GSF_INAUDIBLE_STOP) == 0 && (uiSoundTypeFlags & GSF_DECAY) == 0)
        uiStateFlags &= ~GSF_PLAYING;
    return true;
}

bool BSNullImplGameSound::SyncOpen() {
    return OpenResult(true);
}

bool BSNullImplGameSound::StartAsyncOpen() {
    return OpenResult(true);
}

bool BSNullImplGameSound::TestAsyncOpenReady() {
    return true;
}

bool BSNullImplGameSound::FinishAsyncOpen() {
    return true;
}

bool BSNullImplGameSound::HandleExternalOpen() {
    return OpenResult(true);
}

void BSNullImplGameSound::SetVolumeImpl() {}

void BSNullImplGameSound::UpdateEmitterPosition() {}

void BSNullImplGameSound::SetEmitterPositionImpl(const NiPoint3 &aNewPos) {
    Position = aNewPos;
}

void BSNullImplGameSound::GetEmitterPositionImpl(NiPoint3 &aPosition) const {
    aPosition = Position;
}

void BSNullImplGameSound::RecalcAttenuationCurveImpl() {}

void BSNullImplGameSound::DoApplyEffectChain() {}

void BSNullImplGameSound::DoApplyReverbIndex() {}

void BSNullImplGameSound::Seek(unsigned int auiValue) {}

void BSNullImplGameSound::WaitForSyncedSeek() {}

void BSNullImplGameSound::SeekForClone(const BSGameSound &arGameSound) {}

bool BSNullImplGameSound::IsSeeking() const {
    return false;
}

unsigned int BSNullImplGameSound::GetCurrentPlaybackPosition() const {
    return 0;
}
