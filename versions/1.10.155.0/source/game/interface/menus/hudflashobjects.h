#pragma once
#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudtypes.h"
#include "scaleform/gfx/gfx_player.h"

class BSTArrayHeapAllocator;
class ConditionBoyEvent;
class HUDDataBase;
class HUDDirectionalHitIndicatorDataArray;
class HUDExplosiveIndicatorDataArray;
namespace Scaleform { namespace GFx { class Value; }}

class FlashHitIndicator : public HUDComponentBase {
public:
    FlashHitIndicator(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
private:
    virtual bool ProcessHUDMessage(const HUDDataBase & arData);
    void ShowHitIndicator();
    void onAnimationComplete(const Scaleform::GFx::FunctionHandler::Params &);
};

class FlashStealth : public HUDComponentBase {
public:
    FlashStealth(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
protected:
    void SetStealthMeterValues(const char * apSneakText, float afPercent, bool abForceValue, bool abInWarningMode);
};

class FlashLocationText : public HUDComponentBase {
public:
    FlashLocationText(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
protected:
    virtual void UpdateDisplayObject();
    void ShowLocationText(const char * apLocationText);
    ManualCountdownTimer LocationTextDisplayTimer;  // 0xf8
    BSFixedString MostRecentLocationText;  // 0x108
};

class FlashVaultBoyCondition : public HUDComponentBase {
public:
    FlashVaultBoyCondition(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
private:
    virtual void UpdateDisplayObject();
    BSGFxDisplayObject ConditionBoy_mc;  // 0xf8
    BSTValueEventSink<ConditionBoyEvent> ConditionBoy;  // 0x148
};

class FlashExplosiveIndicators : public HUDComponentBase {
public:
    class SingleExplosiveIndicator : public BSGFxShaderFXTarget {
    public:
        SingleExplosiveIndicator(BSGFxDisplayObject & arParentObject, const BSGFxDisplayObject::DisplayObjectInit & arObjectInit);
        void OnExplosiveIndicatorActive(ExplosiveIndicatorType aType, float afTheta);
        void OnExplosiveIndicatorInactive();
    private:
        BSGFxDisplayObject GrenadeIcon_mc;  // 0xb0
        BSGFxDisplayObject CarIcon_mc;  // 0x100
        BSGFxDisplayObject MineIcon_mc;  // 0x150
        BSGFxDisplayObject Arrow_mc;  // 0x1a0
    };
    FlashExplosiveIndicators(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
protected:
    void ProcessActiveExplosives(const HUDExplosiveIndicatorDataArray & arActiveExplosives);
private:
    BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator, std::default_delete<FlashExplosiveIndicators::SingleExplosiveIndicator> >, BSTArrayHeapAllocator> ExplosiveIndicatorsA;  // 0xf8
};

class FlashDirectionalHitIndicators : public HUDComponentBase {
public:
    class SingleDirectionalHitIndicator : public BSGFxShaderFXTarget {
    public:
        SingleDirectionalHitIndicator(BSGFxDisplayObject & arParentObject, const BSGFxDisplayObject::DisplayObjectInit & arObjectInit);
        void OnDirectionalHitIndicatorActive(float afTheta, bool aIsNew);
        void OnDirectionalHitIndicatorInactive();
    private:
        BSGFxDisplayObject Arc_mc;  // 0xb0
    };
    FlashDirectionalHitIndicators(const Scaleform::GFx::Value & arFlashObject, const char * apMemberName);
protected:
    void ProcessActiveDirectionalHits(const HUDDirectionalHitIndicatorDataArray & arActiveDirectionalHits);
private:
    BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator, std::default_delete<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator> >, BSTArrayHeapAllocator> DirectionalHitIndicatorsA;  // 0xf8
};
