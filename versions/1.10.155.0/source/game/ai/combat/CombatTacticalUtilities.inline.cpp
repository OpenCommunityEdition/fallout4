// The inline functions and templates of headers that the original's compiler wrote out for CombatTacticalUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) BGSLoadedReferenceCollection;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) BGSAttractionRule;
class __declspec(dllexport) CombatSuppressiveFireBehavior;

#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "shared/tesforms/character/bgsattractionrule.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"

template CombatSuppressiveFireBehavior ** CombatBehaviorStack::GetObjectA<CombatSuppressiveFireBehavior *>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatSuppressiveFireBehavior *>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatSuppressiveFireBehavior *>();
template AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTTuple<float, CombatController *>>::BSTArrayConstIterator(BSTTuple<float, CombatController *> const *);
template BSTArrayIterator<BSTTuple<float, CombatController *>>::BSTArrayIterator(BSTTuple<float, CombatController *> *);
template BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>();
template AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template BSTArrayConstIterator<BSTTuple<float, CombatController *>>::~BSTArrayConstIterator<BSTTuple<float, CombatController *>>();
template BSTArrayIterator<BSTTuple<float, CombatController *>>::~BSTArrayIterator<BSTTuple<float, CombatController *>>();
template BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::~BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>();
template bool BSTArrayConstIterator<BSTTuple<float, CombatController *>>::operator!=(BSTArrayConstIterator<BSTTuple<float, CombatController *>> const &) const;
template BSTTuple<float, CombatController *> & BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<float, CombatController *> & BSTArrayIterator<BSTTuple<float, CombatController *>>::operator*() const;
template BSTArrayIterator<BSTTuple<float, CombatController *>> & BSTArrayIterator<BSTTuple<float, CombatController *>>::operator++();
template void BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<float, CombatController *>> BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<float, CombatController *>> BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::end();
