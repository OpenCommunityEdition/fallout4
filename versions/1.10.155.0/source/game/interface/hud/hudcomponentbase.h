#pragma once
#include "bscore/bstarray.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudmodes.h"

class BSTArrayHeapAllocator;
class HUDDataBase;
class HUDModeType;
struct HUDModeInitParams;
namespace Scaleform { namespace GFx { class Value; }}

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    enum FADE_STATE {
        FS_IN,
        FS_OUT,
        FS_FADING_IN,
        FS_FADING_OUT,
    };
    virtual bool ProcessHUDMessage(const HUDDataBase &) { return false; }
    virtual void Reinitialize() {}
    virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode(const BSTArray<HUDModeType> &arModesA);
    virtual void SetColor();
protected:
    virtual bool CanBeVisible() const;
    virtual bool IsValidHUDMode() const;
public:
    HUDComponentBase(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName, const HUDModeInitParams &arInitParams);
    void SetValidHUDModes(const HUDModeInitParams &);
    void EnableWidgetDisplay();
    void DisableWidgetDisplay();
    void EnableWidgetDisplayMS(unsigned int arMilliSecondsToDelayUntilFadeOut);
    void SetWidgetDisplayEnabled(bool aEnabled);
    bool IsWidgetDisplayEnabled() const;
    void OnRegisterFlashElements();
    bool QAreFlashElementsRegistered() const;
#ifdef BETAVERSION
    const char *QPerfStringLiteral() const { return pPerfStringLiteral; }
#endif
protected:
    float QFadePerSecond() const { return fFadePerSecond; }
    void SetFadePerSecond(float afFadePerSecond) { fFadePerSecond = afFadePerSecond; }
    void SetFadeDurationMS(unsigned int aDurationMS) { fFadePerSecond = 100000.0f / aDurationMS; }
    HUDComponentBase::FADE_STATE QFadeState() const { return eFadeState; }
    void SetDisplayWarningColor(bool aDisplayWarningColor);
    bool QDisplayWarningColor() const { return DisplayWarningColor; }
private:
    CountdownTimer FadeOutTimer;
    HUDModes ValidHUDModes;
    float fFadePerSecond;
    HUDComponentBase::FADE_STATE eFadeState;
    bool bFlashElementsRegistered;
    bool bWidgetDisplayEnabled;
    bool DisplayWarningColor;
#ifdef BETAVERSION
    const char *pPerfStringLiteral;
#endif
};
