#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/combat/projectile.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class NiAVObject;
class ProjectileLaunchData;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class BarrierProjectile : public Projectile {
public:
    struct CollisionData {
        CollisionData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
        unsigned int iCount;  // 0x4
    };
    class CollisionDataFunctor {
    public:
        bool operator()(const BarrierProjectile::CollisionData &, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &) const;
    };
    BarrierProjectile(const ProjectileLaunchData & arLaunchData, int aiArea);
    BarrierProjectile();
    virtual ~BarrierProjectile();
    virtual bool IsBarrierProjectile() const;
    virtual NiAVObject * Load3D(bool abBackgroundLoading);
    virtual void InitHavok();
    virtual bool ProcessImpacts();
    virtual void UpdateImpl(float);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    float GetXOffsetForPillar(unsigned int auiPillar) const;
    void OnLeaveBarrier(unsigned int aiArrayIndex);
    virtual bool GetKillOnCollision() const;
private:
    float fWidth;  // 0x270
    BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator> CollisionDataA;  // 0x278
};
