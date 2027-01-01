#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bsaudio/xaudio2/bsxaudio2datasrc.h"
#include "bsaudio/xaudio2/bsxaudio2gamesound.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "sdk/directx/include/d3d9types.h"
#include "sdk/directx/include/x3daudio.h"
#include "sdk/directx/include/xaudio2.h"

#undef BS_FILE
#define BS_FILE "XAudio2\\BSXAudio2GameSound.cpp"
namespace { extern float *pDefaultMonoOutputMatrix; }
namespace { extern float *pDefaultStereoOutputMatrix; }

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

bool BSXAudio2GameSound::TestAsyncOpenReady() {
    BSXAudio2DataSrc *format = static_cast<BSXAudio2DataSrc *>(spSource.GetPtr());
    return format && format->DoTestAsyncOpenReady();
}

bool BSXAudio2GameSound::FinishAsyncOpen() {
    AutoMemContext tempMemContext(MC_AUDIO_SOUND, true, BS_FILE, 213);
    bool breturn = false;
    BSXAudio2DataSrc *sound = static_cast<BSXAudio2DataSrc *>(spSource.GetPtr());
    if (sound && sound->DoFinishAsyncOpen()) {
        uiStateFlags &= ~0x2;
        breturn = true;
    }
    return OpenResult(breturn);
}

void BSXAudio2GameSound::SetVolumeImpl() {
    if (pSourceVoice)
        pSourceVoice->SetVolume(CalcEffectiveVolumeAmplitude(), 0);
}

long BSXAudio2GameSound::StartXAudio2Voice(unsigned int auiCurrSampleOffset) {
    if (pSourceVoice) {
        XAUDIO2_VOICE_STATE state;
        pSourceVoice->GetState(&state);
        iNetSamplesAtStart = static_cast<unsigned int>(state.SamplesPlayed) - auiCurrSampleOffset;
        return pSourceVoice->Start(0, 0);
    }
    return -2147467259;
}

void BSXAudio2GameSound::GetEmitterPositionImpl(NiPoint3 &arPosition) const {
    arPosition.x = Emitter.Position.x;
    arPosition.y = Emitter.Position.z;
    arPosition.z = Emitter.Position.y;
}

void BSXAudio2GameSound::DoApplyFrequency() {
    if (pSourceVoice) {
        float fmultiplier = UpdateFrequencyModifier() * fInitialFrequencyMult;
        if (pOutputModel && const_cast<BSISoundOutputModel *>(pOutputModel)->GetUseDoppler() && DSPSettings.DopplerFactor > 0.0f)
            fmultiplier *= DSPSettings.DopplerFactor;
        if (fmultiplier > 2.0f) {
            fmultiplier = 2.0f;
        } else if (fmultiplier < 0.0009765625f)
            fmultiplier = 0.0009765625f;
        pSourceVoice->SetFrequencyRatio(fmultiplier, 0);
    }
}

void BSXAudio2GameSound::Seek(unsigned int auiMilliseconds) {
    if (pSourceVoice)
        SeekInSamples(static_cast<BSXAudio2DataSrc *>(spSource.GetPtr())->MillisecondsToSamples(auiMilliseconds));
}

void BSXAudio2GameSound::WaitForSyncedSeek() {
    PauseImpl();
    if (pSourceVoice)
        pSourceVoice->FlushSourceBuffers();
}

bool BSXAudio2GameSound::IsSeeking() const {
    return iSeekSampleOffset != -1;
}

unsigned int BSXAudio2GameSound::GetCurrentPlaybackPosition() const {
    if (pSourceVoice) {
        BSXAudio2DataSrc *format = static_cast<BSXAudio2DataSrc *>(spSource.GetPtr());
        return format->SamplesToMilliseconds(const_cast<BSXAudio2GameSound *>(this)->GetCurrentPlaybackSamples());
    }
    return 0;
}

void BSXAudio2GameSound::OnVoiceProcessingPassStart(unsigned int auiValue) {}

void BSXAudio2GameSound::OnVoiceProcessingPassEnd() {}

void BSXAudio2GameSound::OnStreamEnd() {}

void BSXAudio2GameSound::OnBufferStart(void *apBuffer) {}

void BSXAudio2GameSound::OnLoopEnd(void *apBuffer) {}

void BSXAudio2GameSound::OnVoiceError(void *apBuffer, long aiValue) {}

void BSXAudio2GameSound::StopSyncedPlaybackImpl(BSGameSound &) {
    unsigned int f = uiStateFlags;
    f &= ~0x2000;
    uiStateFlags = f;
    bool a = (f & 0x80) != 0;
    bool b = (f & 0x200) != 0;
    if (a || b) {
        if (pSourceVoice->Stop(0, 0) >= 0)
            pSourceVoice->FlushSourceBuffers();
    }
    uiStateFlags &= ~0x280;
    if (spStreamState.GetPtr())
        spStreamState->UnregisterForStreamEvents(this);
}

void BSXAudio2GameSound::ClearDefaultOutputMatrices() {
    delete pDefaultMonoOutputMatrix;
    float *pData = pDefaultStereoOutputMatrix;
    pDefaultMonoOutputMatrix = 0;
    delete pData;
    pDefaultStereoOutputMatrix = 0;
}

#ifdef BETAVERSION
unsigned int BSXAudio2GameSound::GetChannels() const {
    return DSPSettings.SrcChannelCount;
}
#endif
