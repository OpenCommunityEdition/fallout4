#pragma once
#include "bscore/bstevent.h"
#include "bshavok/bhkcollisionquery.h"
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSProceduralGeomEvent;
class NiAVObject;
class Projectile;
struct BeamProjectileImpactEvent;

struct BeamProjectileImpactEvent {
private:
    BeamProjectileImpactEvent(const BeamProjectileImpactEvent &);
public:
    BeamProjectileImpactEvent(Projectile *apProjectile, const NiPoint3 &aContactPoint)
        : pProjectile(apProjectile), ContactPoint(aContactPoint) {}
private:
    BeamProjectileImpactEvent & operator=(const BeamProjectileImpactEvent &);
public:
    Projectile * pProjectile;  // 0x0
    NiPoint3 ContactPoint;  // 0x8
};

class BeamProjectile : public Projectile, public BSTEventSource<BeamProjectileImpactEvent>, public BSTEventSink<BSProceduralGeomEvent> {
public:
    BeamProjectile(const ProjectileLaunchData & arLaunchData);
    BeamProjectile();
    virtual void UpdateImpl(float);
    bool GetCastResultValid() const;
    virtual BSEventNotifyControl ProcessEvent(const BSProceduralGeomEvent &, BSTEventSource<BSProceduralGeomEvent> *);
protected:
    virtual bool IsBeamProjectile() const;
    virtual void InitializeImpl();
    virtual void Relaunch();
    virtual void PostLoad3D(NiAVObject * ap3D);
    virtual void Handle3DLoaded();
    virtual void Process3D();
    virtual void Set3D(NiAVObject * apObject, bool abQueue3DTasks);
    virtual bool RunTargetPick();
    virtual bool GetKillOnCollision() const;
    virtual unsigned int AddImpact(const Projectile::ImpactCreation & arCData);
    virtual bool ShouldUseDesiredTarget();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    void ScaleBeam3D(NiAVObject * ap3D);
    float FindBeamLength(NiAVObject *);
    ProjectileLaunchData LaunchData;  // 0x2d0
    bhkCollisionQueryResultHandle hCastResult;  // 0x370
    float fBaseModelLength;  // 0x378
    bool bTransformSet;  // 0x37c
    bool bQueueUncull;  // 0x37d
    bool bDealtDamage;  // 0x37e
};
