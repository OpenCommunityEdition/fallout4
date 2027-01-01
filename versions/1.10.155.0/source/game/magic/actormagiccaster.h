#pragma once
#include "bscore/bstevent.h"
#include "game/gameenums.h"
#include "game/magic/magiccaster.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgsattachtechniques.h"

class ActiveEffect;
class Actor;
class BGSAction;
class BGSArtObject;
class BGSArtObjectCloneTask;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BSFixedString;
class BSLight;
class BShkbAnimationGraph;
class MagicItem;
class NiNode;
class NiPoint3;
class ShadowSceneNode;
class TESObjectREFR;
class WeaponEnchantmentController;
struct BSAnimationGraphEvent;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent> {
public:
    enum Flags {
        DUAL_CAST = 1,
        SKIP_CHECK_CAST,
        START_CLONE_TASK = 4,
        CASTING_ART_ATTACHED = 8,
        CHECK_DEFERRED_INTERRUPT = 16,
        DEFER_INTERRUPT = 32,
    };
    ActorMagicCaster(Actor * apCasterActor, MagicSystem::CastingSource aeCastingSource);
    virtual ~ActorMagicCaster();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void InterruptCastImpl(bool abRefund);
    virtual void FinishCastImpl();
    virtual Actor * GetCasterAsActor() const;
    virtual NiNode * GetMagicNode();
    virtual void ClearMagicNode();
    virtual void Update(float afDelta);
    virtual void SpellCast(bool abSuccess, unsigned int auiTargetCount, MagicItem * apSpell);
    virtual bool CheckCast(MagicItem * apSpell, bool abDualCast, float * afEffectStrength, MagicSystem::CannotCastReason * apReason, bool abUseBaseMagicka);
    void FailCast(MagicSystem::CannotCastReason);
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool abValue);
    void AttachCastingArt();
    void AttachCastingArt(BGSArtObject * apCastingArt);
    void DetachCastingArt(bool abClearData);
    void AdjustLight(const NiPoint3 & arAdjustPos);
    void AttachEnchantmentVisuals();
    void DetachEnchantmentVisuals();
    void SwitchCastingNode();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetCurrentSpellImpl(MagicItem * apSpell);
    virtual void SetSkipCheckCast();
    BGSAction * GetReleaseAction();
    const BSFixedString & GetReleaseEvent();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static void SaveReticuleController(BGSSaveGameBuffer * apSaveGameBuffer);
    static void LoadReticuleController(BGSLoadGameBuffer * apLoadGameBuffer);
    void SetInterruptHandler(void (*)(Actor *));
    void ReAddLight(ShadowSceneNode & arShadowSceneNode);
    virtual void PrepareSound(MagicSystem::SoundID aeID, MagicItem * apSpell);
    bool IsFlagSet(unsigned int auiFlag) const;
    void SetFlag(ActorMagicCaster::Flags aiFlag, bool abOn);
protected:
    void InterruptCastingAnimation();
    bool StartCastingAnimations();
    void AttachLight();
    void UpdateLight();
    void DetachLight();
    virtual void AdjustActiveEffect(ActiveEffect * apActiveEffect, float afEffectStrength, bool abAdjustOnlyHostileEffectiveness);
    virtual TESObjectREFR * GetCasterStatsObject() const;
private:
    NiNode * GetThirdPersonMagicNode();
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspNewAnimGraphMgr, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspOldAnimGraphMgr);
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspNewGraph) const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> > & arChannelA);
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspNewGraph);
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    bool GetCastingString(BSFixedString & arCastingString);
    void CheckAttachCastingArt();
    RefAttachTechniqueInput CastingArtData;  // 0x68
    NiPointer<BGSArtObjectCloneTask> spCloneTask;  // 0xb0
    Actor * pCasterActor;  // 0xb8
    NiNode * pMagicNode;  // 0xc0
    NiPointer<BSLight> spLight;  // 0xc8
    void (*pfInterruptHandler)(Actor *);  // 0xd0
    BGSLoadGameSubBuffer LoadGameSubBuffer;  // 0xd8
    BGSArtObject * pWaitingForCastingArt;  // 0xe0
    WeaponEnchantmentController * pWeaponEnchantmentController;  // 0xe8
    float fCostCharged;  // 0xf0
    MagicSystem::CastingSource eCastingSource;  // 0xf4
    unsigned int uiFlags;  // 0xf8
};
