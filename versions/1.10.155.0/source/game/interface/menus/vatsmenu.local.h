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
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    bhkCollisionQueryResultHandle hRaycast;
    BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spOcclusionTarget;
    float fDistance;
    bool bVisible;
};

struct MenuState {
    enum Type {
        DEFAULT,
        TRANSITION,
    };
    VATSMenuPrivate::MenuState::Type eType;
    VATSMenuPrivate::MenuStateIndex eTargetState;
    SettingT<GameSettingCollection> *pTimeMultiplier;
    SettingT<INISettingCollection> *pTransitionTime;
};

class GameState {
public:
    GameState();
    void Capture();
    void ChangeState(VATSMenuPrivate::MenuStateIndex aeNewState);
private:
    float fWorldFOV;
    float fActionPointRestoreMult;
    bool bCullFirstPerson;
    bool bCullBloodSplatter;
};

struct TargetHeading {
    TargetHeading();
    unsigned int uiTargetIndex;
    float fHeadingOffset;
};

struct DebugInfo {
    DebugInfo();
    BSTSmallArray<BSTSmallArray<unsigned int, 2>, 16> CachedOcclusionResults;
    BSTSmallArray<int, 16> LineLocations;
};

class PartInfo {
    PartInfo(const VATSMenuPrivate::PartInfo &);
public:
    PartInfo(const BGSBodyPart *apPart, const NiPointer<NiAVObject> &aspPartObj);
    ~PartInfo();
    const BGSBodyPart *QPart() const;
    const NiPointer<NiAVObject> &QPartObj() const;
    float QPercentVisible() const;
    void SetChanceToHit(float afChance);
    float QChanceToHit() const;
    void SetChanceToHitMod(float afChance);
    float QChanceToHitMod() const;
    bool QChanceUIDirty() const;
    void SetChanceUIDirty(bool abDirty);
    void SetVATSEffect(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> &aspEffect);
    const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> &QVATSEffect() const;
    const unsigned int QOcclusionResult(VatsEffectTarget::QueryIndex aeIndex) const;
    bool QRaycastSuccess() const;
    void IssueRaycast();
    void IssueOcclusionQueries();
    bool ProcessOcclusionQueries();
    void ResetOcclusionResults();
private:
    VATSMenuPrivate::PartInfo & operator=(const VATSMenuPrivate::PartInfo &);
    const BGSBodyPart *pPart;
    NiPointer<NiAVObject> spPartObj;
    BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
    unsigned int OcclusionResults[2];
    bhkCollisionQueryResultHandle hPartRaycast;
    float fPercentVisible;
    float fChanceToHit;
    float fChanceToHitMod;
    bool bChanceUIDirty;
    bool bRaycastSuccess;
};

struct ActionInfo {
    ActionInfo(ActionPoints::Action aeAction, float afCost, const NiPointer<TESObjectREFR> &aspTarget);
    ActionInfo(ActionPoints::Action aeAction, const NiPointer<TESObjectREFR> &aspTarget, const VATSMenuPrivate::PartInfo &arTargetPart,
               unsigned int auiNumRoundsToFire, unsigned int auiLoadedAmmoCount, float afCost);
    NiPointer<TESObjectREFR> spTarget;
    const BGSBodyPart *pPart;
    NiPointer<NiAVObject> spAimObj;
    ActionPoints::Action eAction;
    unsigned int uiNumRoundsToFire;
    unsigned int uiLoadedAmmoCount;
    float fActionPointCost;
    float fChanceToHit;
    float fDamageMult;
    bool bAttackSuccess;
    bool bCritical;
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
    ASFunctionHandler(const VATSMenuPrivate::ASFunctionHandler &arImpl);
public:
    ASFunctionHandler(VATSMenuPrivate::VatsMenuObj &arImpl);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &arParams);
private:
    VATSMenuPrivate::ASFunctionHandler & operator=(const VATSMenuPrivate::ASFunctionHandler &);
    VATSMenuPrivate::VatsMenuObj &refVatsMenuObj;
};

class ThumbstickInputHandler {
public:
    ThumbstickInputHandler();
    void Process(float afXInput, float afYInput);
    const NiPoint2 &QInput();
    float QHeldTime();
    void SetInputAllowed(bool abAllowed);
private:
    NiPoint2 Input;
    float fHeldTimeSec;
    bool bInputAllowed;
};

