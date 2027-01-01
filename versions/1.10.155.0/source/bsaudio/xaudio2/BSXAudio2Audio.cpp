#include "bsaudio/xaudio2/bsxaudio2audio.local.h"
#include "sdk/directx/include/xaudio2.h"

namespace {

bool SetupXAudio2Debugging(IXAudio2 &arXAudio2) {
    return true;
}

void BSXAudio2Graph::StopEngine() {
    IXAudio2 *pXAudio22 = pXAudio2;
    if (pXAudio22)
        pXAudio22->StopEngine();
}

}  // namespace
