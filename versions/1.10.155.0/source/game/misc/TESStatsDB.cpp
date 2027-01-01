#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/misc/mainstatus.h"
#include "game/misc/tesstatsdb.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsperk.h"

namespace { extern unsigned int uiCurrBufferPos; }
namespace { extern bool bRunning; }
namespace BSBuildInfo { const char *GetExecutableName(); }
namespace { void InitSDM(); }
namespace MainStatus { void UnregisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace { void KillSDM(); }
namespace { void DmStandardStuff(); }
namespace { void EndNotification(); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace PerkAdded { void NotifyOfAddedPerk(const Actor *, const BGSPerk *, unsigned char); }

namespace {

void StartPipe() {}

void StartNotification() {
    uiCurrBufferPos = 0;
}

StatTrackingCmdLine::StatTrackingCmdLine() {
    pExeName = BSBuildInfo::GetExecutableName();
}

StatTrackingCmdLine::~StatTrackingCmdLine() {}

BSEventNotifyControl StatTrackingCmdLine::ProcessEvent(const MainStatus::StageEvent &arStageEvent,
                                                       BSTEventSource<MainStatus::StageEvent> *apTEventSource) {
    if (arStageEvent.QStage() == MainStatus::StageEvent::InitialLoad) {
        bRunning = true;
        InitSDM();
    } else if (arStageEvent.QStage() == MainStatus::StageEvent::ShuttingDown) {
        MainStatus::UnregisterForStageEvents(this);
        KillSDM();
    }
    return Continue;
}

bool StatTrackingCmdLine::QRunning() const {
    return bRunning;
}

const char *StatTrackingCmdLine::QExeName() const {
    return pExeName;
}

char *DmPlatformPostScript(char *apBuffer, unsigned int auiSize) {
    return apBuffer;
}

AutoDMer::AutoDMer() {
    uiCurrBufferPos = 0;
    DmStandardStuff();
}

AutoDMer::~AutoDMer() {
    EndNotification();
}

}  // namespace

namespace DBNotify {

bool QRunning() {
    return bRunning;
}

NotifyPerksOnLoad::NotifyPerksOnLoad() {}

BSContainer::ForEachResult NotifyPerksOnLoad::operator()(PerkRankData *apPerkRank) {
    PerkAdded::NotifyOfAddedPerk(pPlayer, apPerkRank->pPerk, apPerkRank->cCurrentRank);
    return BSContainer::Continue;
}

}  // namespace DBNotify
