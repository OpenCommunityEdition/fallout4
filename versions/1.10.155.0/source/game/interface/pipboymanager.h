#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/pipboyradiocontroller.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsinventoryinterface.h"

class BGSLoadGameBuffer;
class BGSNote;
class BGSTerminal;
class BSTriShape;
class ButtonEvent;
class IMenu;
class InputEvent;
class IsPipboyActiveEvent;
class MouseMoveEvent;
class PipboyManager;
class TESBoundObject;
class TESObjectREFR;
class ThumbstickEvent;
struct BSAnimationGraphEvent;
template <class T> class BSTEventSource;
template <class T> class BSTPointDefaultOps;
template <class T> class NiRect;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;

class PipboyManager : public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<BSAnimationGraphEvent>,
        public BSInputEventUser {
public:
    enum PipboyScreenEffectTriggerType {
        PSETT_PIPBOY_OPEN,
        PSETT_TAB_CHANGE,
        PSETT_CATEGORY_CHANGE,
        PSETT_SMALL_TRANSITION,
        PSETT_MAP_CHANGE,
    };
    enum LOWER_REASON {
        LR_NONE,
        LR_BOOK,
        LR_PERK_GRID,
        LR_INSPECT,
    };
    PipboyManager();
    virtual ~PipboyManager();
    void PlayPipboyOpenAnim(const BSFixedString &arMenuToOpen);
    void PlayPipboyOpenTerminalAnim(BGSTerminal *apTerminalRef);
    void PlayPipboyLoadHolotapeAnim(BGSNote *apHolotape, bool abNoAnim);
    void PlayPipboyGenericOpenAnim(const BSFixedString &astrMenuToOpen, const BSFixedString &astrAnimType, bool abNoAnim);
    void OnPipboyOpenAnim();
    void OnPipboyOpenAnimFailed();
    void OnPipboyOpened();
    void StartExamineMode();
    void StopExamineMode();
    void AddMenuToPipboy(IMenu &arMenu, const NiRect<float> &aStandardVP, const NiRect<float> &aPowerArmorVP);
    void LowerPipboy(PipboyManager::LOWER_REASON aeReason);
    void RaisePipboy();
    void PlayPipboyCloseAnim(bool abNoAnim);
    void OnPipboyCloseAnim();
    void OnPipboyClosed();
    void OnPipboyCloseAnimFailed();
    Inventory3DManager &Q3DManager() { return _3DModelManager; }
    PipboyRadioController &QRadioController() { return RadioController; }
    bool QPipboyAnimating() const { return bPipboyOpening || bPipboyClosing || QPipboyLowered(); }
    bool QPipboyOpening() const { return bPipboyOpening; }
    bool QPipboyLowered() const { return eLoweringReason != 0; }
    bool QPipboyActive() const;
    bool QPipboyExamineMode() const { return bPipboyExamineMode; }
    void IgnoreOpeningAnim();
    void AutoSaveOnClose() { bAutoSaveOnClose = true; }
    void ItemAnimOnClose(TESBoundObject *apObj) { pItemAnimOnClose = apObj; }
    void ClearItemAnimOnClose() { pItemAnimOnClose = nullptr; }
    TESBoundObject *GetItemAnimOnClose() const { return pItemAnimOnClose; }
    void PlayItemAnimOnClose();
    void SetFastTravelLoc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arLoc) { FastTravelLocation = arLoc; }

    void RequestItemInspection(InventoryInterface::Handle ahItem, unsigned int aStack) {
        hInspectRequestItem = ahItem;
        InspectRequestStack = aStack;
    }

    const BSFixedString &Get3DRendererName() const;
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual void HandleEvent(const MouseMoveEvent *apEvent);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    void Update();
    void EnableRenderer(bool abEnable);
    bool GetRendererEnabled() const;
    void Revert(BGSLoadGameBuffer *);
    void TriggerScreenEffect(PipboyManager::PipboyScreenEffectTriggerType aeType);
    void TriggerLargeBurst();
    void TriggerSmallBurst();
    void TriggerShudder();
    void TriggerVHold();
    void TriggerVScan();
    void TriggerFlicker();
    void RefreshPipboyRenderSurface();
protected:
    void InitPipboy();
    void ClosedownPipboy();
    void SetInputGraphVariables();
    bool GetLoadMenuImmediate(const BSFixedString &arMenuName) const;
    bool GetAnimationsAllowed() const;
    void EnablePipboyShader();
    void DisablePipboyShader();
    void ProcessLoweringReason();
    void ProcessRaise();
    void SmoothInput();
    void UpdateCursorConstraint(bool abEnable);
    bool ShouldAnimateLowering() const;
    void StartAnimationGraphListening();
    void StopAnimationGraphListening();
    void SetPipboyActive(bool aActive);
private:
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
protected:
    static bool bPipboyZoomedIn;
    BSSoundHandle hPipboyHumSound;
    BSTPoint2<float, BSTPointDefaultOps<float> > InputVector;
    BSTPoint2<float, BSTPointDefaultOps<float> > NewInput;
    NiPointer<BSTriShape> spDebugModeGeom;
    Inventory3DManager _3DModelManager;
    BGSNote *pHolotapeToLoad;
    BGSTerminal *pTerminalToLoad;
    BSFixedString strMenuToOpen;
    BSFixedString strOpenAnimEvent;
    BSFixedString strCloseAnimEvent;
    PipboyManager::LOWER_REASON eLoweringReason;
    PipboyRadioController RadioController;
    TESBoundObject *pItemAnimOnClose;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FastTravelLocation;
    InventoryInterface::Handle hInspectRequestItem;
    unsigned int InspectRequestStack;
    bool bPipboyExamineMode;
    bool bPipboyExamineDirtyFlag;
    bool bPipboyOpening;
    bool bPipboyClosing;
    BSTValueEventSource<IsPipboyActiveEvent> bPipboyActive;
    bool bIgnoreOpeningFlag;
    bool bAutoSaveOnClose;
    bool _PipboyMenuCloseQueued;
    bool _PipboyRaising;
    bool _WasMotionBlurActive;
    bool _WasPipboyLightActive;
};
