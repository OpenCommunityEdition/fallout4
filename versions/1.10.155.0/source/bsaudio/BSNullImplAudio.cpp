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

extern MEM_CONTEXT etMemContextS;
extern BSFixedString NullAudioName;

const BSFixedString &BSNullImplAudio::GetNullImplSystemName() {
    return NullAudioName;
}

const BSFixedString &BSNullImplAudio::GetSystemName() {
    return NullAudioName;
}

bool BSNullImplAudio::Init() {
    AutoMemContext memContext(MC_AUDIO_SYSTEM, true, __FILE__, __LINE__);
    pListener = new BSNullImplAudioListener;
    bInitialized = true;
    return true;
}

void BSNullImplAudio::Shutdown() {
    AutoMemContext memContext(MC_AUDIO_SYSTEM, true, __FILE__, __LINE__);
    bInitialized = false;
    delete pListener;
    pListener = 0;
}

BSGameSound *BSNullImplAudio::GetGameSound(const BSResource::ID &arFile) {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, __FILE__, __LINE__);
    return new BSNullImplGameSound(arFile);
}

void BSNullImplAudio::ReleaseGameSound(BSGameSound *apSound) {
    AutoMemContext memContext(MC_AUDIO_SOUND, true, __FILE__, __LINE__);
    delete apSound;
}
