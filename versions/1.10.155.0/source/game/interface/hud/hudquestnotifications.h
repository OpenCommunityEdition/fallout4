#pragma once
#include <memory>
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"

class BSGFxShaderFXTarget;
class CanDisplayNextHUDObjective;
class HUDNotificationDisplayEvent;
class HUDObjectiveDisplayEvent;
class HUDQuestVaultBoySwfName;
class ObjectivesInWayOfXP;
class ShowingExperienceEvent;
namespace Scaleform { namespace GFx { class Value; }}

class HUDQuestVaultBoy : public HUDComponentBase {
public:
    HUDQuestVaultBoy(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
    virtual ~HUDQuestVaultBoy();
private:
    virtual void UpdateDisplayObject();
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
    bool QueueUnloadSwfAfterFadeOut;
};

class HUDObjectiveUpdates : public HUDComponentBase {
public:
    typedef BSTSmallArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, 8> ObjectiveItemFXTargetsArray;
    HUDObjectiveUpdates(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
    virtual ~HUDObjectiveUpdates();
private:
    virtual void UpdateDisplayObject();
    BSGFxObject ObjectiveDataV;
    BSGFxObject ShownObjectivesV;
    BSGFxObject ObjectiveItemPoolV;
    BSTValueEventSource<CanDisplayNextHUDObjective> CanShowNextObjective;
    BSTValueEventSource<ObjectivesInWayOfXP> BlockingXPArea;
    BSTValueEventSink<HUDObjectiveDisplayEvent> CurrentObjective;
    BSTValueEventSink<ShowingExperienceEvent> ShowingExperience;
    BSTSmallArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, 8> ObjectiveItemFXTargetsA;
    bool QueueClearObjectivesAfterFadeOut;
};

class HUDQuestUpdates : public HUDComponentBase {
public:
    HUDQuestUpdates(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
    virtual ~HUDQuestUpdates();
private:
    virtual void UpdateDisplayObject();
    BSTValueEventSink<HUDNotificationDisplayEvent> QuestUpdateDisplayData;
    BSGFxShaderFXTarget UpdateType_tf;
    BSGFxShaderFXTarget QuestName_tf;
};
