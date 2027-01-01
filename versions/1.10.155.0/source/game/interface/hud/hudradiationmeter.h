#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudradiationmodel.h"

class ShowingWideSubtitleEvent;
struct CurrentRadsDisplayMagnitude;
namespace Scaleform { namespace GFx { class Value; }}

class HUDRadiationMeter : public HUDComponentBase {
public:
    typedef BSStaticStringT<16> RadsCountString;
    HUDRadiationMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
private:
    virtual void UpdateDisplayObject();
    void UpdateRadsCounter();
    void OnDamagedByRadiation(float aRadsMagnitude);
    void SetRadsNumber(const BSStaticStringT<16> &nextRadsText);
    void BeginRadiationWarning();
    void OnRadWarningExpired();
    static const unsigned __int64 uiMaxRADSTextLength;
    BSGFxShaderFXTarget RadsNumber_tf;
    BSGFxShaderFXTarget RADS_tf;
    BSGFxShaderFXTarget RadsIcon_mc;
    BSStaticStringT<16> CurrentRadsText;
    BSTValueEventSink<CurrentRadsDisplayMagnitude> RadsCount;
    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;
};
