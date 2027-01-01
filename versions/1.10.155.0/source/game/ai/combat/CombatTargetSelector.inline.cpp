// The inline functions and templates of headers that the original's compiler wrote out for CombatTargetSelector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatTargetSelector;
class __declspec(dllexport) CombatTargetSelectorFixed;
class __declspec(dllexport) CombatTargetSelectorPreferred;
class __declspec(dllexport) CombatTargetSelectorRandom;
class __declspec(dllexport) CombatTargetSelectorStandard;
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) CombatTarget;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) CombatUnreachableTargetAddedEvent;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combattargetselector.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatdefs.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<CombatPtr, CombatTargetSelectorStandard *>;
template CombatDelegateUtilities::CombatDelegateFactory1<CombatTargetSelectorStandard, void, CombatUnreachableTargetAddedEvent const &> CombatDelegateUtilities::GetDelegateFactory<CombatTargetSelectorStandard, void, CombatUnreachableTargetAddedEvent const &>(void (CombatTargetSelectorStandard::*)(CombatUnreachableTargetAddedEvent const &));
template void CombatEventSource::Register<CombatUnreachableTargetAddedEvent const>(CombatDelegate<void (CombatUnreachableTargetAddedEvent const &)> const &);
template void CombatEventSource::Unregister<CombatUnreachableTargetAddedEvent const>(CombatPtr const &);
template AutoRegisterCombatObject<CombatTargetSelectorFixed>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetSelectorPreferred>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetSelectorRandom>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetSelectorStandard>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::BSTDerivedCreator();
template CombatDelegate<void (CombatUnreachableTargetAddedEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatUnreachableTargetAddedEvent const &));
template AutoRegisterCombatObject<CombatTargetSelectorFixed>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetSelectorPreferred>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetSelectorRandom>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatTargetSelectorStandard>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::~BSTDerivedCreator();
template CombatObjectBase * BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::Create() const;
template void BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::Destroy(CombatObjectBase const *) const;

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::Add<CombatHandlePtr<Actor>, float>(CombatHandlePtr<Actor>, float);
template unsigned int ArrayPartitionRecursive<BSTTuple<Actor *, float>, TupleUtils::SecondObjectSortingFunctor<Actor *, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &, TupleUtils::SecondObjectSortingFunctor<Actor *, float> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<Actor *, float>, TupleUtils::SecondObjectSortingFunctor<Actor *, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &, TupleUtils::SecondObjectSortingFunctor<Actor *, float> const &, unsigned int, unsigned int);
template void ArrayReverse<BSTTuple<Actor *, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &, unsigned int, unsigned int);
template void BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator>::ConstructItems<CombatHandlePtr<Actor>, float>(unsigned int, unsigned int, CombatHandlePtr<Actor>, float);
template void QuickSort<BSTTuple<Actor *, float>, TupleUtils::SecondObjectSortingFunctor<Actor *, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &, TupleUtils::SecondObjectSortingFunctor<Actor *, float> const &);
template void Reverse<BSTTuple<Actor *, float>, BSScrapArrayAllocator>(BSTArray<BSTTuple<Actor *, float>, BSScrapArrayAllocator> &);
#endif
