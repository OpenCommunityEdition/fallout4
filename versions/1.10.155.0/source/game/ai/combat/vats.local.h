#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actordef.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"

class Actor;
class BGSCameraPath;
class BSPathingLocation;
class CombatGroup;
class HandleManager;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;
class MagicItem;
class Projectile;
class TESObjectREFR;
class VATSCommand;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSSimpleList;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class VATSCameraContext {
public:
    VATSCameraContext();
    ~VATSCameraContext();
    void ClearCamera();
    void ResetDolly();
    void ClearContext();
    void ResetPlayback();
    void StartPlayback();
    void EndPlayback();
    void UpdateCurrentCameraAction(const VATSCommand & arCommand, ATTACK_STATE_ENUM aeAttackerState, const NiPointer<Projectile> & aspFirstProjectile, const NiPointer<Projectile> & aspLastProjectile);
    void StartCameraImagespaceMod();
    static float ScaleByInversePlayerMult(float afTime, const BGSCameraShot & arCameraShot, bool abUseCurrentPlayerMult);
    static float ScaleByPlayerMult(float afTime, const BGSCameraShot & arCameraShot, bool abUseCurrentPlayerMult);
    void GetDynamicCameraTimes(float * apfIntroTime, float * apfDynamicTime, float * apfOutroTime, const NiPointer<Actor> & aspVATSAttacker, const NiPointer<TESObjectREFR> & aspVATSTarget, const NiPointer<Projectile> & aspFirstProjectile, const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspCommand);
    BGSCameraShot * GetNextCamera(BGSCameraShot * apCamera);
    void SetCameraTimes(const NiPointer<Actor> & aspVATSAttacker, const NiPointer<TESObjectREFR> & aspVATSTarget, const NiPointer<Projectile> & aspFirstProjectile, const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> aspCommand);
    void InitializeCamera(const VATSCommand & arCommand, const NiPointer<Actor> & aspVATSAttacker, const NiPointer<TESObjectREFR> & aspVATSTarget, const NiPointer<Projectile> & aspFirstProjectile, const NiPointer<Projectile> & aspLastProjectile);
    void UpdateCamera(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> & aspCurrentCommand, const NiPointer<Actor> & aspVATSAttacker, const NiPointer<TESObjectREFR> & aspVATSTarget, float afCurrentCommandTime, float afPlaybackTime, const NiPointer<Projectile> & aspFirstProjectile, const NiPointer<Projectile> & aspLastProjectile, BGSCameraPath * apNewPath);
    bool UseNextCamera();
    BGSCameraPath * pForceCameraPath;  // 0x0
    BGSCameraPath * pCameraPath;  // 0x8
    BSSimpleList<BGSCameraShot *> * pCameraList;  // 0x10
    BGSCameraShot * pCamera;  // 0x18
    ImageSpaceModifierInstanceForm * pImagespaceMod;  // 0x20
    ImageSpaceModifierInstanceRB * pTransitionImagespaceMod;  // 0x28
    BGSCameraShot::CAM_ACTION eCameraAction;  // 0x30
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCameraCommand;  // 0x38
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPreviousCommand;  // 0x40
    float fCameraTimer;  // 0x48
    float fCameraMinTimer;  // 0x4c
    float fDynamicCamCutTime;  // 0x50
    float fDynamicCamShotTimer;  // 0x54
    float fDynamicCamActionTime;  // 0x58
    float fDynamicCamIntroTime;  // 0x5c
    float fDynamicCamOutroTime;  // 0x60
    float fNextHitFrameSec;  // 0x64
    bool bAdvanceCameraShot;  // 0x68
    bool bHasFollowCamera;  // 0x69
    bool bHasHitCamera;  // 0x6a
    bool bDynamicCameraTimes;  // 0x6b
    bool bCalculateHitFrame;  // 0x6c
    bool bForce1stPerson;  // 0x6d
    bool bCameraPathFinished;  // 0x6e
    NiPoint3 DollyStartingPos;  // 0x70
    float fDollyStartTime;  // 0x7c
    float fDollyPercentage;  // 0x80
    float fDollyTime;  // 0x84
    bool bDollyToNewPos;  // 0x88
    bool bPlayCameraZoomSounds;  // 0x89
};

namespace VATSUtils {

class ValidateStrangerLineOfSightGoalToOriginFunctor : public IValidateGoalFunctor {
public:
    ValidateStrangerLineOfSightGoalToOriginFunctor(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & ahStranger, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & ahTarget);
    virtual bool ValidateGoalCandidate(const BSPathingLocation & arOrigin, const BSPathingLocation & arPotentialGoal) const;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hStranger;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x14
};

}  // namespace VATSUtils

namespace `anonymous-namespace' {

class VATSCalculator {
    VATSCalculator(const `anonymous-namespace'::VATSCalculator &);
public:
    VATSCalculator(Actor &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &);
    float QEnemyDamage() const;
private:
    `anonymous-namespace'::VATSCalculator & operator=(const `anonymous-namespace'::VATSCalculator &);
    Actor & rTarget;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x8
    float fEnemyDamage;  // 0xc
};

struct WouldKillAllCombatantsAlreadyHaveTargetFunctor {
    WouldKillAllCombatantsAlreadyHaveTargetFunctor(MagicItem *, bool);
    BSContainer::ForEachResult operator()(CombatGroup *);
    MagicItem * pSpell;  // 0x0
    bool bIsDualCasting;  // 0x8
    bool bWouldKillAll;  // 0x9
};

struct WouldKillAllCombatantsIdentifyNearestTargetFunctor {
    WouldKillAllCombatantsIdentifyNearestTargetFunctor(MagicItem *, bool);
    BSContainer::ForEachResult operator()(CombatGroup *);
    MagicItem * pSpell;  // 0x0
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spNearest;  // 0x8
    float fNearestDistSq;  // 0x10
    bool bIsDualCasting;  // 0x14
    bool bWouldKillAll;  // 0x15
};

struct IdentifyNearestCombatantFunctor {
    IdentifyNearestCombatantFunctor();
    BSContainer::ForEachResult operator()(CombatGroup *);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spNearest;  // 0x0
    float fNearestDistSq;  // 0x8
};

}  // namespace `anonymous-namespace'
