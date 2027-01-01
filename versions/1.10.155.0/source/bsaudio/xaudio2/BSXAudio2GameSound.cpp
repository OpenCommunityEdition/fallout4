#include "bsaudio/xaudio2/bsxaudio2gamesound.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "sdk/directx/include/d3d9types.h"
#include "sdk/directx/include/x3daudio.h"
#include "sdk/directx/include/xaudio2.h"

namespace {

SettingT<INISettingCollection> bShowMissingAudioWarnings("bShowMissingAudioWarnings:MESSAGES", true);

void NiPoint3ToX3DVector(const NiPoint3 &arPoint3, _D3DVECTOR &arX3DVector) {
    arX3DVector.x = arPoint3.x;
    arX3DVector.y = arPoint3.z;
    arX3DVector.z = arPoint3.y;
}

void X3DVectorToNiPoint3(const _D3DVECTOR &arX3DVector, NiPoint3 &arPoint3) {
    arPoint3.x = arX3DVector.x;
    arPoint3.y = arX3DVector.z;
    arPoint3.z = arX3DVector.y;
}

}  // namespace

void BSXAudio2GameSound::GetEmitterPositionImpl(NiPoint3 &arPosition) const {
    arPosition.x = Emitter.Position.x;
    arPosition.y = Emitter.Position.z;
    arPosition.z = Emitter.Position.y;
}

void BSXAudio2GameSound::WaitForSyncedSeek() {
    PauseImpl();
    if (pSourceVoice)
        pSourceVoice->FlushSourceBuffers();
}

bool BSXAudio2GameSound::IsSeeking() const {
    return iSeekSampleOffset != -1;
}

void BSXAudio2GameSound::OnVoiceProcessingPassStart(unsigned int auiValue) {}

void BSXAudio2GameSound::OnVoiceProcessingPassEnd() {}

void BSXAudio2GameSound::OnStreamEnd() {}

void BSXAudio2GameSound::OnBufferStart(void *apBuffer) {}

void BSXAudio2GameSound::OnLoopEnd(void *apBuffer) {}

void BSXAudio2GameSound::OnVoiceError(void *apBuffer, long aiValue) {}

#ifdef BETAVERSION
unsigned int BSXAudio2GameSound::GetChannels() const {
    return DSPSettings.SrcChannelCount;
}
#endif
