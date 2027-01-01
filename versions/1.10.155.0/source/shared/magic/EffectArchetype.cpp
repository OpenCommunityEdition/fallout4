#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "game/misc/mainstatus.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectarchetype.local.h"

namespace EffectArchetypes { extern EffectArchetypes::ArchetypeDef Archetypes[50]; }
namespace MainStatus { void RegisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace MainStatus { void UnregisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace EffectArchetypes { void InitArchetypeActorValuePointers(); }

namespace EffectArchetypes {

void InitArchetypeActorValuePointers() {
    Archetypes[6].pFixedActorValue = &ActorValue::QAGGRESSION();
    Archetypes[7].pFixedActorValue = &ActorValue::QCONFIDENCE();
    Archetypes[8].pFixedActorValue = &ActorValue::QAGGRESSION();
    Archetypes[11].pFixedActorValue = &ActorValue::QINVISIBILITY();
    Archetypes[14].pFixedActorValue = &ActorValue::QNIGHT_EYE_BONUS();
    Archetypes[21].pFixedActorValue = &ActorValue::QPARALYSIS();
    Archetypes[24].pFixedActorValue = &ActorValue::QCONFIDENCE();
    Archetypes[31].pFixedActorValue = &ActorValue::QHEALTH();
    Archetypes[38].pFixedActorValue = &ActorValue::QCONFIDENCE();
    Archetypes[39].pFixedActorValue = &ActorValue::QWEAPON_SPEED_MULT();
    Archetypes[42].pFixedActorValue = &ActorValue::QCONFIDENCE();
    Archetypes[49].pFixedActorValue = &ActorValue::QINVISIBILITY();
}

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

EffectArchetypes::MainStatusHandler StatusHandler;

void GetEffectSettingFlags(ArchetypeID aeID, unsigned int &aruiOverride, unsigned int &aruiDisable) {
    aruiOverride = Archetypes[aeID].uiOverrideEffectSettingFlags;
    aruiDisable = Archetypes[aeID].uiDisableEffectSettingFlags;
}

const char *GetArchetypeName(ArchetypeID aeID) {
    return Archetypes[aeID].pcName;
}

const ActorValueInfo *GetFixedActorValue(ArchetypeID aeID) {
    return Archetypes[aeID].pFixedActorValue;
}

ENUM_FORM_ID GetAssociatedFormType(ArchetypeID aeID) {
    return Archetypes[aeID].eAssociatedForm;
}

}  // namespace EffectArchetypes
