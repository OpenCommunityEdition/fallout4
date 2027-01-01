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
template <class T, class U> class BSTArray;
namespace Scaleform { namespace GFx { class Value; }}

class HUDCompassBase : public HUDComponentBase {
public:
    HUDCompassBase(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName, const HUDModeInitParams & arInitParams);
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
    BSGFxShaderFXTarget CompassBar_mc;  // 0xf8
    BSGFxShaderFXTarget CompassBGHolder_mc;  // 0x1a8
private:
    BSGFxShaderFXTarget QuestMask_mc;  // 0x258
    BSGFxShaderFXTarget QuestMarkerHolder_mc;  // 0x308
    BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker> >, BSTArrayHeapAllocator> QuestMarkersA;  // 0x3b8
    BSGFxShaderFXTarget OtherMask_mc;  // 0x3d0
    BSGFxShaderFXTarget OtherMarkerHolder_mc;  // 0x480
    BSTArray<std::unique_ptr<HUDCompassMarker, std::default_delete<HUDCompassMarker> >, BSTArrayHeapAllocator> OtherMarkersA;  // 0x530
    BSTArray<std::unique_ptr<HUDCompassDirectionMarker, std::default_delete<HUDCompassDirectionMarker> >, BSTArrayHeapAllocator> DirectionMarkersA;  // 0x548
    float fCompassRadius;  // 0x560
    float fCompassDirection;  // 0x564
};

class HUDCompass : public HUDCompassBase {
public:
    HUDCompass(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
private:
    virtual bool CanBeVisible() const;
    virtual void SetColor();
    virtual void UpdateHUDMode(const BSTArray<HUDModeType, BSTArrayHeapAllocator> & arModesA);
    BSTValueEventSink<ShowingLongSubtitleEvent> ShowingLongSubtitle;  // 0x568
    bool TestWhetherSitWaitIsVisible;  // 0x580
};

class PowerArmorHUDCompass : public HUDCompassBase {
public:
    PowerArmorHUDCompass(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
};
