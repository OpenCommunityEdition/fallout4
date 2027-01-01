// The inline functions and templates of headers that the original's compiler wrote out for BSTerrainEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiParticleSystem;
class __declspec(dllexport) NiPSysModifier;
class __declspec(dllexport) BSTerrainEffect;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) ITweenerNodeFollowerSetup;
class __declspec(dllexport) hkVector4f;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/movement/itweenernodefollowersetup.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/bspsyshavokupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bsterraineffect.h"
#include "shared/tempeffects/bsterraineffect.local.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PositionPlayerEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PositionPlayerEvent> *const &);
template unsigned int Find<BSTEventSink<PositionPlayerEvent> *, ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *, BSTEventSink<PositionPlayerEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PositionPlayerEvent> *>(BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PositionPlayerEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *, BSTEventSink<PositionPlayerEvent> *> const &);
template unsigned int Find<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator, BSTEventSink<PositionPlayerEvent> *>(BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PositionPlayerEvent> *const &);
template bool IsInArray<BSTEventSink<PositionPlayerEvent> *, ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *, BSTEventSink<PositionPlayerEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PositionPlayerEvent> *>(BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PositionPlayerEvent> *const &, ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *, BSTEventSink<PositionPlayerEvent> *> const &);
template bool IsInArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator, BSTEventSink<PositionPlayerEvent> *>(BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PositionPlayerEvent> *const &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<EffectBoneFunctor>(NiAVObject *, EffectBoneFunctor &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<InstallPhysHandlerFunctor>(NiAVObject *, InstallPhysHandlerFunctor &);
template BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTerrainEffect::BoneAdjustment>::BSTArrayConstIterator(BSTerrainEffect::BoneAdjustment const *);
template BSTArrayIterator<BSTerrainEffect::BoneAdjustment>::BSTArrayIterator(BSTerrainEffect::BoneAdjustment *);
template ConcreteTempEffectFactory<BSTerrainEffect, 0>::ConcreteTempEffectFactory();
template BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTerrainEffect::BoneAdjustment>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTerrainEffect::BoneAdjustment>::~BSTArrayIterator();
template ConcreteTempEffectFactory<BSTerrainEffect, 0>::~ConcreteTempEffectFactory();
template bool BSTArrayConstIterator<BSTerrainEffect::BoneAdjustment>::operator!=(BSTArrayConstIterator<BSTerrainEffect::BoneAdjustment> const &) const;
template BSTEventSink<PositionPlayerEvent> *const & BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bhkWorld * NiPointer<bhkWorld>::operator->() const;
template BSTerrainEffect::BoneAdjustment & BSTArrayIterator<BSTerrainEffect::BoneAdjustment>::operator*() const;
template BSTArrayIterator<BSTerrainEffect::BoneAdjustment> & BSTArrayIterator<BSTerrainEffect::BoneAdjustment>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<PositionPlayerEvent> *, BSTEventSink<PositionPlayerEvent> *>::operator()(BSTEventSink<PositionPlayerEvent> *const &, BSTEventSink<PositionPlayerEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PositionPlayerEvent> *const &);
template unsigned int BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<float (*)(float), &BSACos>;
template void BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>::Clear(bool);
template BSTempEffect * ConcreteTempEffectFactory<BSTerrainEffect, 0>::Create();
template void BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTEventSource<PositionPlayerEvent>::RegisterSink(BSTEventSink<PositionPlayerEvent> *);
template void BSTArray<BSTEventSink<PositionPlayerEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTEventSource<PositionPlayerEvent>::UnregisterSink(BSTEventSink<PositionPlayerEvent> *);
template BSTArrayIterator<BSTerrainEffect::BoneAdjustment> BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTerrainEffect::BoneAdjustment> BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(BSPSysHavokUpdateModifier::ICollisionObjectHandler *p) { p->BSPSysHavokUpdateModifier::ICollisionObjectHandler::~ICollisionObjectHandler(); }
#pragma inline_depth()
