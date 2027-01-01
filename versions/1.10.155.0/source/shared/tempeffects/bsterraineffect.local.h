#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/bspsyshavokupdatemodifier.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/tempeffects/bsterraineffect.h"

class BSGeometry;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiPoint3;
class bhkWorld;
struct EffectBoneFunctor;
template <class T, class U> class BSTArray;

namespace `anonymous-namespace' {

class PhysicsWorldHandler : public BSPSysHavokUpdateModifier::ICollisionObjectHandler {
public:
    PhysicsWorldHandler(NiPointer<bhkWorld> &, unsigned int);
    virtual void AddToWorld(NiAVObject &, const NiPoint3 &, const NiPoint3 &);
    virtual void RemoveFromWorld(NiAVObject &);
private:
    NiPointer<bhkWorld> spWorld;  // 0x8
    unsigned int uiCollisionGroup;  // 0x10
};

struct InstallPhysHandlerFunctor {
    InstallPhysHandlerFunctor(NiPointer<bhkWorld> &, unsigned int);
    BSVisit::BSVisitControl operator()(BSGeometry *);
private:
    NiPointer<bhkWorld> spWorld;  // 0x0
    unsigned int uiPhysWorldCollisionGroup;  // 0x8
};

}  // namespace `anonymous-namespace'

struct EffectBoneFunctor {
    EffectBoneFunctor(BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> & arTerrainAdjustmentsA, BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> & arDynamicAdjustmentsA);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    EffectBoneFunctor & operator=(const EffectBoneFunctor &);
public:
    BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> & rTerrainAdjustmentsA;  // 0x0
    BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> & rDynamicAdjustmentsA;  // 0x8
};
