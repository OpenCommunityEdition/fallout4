#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiolistener.h"
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsnullimplaudio.h"
#include "bsaudio/bsnullimplaudiolistener.h"
#include "bsaudio/bsnullimplgamesound.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"

#undef BS_FILE
#define BS_FILE "BSNullImplAudio.cpp"
extern BSFixedString NullAudioName;

const BSFixedString &BSNullImplAudio::GetNullImplSystemName() {
    return NullAudioName;
}

const BSFixedString &BSNullImplAudio::GetSystemName() {
    return NullAudioName;
}

bool BSNullImplAudio::Init() {
    AutoMemContext memContext(MC_AUDIO_SYSTEM, true, BS_FILE, 45);
    pListener = new BSNullImplAudioListener;
    bInitialized = true;
    return true;
}

void BSNullImplAudio::Shutdown() {
    AutoMemContext memContext(MC_AUDIO_SYSTEM, true, BS_FILE, 55);
    bInitialized = false;
    delete pListener;
    pListener = 0;
}

BSGameSound *BSNullImplAudio::GetGameSound(const BSResource::ID &arFile) {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, BS_FILE, 65);
    return new BSNullImplGameSound(arFile);
}

void BSNullImplAudio::ReleaseGameSound(BSGameSound *apSound) {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, BS_FILE, 74);
    delete apSound;
}
