#pragma once
#include <memory>
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "bshavok/bhkcollisionquery.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/camera/vatscamera.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudevents.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/ai/actionpoints.h"
#include "shared/misc/vatseffectcontrol.h"

class BGSBodyPart;
class BSInputEnableLayer;
class BSTArrayHeapAllocator;
class ButtonEvent;
class CursorMoveEvent;
class GameSettingCollection;
class HUDPerkVaultBoySwfDisplayEvent;
class INISettingCollection;
class ImageSpaceModifierInstance;
class InputEvent;
class NiAVObject;
class ShowingVATSCritAnim;
class TESObjectREFR;
class ThumbstickEvent;
class UIMessage;
class VATSCommand;
class VatsEffectTarget;
class WeaponFiredEvent;
struct TESContainerChangedEvent;
struct UIShaderFXInfo;
template <class T> class BSTEventSource;
template <class T> class SettingT;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace Scaleform { namespace GFx { class Movie; }}
namespace VATSMenuPrivate { class ASFunctionHandler; class PartInfo; class VatsMenuObj; struct ActionInfo; struct TargetHeading; }

namespace VATSMenuPrivate {

struct PotentialVATSTarget {
    PotentialVATSTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, float afDistance);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x0
    bhkCollisionQueryResultHandle hRaycast;  // 0x8
    BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spOcclusionTarget;  // 0x10
    float fDistance;  // 0x18
    bool bVisible;  // 0x1c
};

struct MenuState {
    enum Type {
        DEFAULT,
        TRANSITION,
    };
    VATSMenuPrivate::MenuState::Type eType;  // 0x0
    VATSMenuPrivate::MenuStateIndex eTargetState;  // 0x4
    SettingT<GameSettingCollection> * pTimeMultiplier;  // 0x8
    SettingT<INISettingCollection> * pTransitionTime;  // 0x10
};

class GameState {
public:
    GameState();
    void Capture();
    void ChangeState(VATSMenuPrivate::MenuStateIndex aeNewState);
private:
    float fWorldFOV;  // 0x0
    float fActionPointRestoreMult;  // 0x4
    bool bCullFirstPerson;  // 0x8
    bool bCullBloodSplatter;  // 0x9
};

struct TargetHeading {
    TargetHeading();
    unsigned int uiTargetIndex;  // 0x0
    float fHeadingOffset;  // 0x4
};

struct DebugInfo {
    DebugInfo();
    BSTSmallArray<BSTSmallArray<unsigned int, 2>, 16> CachedOcclusionResults;  // 0x0
    BSTSmallArray<int, 16> LineLocations;  // 0x190
};

class PartInfo {
    PartInfo(const VATSMenuPrivate::PartInfo &);
public:
    PartInfo(const BGSBodyPart * apPart, const NiPointer<NiAVObject> & aspPartObj);
    ~PartInfo();
    const BGSBodyPart * QPart() const;
    const NiPointer<NiAVObject> & QPartObj() const;
    float QPercentVisible() const;
    void SetChanceToHit(float afChance);
    float QChanceToHit() const;
    void SetChanceToHitMod(float afChance);
    float QChanceToHitMod() const;
    bool QChanceUIDirty() const;
    void SetChanceUIDirty(bool abDirty);
    void SetVATSEffect(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> & aspEffect);
    const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> & QVATSEffect() const;
    const unsigned int QOcclusionResult(VatsEffectTarget::QueryIndex aeIndex) const;
    bool QRaycastSuccess() const;
    void IssueRaycast();
    void IssueOcclusionQueries();
    bool ProcessOcclusionQueries();
    void ResetOcclusionResults();
private:
    VATSMenuPrivate::PartInfo & operator=(const VATSMenuPrivate::PartInfo &);
    const BGSBodyPart * pPart;  // 0x0
    NiPointer<NiAVObject> spPartObj;  // 0x8
    BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;  // 0x10
    unsigned int OcclusionResults[2];  // 0x18
    bhkCollisionQueryResultHandle hPartRaycast;  // 0x20
    float fPercentVisible;  // 0x28
    float fChanceToHit;  // 0x2c
    float fChanceToHitMod;  // 0x30
    bool bChanceUIDirty;  // 0x34
    bool bRaycastSuccess;  // 0x35
};

