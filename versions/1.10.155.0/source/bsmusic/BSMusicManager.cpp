#include "bscore/bstevent.h"
#include "bsmusic/bsimusictrack.h"
#include "bsmusic/bsimusictype.h"
#include "bsmusic/bsmusicevent.h"
#include "bsmusic/bsmusicmanager.local.h"

namespace { extern BSIMusicType *pCurrent; }
namespace { extern BSTEventSource<BSMusicEvent> MESource; }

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

}  // namespace

void BSMusicEvent::ProcessEvent(const BSMusicEvent &arEvt) {
    MESource.Notify(arEvt);
}

namespace BSMusicManager {

const BSIMusicType *QCurrentMusic() {
    return pCurrent;
}

}  // namespace BSMusicManager
