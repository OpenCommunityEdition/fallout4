#include "bscore/bstevent.h"
#include "game/misc/mainstatus.h"
#include "shared/magic/effectarchetype.local.h"

namespace MainStatus { void RegisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace MainStatus { void UnregisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace EffectArchetypes { void InitArchetypeActorValuePointers(); }

namespace EffectArchetypes {

MainStatusHandler::MainStatusHandler() {
    MainStatus::RegisterForStageEvents(this);
}

MainStatusHandler::~MainStatusHandler() {
    MainStatus::UnregisterForStageEvents(this);
}

BSEventNotifyControl MainStatusHandler::ProcessEvent(const MainStatus::StageEvent &arEvt, BSTEventSource<MainStatus::StageEvent> *apSrc) {
    if (arEvt.QStage() == MainStatus::StageEvent::InitialLoadPreFormInit)
        InitArchetypeActorValuePointers();
    return Continue;
}

}  // namespace EffectArchetypes