struct ActionInfo {
    ActionInfo(ActionPoints::Action aeAction, float afCost, const NiPointer<TESObjectREFR> & aspTarget);
    ActionInfo(ActionPoints::Action aeAction, const NiPointer<TESObjectREFR> & aspTarget, const VATSMenuPrivate::PartInfo & arTargetPart, unsigned int auiNumRoundsToFire, unsigned int auiLoadedAmmoCount, float afCost);
    NiPointer<TESObjectREFR> spTarget;  // 0x0
    const BGSBodyPart * pPart;  // 0x8
    NiPointer<NiAVObject> spAimObj;  // 0x10
    ActionPoints::Action eAction;  // 0x18
    unsigned int uiNumRoundsToFire;  // 0x1c
    unsigned int uiLoadedAmmoCount;  // 0x20
    float fActionPointCost;  // 0x24
    float fChanceToHit;  // 0x28
    float fDamageMult;  // 0x2c
    bool bAttackSuccess;  // 0x30
    bool bCritical;  // 0x31
};

class ASFunctionHandler : public SWFToCodeFunctionHandler {
public:
    enum Functions {
        ASF_SELECT_PART,
        ASF_ON_CANCEL,
        ASF_QUEUE_ACTION,
        ASF_START_PLAYBACK,
        ASF_CYCLE_BODY_PART,
        ASF_CYCLE_TARGET,
        ASF_EXECUTE_CRITICAL,
        ASF_CANCEL_PLAYBACK,
    };
private:
    ASFunctionHandler(const VATSMenuPrivate::ASFunctionHandler & arImpl);
public:
    ASFunctionHandler(VATSMenuPrivate::VatsMenuObj & arImpl);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & arParams);
private:
    VATSMenuPrivate::ASFunctionHandler & operator=(const VATSMenuPrivate::ASFunctionHandler &);
    VATSMenuPrivate::VatsMenuObj & refVatsMenuObj;  // 0x10
};

class ThumbstickInputHandler {
public:
    ThumbstickInputHandler();
    void Process(float afXInput, float afYInput);
    const NiPoint2 & QInput();
    float QHeldTime();
    void SetInputAllowed(bool abAllowed);
private:
    NiPoint2 Input;  // 0x0
    float fHeldTimeSec;  // 0x8
    bool bInputAllowed;  // 0xc
};

