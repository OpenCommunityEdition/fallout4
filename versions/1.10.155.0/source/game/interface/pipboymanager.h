#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstevent.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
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

class PipboyManager : public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<BSAnimationGraphEvent>, public BSInputEventUser {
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
    void PlayPipboyOpenAnim(const BSFixedString & arMenuToOpen);
    void PlayPipboyOpenTerminalAnim(BGSTerminal * apTerminalRef);
    void PlayPipboyLoadHolotapeAnim(BGSNote * apHolotape, bool abNoAnim);
    void PlayPipboyGenericOpenAnim(const BSFixedString & astrMenuToOpen, const BSFixedString & astrAnimType, bool abNoAnim);
    void OnPipboyOpenAnim();
    void OnPipboyOpenAnimFailed();
    void OnPipboyOpened();
    void StartExamineMode();
    void StopExamineMode();
    void AddMenuToPipboy(IMenu & arMenu, const NiRect<float> & aStandardVP, const NiRect<float> & aPowerArmorVP);
    void LowerPipboy(PipboyManager::LOWER_REASON aeReason);
    void RaisePipboy();
    void PlayPipboyCloseAnim(bool abNoAnim);
    void OnPipboyCloseAnim();
    void OnPipboyClosed();
    void OnPipboyCloseAnimFailed();
    Inventory3DManager & Q3DManager();
    PipboyRadioController & QRadioController();
    bool QPipboyAnimating() const;
    bool QPipboyOpening() const;
    bool QPipboyLowered() const;
    bool QPipboyActive() const;
    bool QPipboyExamineMode() const;
    void IgnoreOpeningAnim();
    void AutoSaveOnClose();
    void ItemAnimOnClose(TESBoundObject * apObj);
    void ClearItemAnimOnClose();
    TESBoundObject * GetItemAnimOnClose() const;
    void PlayItemAnimOnClose();
    void SetFastTravelLoc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & arLoc);
    void RequestItemInspection(InventoryInterface::Handle ahItem, unsigned int aStack);
    const BSFixedString & Get3DRendererName() const;
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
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
    bool GetLoadMenuImmediate(const BSFixedString & arMenuName) const;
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
    BSSoundHandle hPipboyHumSound;  // 0x1c
    BSTPoint2<float, BSTPointDefaultOps<float> > InputVector;  // 0x24
    BSTPoint2<float, BSTPointDefaultOps<float> > NewInput;  // 0x2c
    NiPointer<BSTriShape> spDebugModeGeom;  // 0x38
    Inventory3DManager _3DModelManager;  // 0x40
    BGSNote * pHolotapeToLoad;  // 0x180
    BGSTerminal * pTerminalToLoad;  // 0x188
    BSFixedString strMenuToOpen;  // 0x190
    BSFixedString strOpenAnimEvent;  // 0x198
    BSFixedString strCloseAnimEvent;  // 0x1a0
    PipboyManager::LOWER_REASON eLoweringReason;  // 0x1a8
    PipboyRadioController RadioController;  // 0x1ac
    TESBoundObject * pItemAnimOnClose;  // 0x1b0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FastTravelLocation;  // 0x1b8
    InventoryInterface::Handle hInspectRequestItem;  // 0x1bc
    unsigned int InspectRequestStack;  // 0x1c0
    bool bPipboyExamineMode;  // 0x1c4
    bool bPipboyExamineDirtyFlag;  // 0x1c5
    bool bPipboyOpening;  // 0x1c6
    bool bPipboyClosing;  // 0x1c7
    BSTValueEventSource<IsPipboyActiveEvent> bPipboyActive;  // 0x1c8
    bool bIgnoreOpeningFlag;  // 0x1e0
    bool bAutoSaveOnClose;  // 0x1e1
    bool _PipboyMenuCloseQueued;  // 0x1e2
    bool _PipboyRaising;  // 0x1e3
    bool _WasMotionBlurActive;  // 0x1e4
    bool _WasPipboyLightActive;  // 0x1e5
};
