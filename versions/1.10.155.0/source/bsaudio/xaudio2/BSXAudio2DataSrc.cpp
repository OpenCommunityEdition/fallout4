#include <windows.h>
#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/xaudio2/bsxaudio2datasrc.h"
#include "bsaudio/xaudio2/rifffileutils.h"
#include "bscore/bsassert.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstsmartpointer.h"
#include "sdk/directx/include/audiodefs.h"
#include "sdk/directx/include/xma2defs.h"

#undef BS_FILE
#define BS_FILE "XAudio2\\BSXAudio2DataSrc.cpp"
extern const float fSecondsPerMillisecondC;
const unsigned int FMT_READ_SIZE = 0x30000;
const unsigned int XWMA_PACKET_SIZE = 2500;

namespace {

BSSpinLock PacketLock;
BSTSmallArray<BSXAudio2DataSrc::StreamPacket *, 4> PacketPool;
BSSpinLock TailReadMapLock;

void TrackInstance(bool abCreating) {}

bool QXWMA(unsigned int auiFoundExt) {
    return auiFoundExt == BSXAudio2DataSrc::MusExt.AudID.QExt();
}

bool QStreamable(unsigned int auiFoundExt) {
    return auiFoundExt == BSXAudio2DataSrc::MusExt.AudID.QExt() || auiFoundExt == BSXAudio2DataSrc::WavExt.AudID.QExt();
}

unsigned int QFmtStreamReadSize(unsigned int auiExt, unsigned int auiFileSize) { return QXWMA(auiExt) ? auiFileSize / XWMA_PACKET_SIZE + FMT_READ_SIZE + 0x80 : FMT_READ_SIZE; }

}  // namespace

BSTSmallArray<BSResource::ID, 3> BSAudioDataSrc<BSXAudio2DataSrc>::PlatformExtensionsA;

unsigned int BSXAudio2DataSrc::GetTotalSamples() const {
    unsigned long samples = 0;
    switch (XA2Format.WavFmt.Format.wFormatTag) {
    case 358:
        samples = XA2Format.XMA2Fmt.SamplesEncoded;
        break;
    case 353:
        samples = pDPDSArray[RiffData.uiDPDSPackets - 1] * 8 / (XA2Format.WavFmt.Format.nChannels * XA2Format.WavFmt.Format.wBitsPerSample);
        break;
    case 1:
        samples = RiffData.uiDataSize / XA2Format.WavFmt.Format.nBlockAlign;
        break;
    }
    return samples;
}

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

unsigned int BSXAudio2DataSrc::GetDataOffsetForSample(unsigned int auiSampleIndex) const {
    unsigned int retval = 0;
    switch (XA2Format.WavFmt.Format.wFormatTag) {
    case 1:
        retval = XA2Format.WavFmt.Format.nBlockAlign * auiSampleIndex;
        break;
    case 353: {
        int scaled = (XA2Format.WavFmt.Format.wBitsPerSample * XA2Format.WavFmt.Format.nChannels >> 3) * auiSampleIndex;
        unsigned int uipacketIndex = RiffData.uiDPDSPackets - 1;
        unsigned int uidesiredByteOffset = 0;
        if (uipacketIndex) {
            unsigned int *current = pDPDSArray;
            do {
                if (*current > scaled)
                    break;
                ++uidesiredByteOffset;
                ++current;
            } while (uidesiredByteOffset < uipacketIndex);
        }
        return uidesiredByteOffset * XA2Format.WavFmt.Format.nBlockAlign;
    }
    }
    return retval;
}

unsigned int BSXAudio2DataSrc::GetSampleIndexForDataOffset(unsigned int auiDataOffset) const {
    unsigned int uiretval = 0;
    switch (XA2Format.WavFmt.Format.wFormatTag) {
    case 1:
        uiretval = auiDataOffset / XA2Format.WavFmt.Format.nBlockAlign;
        break;
    case 353: {
        int bytesPerBlock = XA2Format.WavFmt.Format.nChannels * XA2Format.WavFmt.Format.wBitsPerSample >> 3;
        unsigned int uipacketIndex = auiDataOffset / XA2Format.WavFmt.Format.nBlockAlign;
        if (uipacketIndex)
            uiretval = pDPDSArray[uipacketIndex - 1];
        uiretval /= bytesPerBlock;
        break;
    }
    }
    return uiretval;
}

unsigned int BSXAudio2DataSrc::SamplesToMilliseconds(unsigned int auiSamples) const {
    BSASSERT(605, XA2Format.WavFmt.Format.nSamplesPerSec > 0, "Invalid audio format: Sample rate must be > 0");
    return static_cast<unsigned int>(static_cast<__int64>(1000.0f / static_cast<float>(XA2Format.WavFmt.Format.nSamplesPerSec) * static_cast<float>(auiSamples)));
}

