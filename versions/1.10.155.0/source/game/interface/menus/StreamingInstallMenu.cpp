#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bsmovie/movieplayer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/streaminginstallmenu.h"

extern MoviePlayer *pMoviePlayer;
namespace InterfaceStrings { const BSFixedString &QStreamingInstallMenu(); }

SettingT<INISettingCollection> sStreamInstallVideoPlayList("sStreamInstallVideoPlayList:General",
    "STRENGTH.bk2;PERCEPTION.bk2;ENDURANCE.bk2;CHARISMA.bk2;INTELLIGENCE.bk2;AGILITY.bk2;LUCK.bk2");

SettingT<INISettingCollection> uPlayVideoDelay("uInstallMenuPlayVideoDelay:General", 30u);
SettingT<INISettingCollection> bLoadVideoAsync("bInstallMenuLoadVideoAsync:General", false);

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
