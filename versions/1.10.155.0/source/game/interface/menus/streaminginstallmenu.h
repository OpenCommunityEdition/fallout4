#pragma once
#include <memory>
#include "bscore/bstarray.h"
#include "bsmovie/movieplayer.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSFixedString;
class BSGFxShaderFXTarget;
class BSTArrayHeapAllocator;
class UIMessage;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

namespace nsStreamingInstallMenu {

enum SWF_CODE_FUNCS {
    SCF_ON_UPDATE_PROGRESS_REQUEST,
};

}  // namespace nsStreamingInstallMenu

class StreamingInstallMenu : public GameMenuBase {
public:
    StreamingInstallMenu(const UIMessage &);
    virtual ~StreamingInstallMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    static void Render();
    static void OpenStreamingInstallMenu();
    static void OnThreadVideoLoaded();
protected:
    void UpdateInstallProgress();
private:
    void CloseMenuBink();
    bool QFinishedPlayingVideoPlaylist();
    void ShuffleVideoPlaylist();
    void UpdateVideoPlaylist(float afTimeDelta);
    void InitializeMovieSources();
public:
    static const BSFixedString MsgThreadHasFinishedPreLoadingVideo;
private:
    static bool MovieIsPreLoading;
    static BSStringT<char, -1, DynamicMemoryManagementPol> VideoToPlay;
    static BSStringT<char, -1, DynamicMemoryManagementPol> VideoToPlaySuffixToTry;
    static Movie::PlaybackSettings VideoToPlaySettings;
    bool isLoopingBinkShown;  // 0xe0
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pProgressTextTextbox;  // 0xe8
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pProgressNumberTextbox;  // 0xf0
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pProgressPercentCharTextbox;  // 0xf8
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pFilterHolder;  // 0x100
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pLoadingIcon;  // 0x108
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pBackgroundScreen;  // 0x110
    unsigned short MoviePlayIndex;  // 0x118
    float MovieDelayTimer;  // 0x11c
    bool PostIntallationInitialized;  // 0x120
    bool ReadyToStartGame;  // 0x121
    float MovieDelayTimerConfig;  // 0x124
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> RandomMoviePlaylistA;  // 0x128
};
