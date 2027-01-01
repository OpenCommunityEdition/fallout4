#include <windows.h>
#include "bsaudio/xaudio2/rifffileutils.h"
#include "bsaudio/xaudio2/rifffileutils.local.h"
#include "sdk/directx/include/audiodefs.h"
#include "sdk/directx/include/xma2defs.h"

const unsigned short WAVE_FORMAT_XMA2 = 0x166;

namespace {

bool ValidateFormat(const unsigned short &ausFormatType, unsigned int auiDataSize) {
    // All of them begin with a WAVEFORMAT.
    bool bresult = auiDataSize >= sizeof(WAVEFORMAT);
    if (bresult) {
        switch (ausFormatType) {
        case WAVE_FORMAT_PCM:
            bresult = auiDataSize >= sizeof(PCMWAVEFORMAT);
            break;
        case WAVE_FORMAT_EXTENSIBLE:
            bresult = auiDataSize >= sizeof(WAVEFORMATEXTENSIBLE);
            break;
        case WAVE_FORMAT_XMA2:
            bresult = auiDataSize == sizeof(XMA2WAVEFORMATEX);
            break;
        case WAVE_FORMAT_WMAUDIO2:
            bresult = auiDataSize != sizeof(WAVEFORMATEXTENSIBLE);
            break;
        default:
            bresult = false;
            break;
        }
    }
    return bresult;
}

}  // namespace

namespace RiffFile {

unsigned int QRiffChunkHeaderSize() {
    return 8;
}

}  // namespace RiffFile
