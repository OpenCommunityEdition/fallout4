#include <windows.h>
#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/xaudio2/bsxaudio2datasrc.h"
#include "bsaudio/xaudio2/rifffileutils.h"
#include "bscore/bsassert.h"
#include "bscore/bstevent.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceid.h"
#include "sdk/directx/include/audiodefs.h"
#include "sdk/directx/include/xma2defs.h"

#undef BS_FILE
#define BS_FILE "XAudio2\\BSXAudio2DataSrc.cpp"
extern const float fSecondsPerMillisecondC;

namespace {

void TrackInstance(bool abCreating) {}

bool QXWMA(unsigned int auiFoundExt) {
    return auiFoundExt == BSXAudio2DataSrc::MusExt.AudID.QExt();
}

bool QStreamable(unsigned int auiFoundExt) {
    return auiFoundExt == BSXAudio2DataSrc::MusExt.AudID.QExt() || auiFoundExt == BSXAudio2DataSrc::WavExt.AudID.QExt();
}

}  // namespace

unsigned int BSXAudio2DataSrc::GetPlayBegin() const {
    switch (XA2Format.WavFmt.Format.wFormatTag) {
    case 1:
    case 353:
        return 0;
    case 358:
        return XA2Format.XMA2Fmt.PlayBegin;
    }
    BSASSERT(522, false, "Unhandled file format in BSXAudio2GameSound::GetPlayBegin()");
    return 0;
}

unsigned int BSXAudio2DataSrc::SamplesToMilliseconds(unsigned int auiSamples) const {
    BSASSERT(605, XA2Format.WavFmt.Format.nSamplesPerSec > 0, "Invalid audio format: Sample rate must be > 0");
    return static_cast<unsigned int>(static_cast<__int64>(1000.0f / static_cast<float>(XA2Format.WavFmt.Format.nSamplesPerSec) * static_cast<float>(auiSamples)));
}

unsigned int BSXAudio2DataSrc::MillisecondsToSamples(unsigned int auiMilliseconds) const {
    return static_cast<unsigned int>(static_cast<__int64>(static_cast<float>(XA2Format.WavFmt.Format.nSamplesPerSec) * fSecondsPerMillisecondC * static_cast<float>(auiMilliseconds)));
}

bool BSXAudio2DataSrc::IsLastStreamPacket(BSXAudio2DataSrc::StreamPacket &arPacket) {
    return spAsyncStream && arPacket.uiDataOffset + arPacket.uiPlaybackBufferUtilization >= RiffData.uiDataSize;
}

unsigned int BSXAudio2DataSrc::GetStorageSize() const {
    return LeadBuff.uiSize;
}

void BSXAudio2StreamState::ResetStream() {
    bResetQueued = true;
    iDesiredDataOffset = -1;
}

void BSXAudio2StreamState::RegisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent> *apSink) {
    RegisterSink(apSink);
}

void BSXAudio2StreamState::UnregisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent> *apSink) {
    UnregisterSink(apSink);
}
