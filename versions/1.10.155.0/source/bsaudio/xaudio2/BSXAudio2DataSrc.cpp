#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/xaudio2/bsxaudio2datasrc.h"
#include "bsresource/bsresourceid.h"

namespace {

bool QXWMA(unsigned int auiFoundExt) {
    return auiFoundExt == BSXAudio2DataSrc::MusExt.AudID.QExt();
}

bool QStreamable(unsigned int auiFoundExt) {
    return auiFoundExt == BSXAudio2DataSrc::MusExt.AudID.QExt() || auiFoundExt == BSXAudio2DataSrc::WavExt.AudID.QExt();
}

}  // namespace
