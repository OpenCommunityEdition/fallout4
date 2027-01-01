#pragma once
#include "bscore/bstevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"

class ButtonEvent;
class InputEvent;
class UIMessage;
struct BinkMovieStoppedPlayingEvent;
template <class T> class BSTEventSource;

namespace nsPlayBinkMenu {

enum BinkPlayFlags : unsigned int {
    BPF_Interruptible = 1,
    BPF_Letterboxed,
    BPF_AudioMuted = 4,
    BPF_MusicMuted = 8,
    BPF_IsNewGameBink = 16,
};

struct InitData {
    InitData() : DataFlags(0) {}
    bool CheckFlag(unsigned int aFlag) const { return (DataFlags & aFlag) != 0; }

    void SetFlag(unsigned int aFlag, bool aFlagOn) {
        if (aFlagOn)
            DataFlags |= aFlag;
        else
            DataFlags &= ~aFlag;
    }

    BSFixedString Filename;
    unsigned int DataFlags;
};

}  // namespace nsPlayBinkMenu

extern char g_pPlayBinkMenuNameA[];

class PlayBinkMenu : public GameMenuBase, public BSTEventSink<BinkMovieStoppedPlayingEvent> {
public:
    PlayBinkMenu(const UIMessage &arMessage);
    virtual ~PlayBinkMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void AdvanceMovie(float aTimeDelta, unsigned __int64 aTime);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
private:
    virtual BSEventNotifyControl ProcessEvent(const BinkMovieStoppedPlayingEvent &, BSTEventSource<BinkMovieStoppedPlayingEvent> *);
    unsigned __int64 LastAdvanceMovieTime;
    unsigned __int64 TimeButtonWasPressed;
    const nsPlayBinkMenu::InitData MenuInitData;
};