class VatsMenuObj : public BSGFxShaderFXTarget, public BSInputEventUser, public BSTEventSink<WeaponFiredEvent>,
        public BSTEventSink<TESContainerChangedEvent> {
public:
    enum ArrayIterDirection {
        ITER_NEXT_ITEM,
        ITER_PREV_ITEM,
    };
    class FXPartInfo : public BSGFxShaderFXTarget {
    public:
        struct PartInfoInit : public BSGFxDisplayObject::DisplayObjectInit {
            PartInfoInit();
            BSFixedString pName;
            float fHealth;
            bool bOffsetPosition;
        };
        FXPartInfo(BSGFxDisplayObject &arParentObject, const VATSMenuPrivate::VatsMenuObj::FXPartInfo::PartInfoInit &arPartInfoInit);
        void SetSelected(bool abSelected);
    private:
        BSGFxShaderFXTarget TintedContainer;
        BSGFxShaderFXTarget TargetBracketsInstance;
        bool bSelected;
    };
    typedef BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >, 16> FXPartArray;
    typedef BSTSmallArray<VATSMenuPrivate::PartInfo, 16> PartArray;
    typedef BSTSmallArray<bool, 26> PartEnabledArray;
    typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionGroup;
    typedef BSTSmallArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, 16> ActionArray;
    VatsMenuObj(Scaleform::GFx::Movie &arMovie);
    virtual ~VatsMenuObj();
    void Update(float afTimeDelta);
    void HandleMessage(UIMessage &arMessage);
    void PreDisplay();
    bool QTransitioning() const;
    bool QTransitioningTo(VATSMenuPrivate::MenuStateIndex aeState);
    void SetMenuState(VATSMenuPrivate::MenuStateIndex aeState);
    VATSMenuPrivate::MenuStateIndex QMenuState() const;
    const Scaleform::Ptr<Scaleform::GFx::Movie> &QMovie() const;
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
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    virtual void HandleEvent(const CursorMoveEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    void SetPartInfoVisible(bool abVisible);
private:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> &arColorFXInfosA,
                                     BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> &arBackgroundFXInfosA) const;
    void OnCritAnimationComplete(const Scaleform::GFx::FunctionHandler::Params &);
    void UpdateTargets(float afTimeDelta);
    void CollectTargets();
    void CollectTargetableParts();
    unsigned int FindNewPartSelection(VATSMenuPrivate::VatsMenuObj::ArrayIterDirection aeIterDir);
    void SelectTarget(unsigned int auiTargetIndex);
    bool GetCurrentTarget(NiPointer<TESObjectREFR> &aspTarget);
    const BGSBodyPart *GetCurrentBodyPart() const;
    bool MousePickTarget();
    void MousePickLimb(const CursorMoveEvent *apEvent);
    void UpdateState(float afTimeDelta);
    void RefreshActions(bool abAddAttack);
    void RefreshActionPointMeter();
    void UpdateOcclusionQueries(float afTimeDelta);
    void InitializeVATSPredictionCommand(VATSCommand &arCommand, const VATSMenuPrivate::ActionInfo &arAction, bool abForceHit);
    void InitializeVATSPlaybackCommand(VATSCommand &arCommand, const VATSMenuPrivate::ActionInfo &arAction);
    VATSMenuPrivate::VatsMenuObj *QThis();
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;
    Scaleform::GFx::Value ASCodeObj;
    VATSMenuPrivate::GameState GState;
    VATSMenuPrivate::ASFunctionHandler ASHandler;
    VATSCamera::Camera Camera;
    VATSCamera::StateOutput SavedCameraState;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;
    BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;
    BSTSmallArray<bool, 26> BodyPartTargetableA;
    BSTSmallArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo, std::default_delete<VATSMenuPrivate::VatsMenuObj::FXPartInfo> >, 16> FXPartsA;
    BSTSmallArray<VATSMenuPrivate::PartInfo, 16> TargetBodyPartsA;
    BSTSmallArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, 16> QueuedActions;
    unsigned int uiHeadingTargetIndex;
    unsigned int uiSelectedPartIndex;
    VATSMenuPrivate::MenuStateIndex eStateIndex;
    NiPointer<ImageSpaceModifierInstance> spMenuImagespace;
    BSGFxShaderFXTarget ResistancesInstance;
    BSGFxShaderFXTarget ResistanceBracketsInstance;
    BSGFxShaderFXTarget ApplyCriticalInstance;
    BSGFxShaderFXTarget FourLeafInstance;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPredictionCommand;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPrevPlaybackCommand;
    VATSMenuPrivate::ThumbstickInputHandler PartSelectionInput;
    VATSMenuPrivate::ThumbstickInputHandler TargetSelectionInput;
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
    BSTValueEventSource<ShowingVATSCritAnim> ShowingCritAnimation;
    float fTransitionDurationSec;
    float fTransitionElapsedSec;
    float fTransitionBeginTimeMult;
    float fTransitionEndTimeMult;
    float fPrevActionPoints;
    float fPrevCriticalCharge;
    unsigned int uiPrevCriticalCount;
    float fPartChanceUpdateTimer;
    float fOccQueryIssueTimer;
    float fTargetSelectTimer;
    float fUpdateTargetsTimer;
    float MeleeMaxStraightLineDist;
    float MeleeMaxValidDistance;
    float MeleeMinDistToApplyDmgBonus;
    float MeleeDmgMultAtMaxDist;
    bool bWantFreeLook;
    bool bExitInputPressed;
    bool bCameraFocusedOnPart;
    bool bMeleeAttacking;
    bool bPlayerCoverPeeking;
};

}  // namespace VATSMenuPrivate
