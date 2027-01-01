#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bstevent.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/bgsfootstepmanager.h"
#include "game/misc/mainstatus.h"

namespace MainStatus { void RegisterForStageEvents(BSTEventSink<MainStatus::StageEvent> *apSink); }
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace { void InitCachedFormData(); }
namespace { extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> ValidFootstepTags; }
namespace { extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> ValidMidairTags; }

BGSFootstepManager::BGSFootstepManager() {
    MainStatus::RegisterForStageEvents(this);
}

BSEventNotifyControl BGSFootstepManager::ProcessEvent(const MainStatus::StageEvent &arEvent,
                                                      BSTEventSource<MainStatus::StageEvent> *apSource) {
    AutoMemContext memContext(MC_AUDIO_SYSTEM, true, __FILE__, __LINE__);
    if (arEvent.QStage() == MainStatus::StageEvent::InitialLoad)
        InitCachedFormData();
    return Continue;
}

bool BGSFootstepManager::IsFootstepEvent(const BSAnimationGraphEvent &arEvtC) const {
    return ValidFootstepTags.GetIsElement(arEvtC.TagC);
}

bool BGSFootstepManager::IsValidMidairFootstep(const BSFixedString &arTag) const {
    return ValidMidairTags.GetIsElement(arTag);
}
