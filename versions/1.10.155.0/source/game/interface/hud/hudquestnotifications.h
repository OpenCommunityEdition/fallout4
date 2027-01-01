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
    HUDQuestVaultBoy(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
    virtual ~HUDQuestVaultBoy();
private:
    virtual void UpdateDisplayObject();
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;  // 0xf8
    bool QueueUnloadSwfAfterFadeOut;  // 0x120
};

class HUDObjectiveUpdates : public HUDComponentBase {
public:
    typedef BSTSmallArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, 8> ObjectiveItemFXTargetsArray;
    HUDObjectiveUpdates(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
    virtual ~HUDObjectiveUpdates();
private:
    virtual void UpdateDisplayObject();
    BSGFxObject ObjectiveDataV;  // 0xf8
    BSGFxObject ShownObjectivesV;  // 0x130
    BSGFxObject ObjectiveItemPoolV;  // 0x168
    BSTValueEventSource<CanDisplayNextHUDObjective> CanShowNextObjective;  // 0x1a0
    BSTValueEventSource<ObjectivesInWayOfXP> BlockingXPArea;  // 0x1b8
    BSTValueEventSink<HUDObjectiveDisplayEvent> CurrentObjective;  // 0x1d0
    BSTValueEventSink<ShowingExperienceEvent> ShowingExperience;  // 0x200
    BSTSmallArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, 8> ObjectiveItemFXTargetsA;  // 0x218
    bool QueueClearObjectivesAfterFadeOut;  // 0x268
};

class HUDQuestUpdates : public HUDComponentBase {
public:
    HUDQuestUpdates(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
    virtual ~HUDQuestUpdates();
private:
    virtual void UpdateDisplayObject();
    BSTValueEventSink<HUDNotificationDisplayEvent> QuestUpdateDisplayData;  // 0xf8
    BSGFxShaderFXTarget UpdateType_tf;  // 0x128
    BSGFxShaderFXTarget QuestName_tf;  // 0x1d8
};
