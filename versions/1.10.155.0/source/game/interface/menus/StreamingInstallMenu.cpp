#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessagequeue.h"
#include "bsmovie/movieplayer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystemutilities/bsgamestreamutility.h"
#include "game/interface/menus/streaminginstallmenu.h"
#include "scaleform/gfx/gfx_player.h"

extern MoviePlayer *pMoviePlayer;
namespace InterfaceStrings { const BSFixedString &QStreamingInstallMenu(); }

SettingT<INISettingCollection> sStreamInstallVideoPlayList("sStreamInstallVideoPlayList:General",
    "STRENGTH.bk2;PERCEPTION.bk2;ENDURANCE.bk2;CHARISMA.bk2;INTELLIGENCE.bk2;AGILITY.bk2;LUCK.bk2");

SettingT<INISettingCollection> uPlayVideoDelay("uInstallMenuPlayVideoDelay:General", 30u);
SettingT<INISettingCollection> bLoadVideoAsync("bInstallMenuLoadVideoAsync:General", false);
const BSFixedString StreamingInstallMenu::MsgThreadHasFinishedPreLoadingVideo("MsgFinishedPreLoadingVideo");

void StreamingInstallMenu::CloseMenuBink() {
    if (pMoviePlayer)
        pMoviePlayer->Stop();
}

void StreamingInstallMenu::OpenStreamingInstallMenu() {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QStreamingInstallMenu(), UIMT_SHOW);
}

bool StreamingInstallMenu::QFinishedPlayingVideoPlaylist() {
    return MoviePlayIndex >= RandomMoviePlaylistA.QSize();
}

void StreamingInstallMenu::ShuffleVideoPlaylist() {
    InitializeMovieSources();
}

void StreamingInstallMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("RequestRefreshInstallProgress", 0);
}

void StreamingInstallMenu::Call(const Scaleform::GFx::FunctionHandler::Params &params) {
    if (!static_cast<int>(reinterpret_cast<unsigned __int64>(params.pUserData)) && !ReadyToStartGame) {
        Scaleform::GFx::Value Progress;
        float progress = BSGameStreamUtility::QInstance().GetInstallProgress();
        if (progress >= 1.0f)
            progress = 1.0f;
        Progress.SetNumber(progress);
        MenuObj.Invoke("SetInstallProgress", 0, &Progress, 1);
    }
}
