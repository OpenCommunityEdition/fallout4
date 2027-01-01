#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudactorvaluemeterbase.h"
#include "game/interface/hud/hudevents.h"

class ActorValueInfo;
class HUDDataBase;
class ShowingWideSubtitleEvent;
struct MeleeAttackJustReleasedEvent;
template <class T> class BSTEventSource;
namespace Scaleform { namespace GFx { class Value; }}

class HUDActionPointMeter : public HUDActorValueMeterBase, public BSTEventSink<MeleeAttackJustReleasedEvent> {
public:
    HUDActionPointMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
    virtual ~HUDActionPointMeter();
private:
    virtual void UpdateDisplayObject();
    virtual bool CanBeVisible() const;
    virtual bool ProcessHUDMessage(const HUDDataBase &arHUDDataBase);
    virtual void SetColor();
    virtual const ActorValueInfo *GetValueInfo() const;
    virtual bool CanPlaySoundEffects() const;
    virtual void OnBeginFlashingMeter();
    virtual void SetPercent(bool abForce);
    virtual BSEventNotifyControl ProcessEvent(const MeleeAttackJustReleasedEvent &, BSTEventSource<MeleeAttackJustReleasedEvent> *);
    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;
    BSGFxShaderFXTarget ActionPointSegments_mc;
    bool SuppressLowAPSoundEffect;
};
