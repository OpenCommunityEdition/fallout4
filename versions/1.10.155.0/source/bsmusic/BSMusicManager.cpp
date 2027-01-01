#include "bscore/bsspinlock.h"
#include "bscore/bstbinaryheap.h"
#include "bscore/bstevent.h"
#include "bscore/bstpriorityqueue.h"
#include "bsmusic/bsimusictrack.h"
#include "bsmusic/bsimusictype.h"
#include "bsmusic/bsmusicevent.h"
#include "bsmusic/bsmusicmanager.local.h"
#ifdef BETAVERSION
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#endif

namespace { extern BSIMusicType *pCurrent; }
namespace { extern BSTEventSource<BSMusicEvent> MESource; }

#ifdef BETAVERSION
namespace MusicLog { extern SettingT<INISettingCollection> bMusicLoggingEnabled; }
#endif

namespace MusicLog {

#ifdef BETAVERSION
SettingT<INISettingCollection> bMusicLogEchoToDebugWindow("bMusicLogEchoToDebugWindow:Audio", true);

SettingT<INISettingCollection> bMusicLoggingEnabled("bMusicLoggingEnabled:Audio", false);

bool QEnabled() {
    return bMusicLoggingEnabled.Bool();
}

const char *GetMusicMessageName(BSMusicEvent::MUSIC_MESSAGE_TYPE aeMsg) {
    switch (aeMsg) {
    case BSMusicEvent::MMT_UNPAUSE:
        return "MMT_UNPAUSE";
    case BSMusicEvent::MMT_PAUSE:
        return "MMT_PAUSE";
    case BSMusicEvent::MMT_REMOVE_IMMEDIATE:
        return "MMT_REMOVE_IMMEDIATE";
    case BSMusicEvent::MMT_REMOVE:
        return "MMT_REMOVE";
    case BSMusicEvent::MMT_ADD:
        return "MMT_ADD";
    }
    return "InvalidMessage?";
}
#endif

}  // namespace MusicLog

namespace {

NoMusic::NoMusic() {
    ucPriority = 100;
}

void NoMusic::DoUpdate() {}

void NoMusic::DoPlay() {
    eTypeStatus = BSIMusicTrack::MS_PLAYING;
}

void NoMusic::DoPause() {
    eTypeStatus = BSIMusicTrack::MS_PAUSED;
}

void NoMusic::DoFinish(bool abValue) {
    eTypeStatus = BSIMusicTrack::MS_FINISHED;
}

NoMusic NoMusicType;
BSSpinLock MusicLock;
BSTPriorityQueue<BSIMusicType *, TrackPriorityCompareFunctor, BSTDefaultBinaryHeap> MusicQueue;
BSTEventSource<BSMusicEvent> MESource;

}  // namespace

void BSMusicEvent::ProcessEvent(const BSMusicEvent &arEvt) {
    MESource.Notify(arEvt);
}

namespace BSMusicManager {

const BSIMusicType *QCurrentMusic() {
    return pCurrent;
}

}  // namespace BSMusicManager
