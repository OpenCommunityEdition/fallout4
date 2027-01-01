#pragma once
#include <memory>
#include "bscore/bscoremessage.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudradiationmodel.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/hudflashobjects.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class DirectionalHitIndicatorResultEvent;
class ExplosiveIndicatorResultEvent;
class HUDComponentBase;
class HUDData;
class HUDDataBase;
class HUDModeType;
class NiAVObject;
class NiNode;
class PipboyLightEvent;
class PlayerAmmoCountEvent;
class PlayerWeaponReloadEvent;
class PowerArmorGeometry;
class PowerArmorHUDMenu;
class TESImageSpaceModifier;
class UIMessage;
class UserEventEnabledEvent;
struct BSTObjectArenaHeapAlloc;
struct CurrentRadiationSourceCount;
struct CurrentRadsDisplayMagnitude;
struct CurrentRadsPercentOfLethal;
struct HUDModeEvent;
struct PowerArmorLightData;
struct RequestHUDModesEvent;
struct ThrottleMessageData;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace ExitPowerArmor { struct Event; }
namespace Interface3D { class Renderer; }
namespace PreloadPowerArmor { struct Event; }
namespace Scaleform { namespace GFx { class Value; }}

struct RequestHUDModesEvent {
    RequestHUDModesEvent(PowerArmorHUDMenu &arMenu) : pMenu(&arMenu) {}
    PowerArmorHUDMenu *pMenu;
};

extern char g_pHUDMenuNameA[];

class HUDMenu : public GameMenuBase, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<RequestHUDModesEvent> {
public:
    enum ShowMenuState {
        SMS_CONSTRUCTED,
        SMS_SHOWN,
        SMS_HIDDEN,
        SMS_RESHOW_ON_DESTRUCTOR,
    };
    typedef BSTSmallArray<std::unique_ptr<HUDComponentBase>, 32> HUDObjectsArray;
    HUDMenu(const UIMessage &);
    virtual ~HUDMenu();
private:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    void UpdateHUD();

    template <class HUDObject>
    void AddHUDObject(const char *apMemberName) {
        Scaleform::GFx::Value &rHolder = mustDeref(pFilterHolder).AsGFxValue();
        HUDObjectsA.Add(std::unique_ptr<HUDComponentBase>(new HUDObject(rHolder, apMemberName)));
        ShaderFXObjectsA.Add(HUDObjectsA.GetLast().get());
    }

    bool OnHUDMessage(const HUDData &arHUDData);
    void OnHUDMessage_SetMode(const HUDData &arHUDData);
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent &, BSTEventSource<UserEventEnabledEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const RequestHUDModesEvent &, BSTEventSource<RequestHUDModesEvent> *);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    void InitializeHUD();
    void UpdateHUDOpacity();
    bool CheckHudMode(const HUDModeType &arMode);
    void OnHUDModeChanged();
    void SetHUDColor();
    BSTSmallArray<std::unique_ptr<HUDComponentBase>, 32> HUDObjectsA;
    BSTArray<HUDModeType> HUDModesA;
    HUDMenu::ShowMenuState eHUDShowMenuState;
};

extern char g_pPowerArmorHUDMenuNameA[];

class PowerArmorHUDMenu : public GameMenuBase, public BSTEventSink<HUDModeEvent> {
public:
    PowerArmorHUDMenu(const UIMessage &);
    virtual ~PowerArmorHUDMenu();
    void UpdateHUDMode(const BSTArray<HUDModeType> &arHUDModesA);
private:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);
    std::unique_ptr<HUDComponentBase> spPowerArmorCompass;
};

namespace PreloadPowerArmor {

struct Event {
    Event(const PreloadPowerArmor::Event &);
    Event() {}
    PreloadPowerArmor::Event &operator=(const PreloadPowerArmor::Event &);
};

}  // namespace PreloadPowerArmor

namespace ExitPowerArmor {

struct Event {
    Event(const ExitPowerArmor::Event &);
    Event() {}
    ExitPowerArmor::Event &operator=(const ExitPowerArmor::Event &);
};

}  // namespace ExitPowerArmor

