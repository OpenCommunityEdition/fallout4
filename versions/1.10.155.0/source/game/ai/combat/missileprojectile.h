#pragma once
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/gameplay/bgsimpactdatadefs.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class NiAVObject;
class ProjectileLaunchData;
class bhkNPCollisionObject;

class MissileProjectile : public Projectile {
protected:
    virtual bool ShouldReorient() const;
public:
    MissileProjectile(const ProjectileLaunchData & arLaunchData);
    MissileProjectile();
    virtual ~MissileProjectile();
protected:
    virtual bool IsMissileProjectile() const;
    virtual void Process3D();
    virtual void UpdateImpl(float afDelta);
    virtual bool ProcessImpacts();
    virtual void InitHavok();
    virtual bool DetachHavok(NiAVObject * ap3d);
    virtual void InitializeImpl();
    virtual bool GetKillOnCollision() const;
    virtual bool GetAllowMovement() const;
    virtual unsigned int AddImpact(const Projectile::ImpactCreation & arCData);
    virtual void Handle3DLoaded();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    void SetTargetLimb(BGSBodyPartDefs::LIMB_ENUM);
    void MakeClutter(bhkNPCollisionObject * apColObj);
    void Initialize3D();
    bool ProcessBounce();
    void ProcessImpale();
    void ProcessStick();
    NiMatrix3 DismemberedLimbRotation;  // 0x270
    NiPoint3 DismemberedLimbOffset;  // 0x2a0
    NiPointer<bhkNPCollisionObject> spModelCollision;  // 0x2b0
    ImpactResult eImpactResult;  // 0x2b8
    bool bWaitingToInitialize3D;  // 0x2bc
    bool bDeferProcessImpale;  // 0x2bd
};
