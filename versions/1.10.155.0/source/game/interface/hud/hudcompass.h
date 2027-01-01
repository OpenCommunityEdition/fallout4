#pragma once
#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"

class BSTArrayHeapAllocator;
class HUDCompassDirectionMarker;
class HUDCompassMarker;
class HUDModeType;
class ShowingLongSubtitleEvent;
struct HUDModeInitParams;
namespace Scaleform { namespace GFx { class Value; }}

class HUDCompassBase : public HUDComponentBase {
public:
    HUDCompassBase(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName, const HUDModeInitParams &arInitParams);
protected:
    virtual void UpdateDisplayObject();
    virtual void SetColor();
private:
    void ProcessCompassMarkerFunctor();
    void UpdateCompassDirection();
    static const unsigned int NumDirectionMarkers_SC;
    static const float CompassViewAngle_SC;
    static const float CompassBarLineWidth_SC;
protected:
    BSGFxShaderFXTarget CompassBar_mc;
    BSGFxShaderFXTarget CompassBGHolder_mc;
private:
    BSGFxShaderFXTarget QuestMask_mc;
    BSGFxShaderFXTarget QuestMarkerHolder_mc;
    BSTArray<std::unique_ptr<HUDCompassMarker> > QuestMarkersA;
    BSGFxShaderFXTarget OtherMask_mc;
    BSGFxShaderFXTarget OtherMarkerHolder_mc;
    BSTArray<std::unique_ptr<HUDCompassMarker> > OtherMarkersA;
    BSTArray<std::unique_ptr<HUDCompassDirectionMarker> > DirectionMarkersA;
    float fCompassRadius;
    float fCompassDirection;
};

class HUDCompass : public HUDCompassBase {
public:
    HUDCompass(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
private:
    virtual bool CanBeVisible() const;
    virtual void SetColor();
    virtual void UpdateHUDMode(const BSTArray<HUDModeType> &arModesA);
    BSTValueEventSink<ShowingLongSubtitleEvent> ShowingLongSubtitle;
    bool TestWhetherSitWaitIsVisible;
};

class PowerArmorHUDCompass : public HUDCompassBase {
public:
    PowerArmorHUDCompass(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
};
