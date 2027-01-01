// The inline functions and templates of headers that the original's compiler wrote out for CombatAimController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#endif

template void BGSSaveGameBuffer::SaveSimpleData<NiPoint2>(NiPoint2);
template BSContainer::ArrayElementDeleter<CombatProjectileDebugData::ProjectileData>::ArrayElementDeleter<CombatProjectileDebugData::ProjectileData>();
template AutoRegisterCombatObject<CombatAimController>::AutoRegisterCombatObject<CombatAimController>();
template AutoRegisterCombatObject<CombatDisableAimController>::AutoRegisterCombatObject<CombatDisableAimController>();
template AutoRegisterCombatObject<CombatMatchTargetAimController>::AutoRegisterCombatObject<CombatMatchTargetAimController>();
template AutoRegisterCombatObject<CombatMeleeAimController>::AutoRegisterCombatObject<CombatMeleeAimController>();
template AutoRegisterCombatObject<CombatProjectileAimController>::AutoRegisterCombatObject<CombatProjectileAimController>();
template AutoRegisterCombatObject<CombatTrackTargetAimController>::AutoRegisterCombatObject<CombatTrackTargetAimController>();
template AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>::BSTArrayConstIterator(CombatProjectileDebugData::ProjectileData *const *);
template BSTArrayIterator<CombatProjectileDebugData::ProjectileData *>::BSTArrayIterator(CombatProjectileDebugData::ProjectileData **);
template BSTDerivedCreator<CombatAimController, CombatObjectBase>::BSTDerivedCreator<CombatAimController, CombatObjectBase>();
template BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>();
template BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>::BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>();
template BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>::BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>();
template BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>();
template BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>();
template BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>();
template BSTTuple<NiPoint3, NiPoint3>::BSTTuple<NiPoint3, NiPoint3>();
template AutoRegisterCombatObject<CombatAimController>::~AutoRegisterCombatObject<CombatAimController>();
template AutoRegisterCombatObject<CombatDisableAimController>::~AutoRegisterCombatObject<CombatDisableAimController>();
template AutoRegisterCombatObject<CombatMatchTargetAimController>::~AutoRegisterCombatObject<CombatMatchTargetAimController>();
template AutoRegisterCombatObject<CombatMeleeAimController>::~AutoRegisterCombatObject<CombatMeleeAimController>();
template AutoRegisterCombatObject<CombatProjectileAimController>::~AutoRegisterCombatObject<CombatProjectileAimController>();
template AutoRegisterCombatObject<CombatProjectileDebugData>::~AutoRegisterCombatObject<CombatProjectileDebugData>();
template AutoRegisterCombatObject<CombatTrackTargetAimController>::~AutoRegisterCombatObject<CombatTrackTargetAimController>();
template AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::~BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>::~BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>();
template BSTArrayIterator<CombatProjectileDebugData::ProjectileData *>::~BSTArrayIterator<CombatProjectileDebugData::ProjectileData *>();
template BSTDerivedCreator<CombatAimController, CombatObjectBase>::~BSTDerivedCreator<CombatAimController, CombatObjectBase>();
template BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::~BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>();
template BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>::~BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>();
template BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>::~BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>();
template BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::~BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>();
template BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::~BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>();
template BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::~BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>();
template bool BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>::operator!=(BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *> const &) const;
template CombatProjectileDebugData::ProjectileData *& BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatProjectileDebugData::ProjectileData *const & BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<NiPoint3, NiPoint3> & BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatProjectileDebugData::ProjectileData *& BSTArrayIterator<CombatProjectileDebugData::ProjectileData *>::operator*() const;
template BSTArrayIterator<CombatProjectileDebugData::ProjectileData *> & BSTArrayIterator<CombatProjectileDebugData::ProjectileData *>::operator++();
template void BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template CombatObjectBase * BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::Create() const;
template void BSTDerivedCreator<CombatAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<CombatProjectileDebugData::ProjectileData *> BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<CombatProjectileDebugData::ProjectileData *> BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::Add<NiPoint3, NiPoint3>(NiPoint3, NiPoint3);
template void ClearArray<CombatProjectileDebugData::ProjectileData, BSTArrayHeapAllocator>(BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::ConstructItems<NiPoint3, NiPoint3>(unsigned int, unsigned int, NiPoint3, NiPoint3);
template CombatProjectileDebugData::ProjectileData *&& std::move<CombatProjectileDebugData::ProjectileData *&>(CombatProjectileDebugData::ProjectileData *&);
template BSTTuple<NiPoint3, NiPoint3>::BSTTuple(NiPoint3 const &, NiPoint3 const &);
template CombatProjectileDebugData::ProjectileData *const & BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>::operator*() const;
template BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *> & BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<CombatProjectileDebugData::ProjectileData>::operator()(CombatProjectileDebugData::ProjectileData *);
template unsigned int BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::Add(CombatProjectileDebugData::ProjectileData *&&);
template unsigned int BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::AddUninitialized();
template CombatProjectileDebugData::ProjectileData *& BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::GetFirst();
template BSTTuple<NiPoint3, NiPoint3> & BSTArray<BSTTuple<NiPoint3, NiPoint3>, BSTArrayHeapAllocator>::GetFirst();
template BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *> BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<CombatProjectileDebugData::ProjectileData *> BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::end() const;
#endif