unsigned int BSXAudio2DataSrc::MillisecondsToSamples(unsigned int auiMilliseconds) const {
    return static_cast<unsigned int>(static_cast<__int64>(static_cast<float>(XA2Format.WavFmt.Format.nSamplesPerSec) * fSecondsPerMillisecondC * static_cast<float>(auiMilliseconds)));
}

void BSXAudio2DataSrc::AlignForFormat(unsigned int &auirBufferPosition, bool abPad) const {
    unsigned int alignment = 0;
    switch (XA2Format.WavFmt.Format.wFormatTag) {
    case 1:
    case 353:
        alignment = 0;
        break;
    case 358:
        alignment = 128;
        break;
    default:
        return;
    }
    if (alignment) {
        unsigned int aligned = auirBufferPosition - (auirBufferPosition & alignment - 1);
        if (abPad)
            aligned += alignment;
        auirBufferPosition = aligned;
    }
}

bool BSXAudio2DataSrc::TestReadFromStream() {
    unsigned __int64 uidummy;
    AutoMemContext tempMemContext(MC_AUDIO_VOICE, true, BS_FILE, 678);
    return !spAsyncStream->Wait(uidummy, false);
}

bool BSXAudio2DataSrc::IsLastStreamPacket(BSXAudio2DataSrc::StreamPacket &arPacket) {
    return spAsyncStream && arPacket.uiDataOffset + arPacket.uiPlaybackBufferUtilization >= RiffData.uiDataSize;
}

unsigned int BSXAudio2DataSrc::GetStorageSize() const {
    return LeadBuff.uiSize;
}

unsigned int BSXAudio2DataSrc::GetDurationMS() const {
    unsigned int samples = 0;
    switch (XA2Format.WavFmt.Format.wFormatTag) {
    case 1:
        samples = RiffData.uiDataSize / XA2Format.WavFmt.Format.nBlockAlign;
        break;
    case 353:
        samples = pDPDSArray[RiffData.uiDPDSPackets - 1] * 8 / (XA2Format.WavFmt.Format.wBitsPerSample * XA2Format.WavFmt.Format.nChannels);
        break;
    case 358:
        samples = XA2Format.XMA2Fmt.SamplesEncoded;
        break;
    }
    return static_cast<unsigned int>(1000.0f / XA2Format.WavFmt.Format.nSamplesPerSec * samples);
}

unsigned int BSXAudio2DataSrc::GetDecayMS() const {
    unsigned short t = XA2Format.WavFmt.Format.wFormatTag;
    unsigned int uiloopEnd = 0;
    switch (t) {
    case 1: {
        unsigned char low = RiffData.uiFlags >> 3;
        if (low & 1)
            uiloopEnd = RiffData.uiPCMLoopEnd;
        else
            uiloopEnd = const_cast<BSXAudio2DataSrc *>(this)->GetTotalSamples();
        break;
    }
    case 358:
        uiloopEnd = XA2Format.XMA2Fmt.LoopLength + XA2Format.XMA2Fmt.LoopBegin;
        break;
    }
    unsigned int uidecayMS = 0;
    if (uiloopEnd) {
        switch (t) {
        case 1:
            uidecayMS = RiffData.uiDataSize / XA2Format.WavFmt.Format.nBlockAlign;
            break;
        case 353: {
            unsigned int idx = RiffData.uiDPDSPackets - 1;
            unsigned int *arr = pDPDSArray;
            uidecayMS = (arr[idx] << 3) / (static_cast<unsigned int>(XA2Format.WavFmt.Format.wBitsPerSample) * static_cast<unsigned int>(XA2Format.WavFmt.Format.nChannels));
            break;
        }
        case 358:
            uidecayMS = XA2Format.XMA2Fmt.SamplesEncoded;
            break;
        }
        if (uiloopEnd != uidecayMS) {
            float f = XA2Format.WavFmt.Format.nSamplesPerSec;
            float fValue = uiloopEnd;
            float i = 1000.0f / f;
            uidecayMS = static_cast<unsigned int>(i * fValue) + 1;
        } else {
            uidecayMS = 0;
        }
    }
    return uidecayMS;
}

void BSXAudio2StreamState::ResetStream() {
    bResetQueued = true;
    iDesiredDataOffset = -1;
}

void BSXAudio2StreamState::Seek(unsigned int auiDataOffset) {
    if (auiDataOffset >= rDataSrc.QMetaData().uiDataSize)
        return;
    BSXAudio2DataSrc::StreamPacket **begin = pStreamPacketA;
    iDesiredDataOffset = auiDataOffset;
    bResetQueued = false;
    BSXAudio2DataSrc::StreamPacket **end = &begin[3];
    for (; begin != end; ++begin)
        (*begin)->uiFlags &= ~0x1;
}

void BSXAudio2StreamState::RegisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent> *apSink) {
    RegisterSink(apSink);
}

void BSXAudio2StreamState::UnregisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent> *apSink) {
    UnregisterSink(apSink);
}
