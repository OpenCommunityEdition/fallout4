#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/combat/explosion.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class Actor;
class BGSLoadFormBuffer;
class BGSProjectile;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class MagicItem;
class Projectile;
struct BeamProjectileImpactEvent;
struct SpawnExplosionData;
template <class T> class BSTEventSource;
template <int T, int U> class BSUntypedPointerHandle;

class ChainExplosion : public Explosion, public BSTEventSink<BeamProjectileImpactEvent> {
public:
    ChainExplosion(SpawnExplosionData & arData);
    ChainExplosion();
    virtual ~ChainExplosion();
    virtual void Initialize();
    virtual void Update(float afDelta);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QCurrentTarget() const { return hCurrentTarget; }
    void SetEffectiveness(float afEffectiveness) { fEffectiveness = afEffectiveness; }
    float QEffectiveness() const { return fEffectiveness; }
    float QProjectilePower() const;
    virtual BSEventNotifyControl ProcessEvent(const BeamProjectileImpactEvent & arEvt, BSTEventSource<BeamProjectileImpactEvent> * apSrc);
    virtual void FindTargets();
protected:
    bool ProcessTarget(float afDelta);
    bool FindNextTarget();
    void SetCurrentTarget(Actor * apTarget);
    void LaunchProjectile();
private:
    NiPoint3 NextProjectileOrigin;  // 0x608
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> hPastTargetsA;  // 0x618
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentTarget;  // 0x630
    BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > hProjectile;  // 0x634
    BGSProjectile * pOriginalProjectileBase;  // 0x638
    MagicItem * pSpell;  // 0x640
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;  // 0x648
    MagicSystem::CastingSource eCastingSource;  // 0x658
    float fTimer;  // 0x65c
    float fEffectiveness;  // 0x660
    float fProjectilePower;  // 0x664
    bool bWaiting;  // 0x668
};
