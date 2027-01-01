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
    HUDRadiationMeter(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
private:
    virtual void UpdateDisplayObject();
    void UpdateRadsCounter();
    void OnDamagedByRadiation(float aRadsMagnitude);
    void SetRadsNumber(const BSStaticStringT<16> & nextRadsText);
    void BeginRadiationWarning();
    void OnRadWarningExpired();
    static const unsigned __int64 uiMaxRADSTextLength;
    BSGFxShaderFXTarget RadsNumber_tf;  // 0xf8
    BSGFxShaderFXTarget RADS_tf;  // 0x1a8
    BSGFxShaderFXTarget RadsIcon_mc;  // 0x258
    BSStaticStringT<16> CurrentRadsText;  // 0x308
    BSTValueEventSink<CurrentRadsDisplayMagnitude> RadsCount;  // 0x328
    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;  // 0x348
};
