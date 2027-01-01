#include "bsaudio/bsaudiodebugdata.h"

void BSAudioDebugData::SetReady() {
    DataReadyLock.Lock();
    bDataReady = true;
    DataReadyLock.Unlock();
}
