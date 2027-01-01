#include "bsaudio/bsaudiomanager.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmovie/movieplayer.h"
#include "bsmusic/bsmusicevent.h"
#include "game/misc/bgsmovieplayer.h"
#include "game/misc/main.h"

extern MoviePlayer *pMoviePlayer;
extern SettingT<INISettingCollection> uMovieFadeGameAudioMS;
namespace TESAudio { void PauseUnpauseAllAudio(bool, unsigned int); }
namespace BSGraphics { extern Renderer gRenderer; }
namespace DeferredDeleter { void Add(const MovieResource &); }
extern Main *appMain;
namespace BSGraphics { extern State gState; }

SettingT<INISettingCollection> BGSMoviePlayer::sIntroSequence("sIntroSequence:General", "GameIntro_V3_B.bk2");
SettingT<INISettingCollection> BGSMoviePlayer::sIntroMovie("sIntroMovie:General", "");
SettingT<INISettingCollection> BGSMoviePlayer::fChancesToPlayAlternateIntro("fChancesToPlayAlternateIntro:General", 0.2f);
SettingT<INISettingCollection> uMovieFadeGameAudioMS("uMovieFadeGameAudioMS:General", 4000u);

void BGSMoviePlayer::Destroy() {
    pMoviePlayer->StopCurrentMovie();
    delete pMoviePlayer;
    pMoviePlayer = 0;
}

BGSMoviePlayer::BGSMoviePlayer() {
    Initialize(BSAudioManager::QInstance().IsAudioInitialized());
}

BGSMoviePlayer::~BGSMoviePlayer() {
    Shutdown();
}

void BGSMoviePlayer::MuteAudio() {
    TESAudio::PauseUnpauseAllAudio(true, uMovieFadeGameAudioMS.UInt());
}

void BGSMoviePlayer::UnmuteAudio() {
    TESAudio::PauseUnpauseAllAudio(false, uMovieFadeGameAudioMS.UInt());
}

void BGSMoviePlayer::PauseMusic() {
    BSMusicEvent kMusicEvent(0, BSMusicEvent::MMT_PAUSE, "");
    BSMusicEvent::ProcessEvent(kMusicEvent);
}

void BGSMoviePlayer::UnPauseMusic() {
    BSMusicEvent kMusicEvent(0, BSMusicEvent::MMT_UNPAUSE, "");
    BSMusicEvent::ProcessEvent(kMusicEvent);
}

void BGSMoviePlayer::LockRenderer() {
    BSGraphics::gRenderer.Lock();
}

void BGSMoviePlayer::UnlockRenderer() {
    BSGraphics::gRenderer.Unlock();
}

unsigned int BGSMoviePlayer::GetScreenWidth() {
    return BSGraphics::gState.uiBackBufferWidth;
}

unsigned int BGSMoviePlayer::GetScreenHeight() {
    return BSGraphics::gState.uiBackBufferHeight;
}

bool BGSMoviePlayer::IsRendererInsideFrame() {
    return BSGraphics::gState.bInsideFrame;
}

void BGSMoviePlayer::QueueResourceDeletion(BINKTEXTURESET *apTextureSet) {
    MovieResource kMovieResource(apTextureSet, Main::QFrameCount());
    DeferredDeleter::Add(kMovieResource);
}

unsigned int BGSMoviePlayer::GetMainThreadID() {
    if (appMain)
        return appMain->GetThread();
    return 0;
}