class VatsMenuObj : public BSGFxShaderFXTarget, public BSInputEventUser, public BSTEventSink<WeaponFiredEvent>, public BSTEventSink<TESContainerChangedEvent> {
public:
    enum ArrayIterDirection {
        ITER_NEXT_ITEM,
        ITER_PREV_ITEM,
    };
    class FXPartInfo : public BSGFxShaderFXTarget {
    public:
        struct PartInfoInit : public BSGFxDisplayObject::DisplayObjectInit {
            PartInfoInit();
            BSFixedString pName;  // 0x110
            float fHealth;  // 0x118
            bool bOffsetPosition;  // 0x11c
        };
        FXPartInfo(BSGFxDisplayObject & arParentObject, const VATSMenuPrivate::VatsMenuObj::FXPartInfo::PartInfoInit & arPartInfoInit);
        void SetSelected(bool abSelected);
    private:
        BSGFxShaderFXTarget TintedContainer;  // 0xb0
        BSGFxShaderFXTarget TargetBracketsInstance;  // 0x160
        bool bSelected;  // 0x210
    };
    typedef BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >, 16> FXPartArray;
    typedef BSTSmallArray<VATSMenuPrivate::PartInfo, 16> PartArray;
    typedef BSTSmallArray<bool, 26> PartEnabledArray;
    typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionGroup;
    typedef BSTSmallArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, 16> ActionArray;
    VatsMenuObj(Scaleform::GFx::Movie & arMovie);
    virtual ~VatsMenuObj();
    void Update(float afTimeDelta);
    void HandleMessage(UIMessage & arMessage);
    void PreDisplay();
    bool QTransitioning() const;
    bool QTransitioningTo(VATSMenuPrivate::MenuStateIndex aeState);
    void SetMenuState(VATSMenuPrivate::MenuStateIndex aeState);
    VATSMenuPrivate::MenuStateIndex QMenuState() const;
    const Scaleform::Ptr<Scaleform::GFx::Movie> & QMovie() const;
    void SelectPart(unsigned int auiPartIndex);
    void QueueAction();
    void StartPlayback();
    void CycleBodyPart(bool aDirection);
    void CycleTarget(bool abDirection);
    void PlayCriticalEffects();
    void ExecuteCritical();
    void CancelPlayback();
    void CancelTargetSelect();
    bool QHasTargets();
    void SetWantFreeLook(bool abWantFreeLook);
    virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent &, BSTEventSource<TESContainerChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent &, BSTEventSource<WeaponFiredEvent> *);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void HandleEvent(const CursorMoveEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    void SetPartInfoVisible(bool abVisible);
private:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> & arColorFXInfosA, BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> & arBackgroundFXInfosA) const;
    void OnCritAnimationComplete(const Scaleform::GFx::FunctionHandler::Params &);
    void UpdateTargets(float afTimeDelta);
    void CollectTargets();
    void CollectTargetableParts();
    unsigned int FindNewPartSelection(VATSMenuPrivate::VatsMenuObj::ArrayIterDirection aeIterDir);
    void SelectTarget(unsigned int auiTargetIndex);
    bool GetCurrentTarget(NiPointer<TESObjectREFR> & aspTarget);
    const BGSBodyPart * GetCurrentBodyPart() const;
    bool MousePickTarget();
    void MousePickLimb(const CursorMoveEvent * apEvent);
    void UpdateState(float afTimeDelta);
    void RefreshActions(bool abAddAttack);
    void RefreshActionPointMeter();
    void UpdateOcclusionQueries(float afTimeDelta);
    void InitializeVATSPredictionCommand(VATSCommand & arCommand, const VATSMenuPrivate::ActionInfo & arAction, bool abForceHit);
    void InitializeVATSPlaybackCommand(VATSCommand & arCommand, const VATSMenuPrivate::ActionInfo & arAction);
    VATSMenuPrivate::VatsMenuObj * QThis();
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;  // 0xd0
    Scaleform::GFx::Value ASCodeObj;  // 0xd8
    VATSMenuPrivate::GameState GState;  // 0xf8
    VATSMenuPrivate::ASFunctionHandler ASHandler;  // 0x108
    VATSCamera::Camera Camera;  // 0x120
    VATSCamera::StateOutput SavedCameraState;  // 0x1e0
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;  // 0x220
    BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;  // 0x238
    BSTSmallArray<bool, 26> BodyPartTargetableA;  // 0x250
    BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >, 16> FXPartsA;  // 0x280
    BSTSmallArray<VATSMenuPrivate::PartInfo, 16> TargetBodyPartsA;  // 0x310
    BSTSmallArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, 16> QueuedActions;  // 0x6a0
    unsigned int uiHeadingTargetIndex;  // 0x1230
    unsigned int uiSelectedPartIndex;  // 0x1234
    VATSMenuPrivate::MenuStateIndex eStateIndex;  // 0x1238
    NiPointer<ImageSpaceModifierInstance> spMenuImagespace;  // 0x1240
    BSGFxShaderFXTarget ResistancesInstance;  // 0x1248
    BSGFxShaderFXTarget ResistanceBracketsInstance;  // 0x12f8
    BSGFxShaderFXTarget ApplyCriticalInstance;  // 0x13a8
    BSGFxShaderFXTarget FourLeafInstance;  // 0x1458
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;  // 0x1508
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPredictionCommand;  // 0x1510
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPrevPlaybackCommand;  // 0x1518
    VATSMenuPrivate::ThumbstickInputHandler PartSelectionInput;  // 0x1520
    VATSMenuPrivate::ThumbstickInputHandler TargetSelectionInput;  // 0x1530
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;  // 0x1540
    BSTValueEventSource<ShowingVATSCritAnim> ShowingCritAnimation;  // 0x1578
    float fTransitionDurationSec;  // 0x1590
    float fTransitionElapsedSec;  // 0x1594
    float fTransitionBeginTimeMult;  // 0x1598
    float fTransitionEndTimeMult;  // 0x159c
    float fPrevActionPoints;  // 0x15a0
    float fPrevCriticalCharge;  // 0x15a4
    unsigned int uiPrevCriticalCount;  // 0x15a8
    float fPartChanceUpdateTimer;  // 0x15ac
    float fOccQueryIssueTimer;  // 0x15b0
    float fTargetSelectTimer;  // 0x15b4
    float fUpdateTargetsTimer;  // 0x15b8
    float MeleeMaxStraightLineDist;  // 0x15bc
    float MeleeMaxValidDistance;  // 0x15c0
    float MeleeMinDistToApplyDmgBonus;  // 0x15c4
    float MeleeDmgMultAtMaxDist;  // 0x15c8
    bool bWantFreeLook;  // 0x15cc
    bool bExitInputPressed;  // 0x15cd
    bool bCameraFocusedOnPart;  // 0x15ce
    bool bMeleeAttacking;  // 0x15cf
    bool bPlayerCoverPeeking;  // 0x15d0
};

}  // namespace VATSMenuPrivate
