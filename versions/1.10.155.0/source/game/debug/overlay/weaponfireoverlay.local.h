#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/projectile.h"
#include "game/debug/overlay/basicoverlay.h"

class IBSGraphWidget;
class IBSTextWidget;

class WeaponFireOverlay : public BasicOverlay, public BSTEventSink<ProjectileBeginUpdateEvent> {
public:
    enum Buttons {
        SHOW_RAYCASTS,
        SHOW_CONE_OF_FIRE,
        SHOW_AIM_CROSS,
        SHOW_LASER_SIGHTS,
        SHOW_AIM_SIGHTS,
        SHOW_PROJECTILE_MANAGER,
        SHOW_MAGNETISM,
        NUM_BUTTONS,
    };
    static void ButtonPressCallback(const IBSButtonBar::PressResult &arPressResult);
    WeaponFireOverlay();
    virtual ~WeaponFireOverlay();
    virtual BSEventNotifyControl ProcessEvent(const ProjectileBeginUpdateEvent &, BSTEventSource<ProjectileBeginUpdateEvent> *);
    void Draw();
    virtual void Update();
    static const BSFixedString NameS;
protected:
    static BasicOverlay::CInfo CreateInfo;
    IBSGraphWidget *pGraph;
    IBSButtonBar *pButtons;
    BSTArray<IBSButtonBar::ButtonDefinition> ButtonDefinitions;
    IBSTextWidget *pLargeTextWidget;
    IBSTextWidget *pUnlimitedProjectiles;
    IBSTextWidget *pLimitedProjectiles;
    IBSTextWidget *pPendingProjectiles;
    bool bShowRaycasts;
    bool bShowConeOfFire;
    bool bShowAimCross;
    bool bShowProjectileManager;
    bool bShowMagnetism;
};