class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted,
        public BSTSingletonSDM<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<PreloadPowerArmor::Event>,
        public BSTEventSink<ExitPowerArmor::Event> {
public:
    PowerArmorGeometry();
    virtual ~PowerArmorGeometry();
    void UpdateHUDMode(const BSTArray<HUDModeType> &arModesA);
    void UpdatePowerArmorHUD();
    bool GetPowerArmorShouldBeVisible() const;
    void ShowPipboyPAGeometry();
    void HidePipboyPAGeometry();
    NiPointer<NiNode> &GetPipboyPAGeometry();
    virtual BSEventNotifyControl ProcessEvent(const ExitPowerArmor::Event &, BSTEventSource<ExitPowerArmor::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const PreloadPowerArmor::Event &, BSTEventSource<PreloadPowerArmor::Event> *);
private:
    void InitModels();
    void UpdateRadsMeter();
    void HidePowerArmorGeometry();
    virtual void BackgroundTaskFinishedLoading();
    void Update(float aDeltaTime);
    bool IsFinishedLoading() const;
    void ClearLineLoadingTask();
    void SetSpotLightIndicator(bool abOn);
    void InitializePAHUDGeom();
    void UpdateAmmoCount();
    void AttachGeometryToNode(Interface3D::Renderer &);
    void SetLight(bool aOn);
    Interface3D::Renderer *GetRenderer(const BSFixedString &astrName);
    void RequestPowerArmorGeometry();
    void UpdateHUDRain();
    BSTValueEventSink<PipboyLightEvent> PipboySpotLightEvent;
    BSTValueEventSink<PlayerAmmoCountEvent> NextAmmoCount;
    BSTValueEventSink<PlayerWeaponReloadEvent> PlayerReloaded;
    BSTValueEventSink<CurrentRadsDisplayMagnitude> RadsCount;
    BSTValueEventSink<CurrentRadsPercentOfLethal> RadsPercentOfLethal;
    BSTValueEventSink<CurrentRadiationSourceCount> RadiationSourceCount;
    TESImageSpaceModifier *pPAPipboyEffect;
    NiPointer<NiNode> spPADashDials;
    NiPointer<NiNode> spPipboyPAGlass;
    NiAVObject *pPADashLightSpot;
    NiAVObject *pPADashLightScope;
    NiAVObject *pPADashLightAux;
    NiAVObject *pPADash;
    NiAVObject *pPlane;
    NiAVObject *pCompass;
    BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > > Queued3D;
    HUDModes ValidHUDModes;
    float fRadiationSmoother;
    NiPointer<NiNode> spdbHUDRain;
    bool bHudRain;
    bool bPrevShouldBeVisible;
    bool bPowerArmorEmergencyLightOn;
    bool bQueueInit;
    bool bPrevIsFirstPerson;
    bool bAmmoDirty;
    bool bInitialized;
};

class HUDPowerArmorLowBatterWarningText : public HUDComponentBase, public BSTEventSink<PowerArmorLightData> {
public:
    HUDPowerArmorLowBatterWarningText(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);
    virtual ~HUDPowerArmorLowBatterWarningText();
protected:
    virtual void UpdateDisplayObject();
    virtual BSEventNotifyControl ProcessEvent(const PowerArmorLightData &, BSTEventSource<PowerArmorLightData> *);
    BSGFxDisplayObject WarningText_mc;
    bool bShown;
};

class HUDStealthMeter : public FlashStealth {
public:
    HUDStealthMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
        : FlashStealth(arFlashObject, apMemberName), LastTextCRC(0) {}

private:
    virtual bool ProcessHUDMessage(const HUDDataBase &arHUDDataBase);
    unsigned int LastTextCRC;
};

class HUDLocationText : public FlashLocationText {
public:
    typedef BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> MessageThrottleArena;

    HUDLocationText(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
        : FlashLocationText(arFlashObject, apMemberName) {}

private:
    virtual void UpdateDisplayObject();
    virtual bool ProcessHUDMessage(const HUDDataBase &arHUDDataBase);
    bool IsThrottled(const BSFixedString &arLocationText) const;
    static const unsigned int ThrottleArrayBaseSizeSC;
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
};

class ExplosiveIndicators : public FlashExplosiveIndicators {
public:
    ExplosiveIndicators(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
        : FlashExplosiveIndicators(arFlashObject, apMemberName) {}

private:
    virtual void UpdateDisplayObject();
    BSTValueEventSink<ExplosiveIndicatorResultEvent> CurrentExplosiveIndicatorResultEvent;
};

class DirectionalHitIndicators : public FlashDirectionalHitIndicators {
public:
    DirectionalHitIndicators(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
        : FlashDirectionalHitIndicators(arFlashObject, apMemberName) {}

private:
    virtual void UpdateDisplayObject();
    BSTValueEventSink<DirectionalHitIndicatorResultEvent> CurrentDirectionalHitIndicatorResultEvent;
};

class HUDFlashLightWidget : public HUDComponentBase {
public:

    HUDFlashLightWidget(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
        : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QFlashLightWidgetModesA()) {}

private:
    virtual void UpdateDisplayObject();
    BSTValueEventSink<PipboyLightEvent> ShowPipboyLightIndicator;
};

#ifdef BETAVERSION
class HUDDebugWidget : public HUDComponentBase {
public:
    HUDDebugWidget(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName);

private:
    virtual bool CanBeVisible() const;
};
#endif
