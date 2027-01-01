// The inline functions and templates of headers that the original's compiler wrote out for CombatTargetSelector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatTargetSelector;
class __declspec(dllexport) CombatTargetSelectorFixed;
class __declspec(dllexport) CombatTargetSelectorPreferred;
class __declspec(dllexport) CombatTargetSelectorRandom;
class __declspec(dllexport) CombatTargetSelectorStandard;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) CombatUnreachableTargetAddedEvent;

#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combattargetselector.h"

template void CombatEventSource::Register<CombatUnreachableTargetAddedEvent const>(CombatDelegate<void (CombatUnreachableTargetAddedEvent const &)> const &);
template void CombatEventSource::Unregister<CombatUnreachableTargetAddedEvent const>(CombatPtr const &);
template AutoRegisterCombatObject<CombatTargetSelectorFixed>::AutoRegisterCombatObject<CombatTargetSelectorFixed>();
template AutoRegisterCombatObject<CombatTargetSelectorPreferred>::AutoRegisterCombatObject<CombatTargetSelectorPreferred>();
template AutoRegisterCombatObject<CombatTargetSelectorRandom>::AutoRegisterCombatObject<CombatTargetSelectorRandom>();
template AutoRegisterCombatObject<CombatTargetSelectorStandard>::AutoRegisterCombatObject<CombatTargetSelectorStandard>();
template AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>();
template BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>();
template BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>();
template BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>();
template AutoRegisterCombatObject<CombatTargetSelectorFixed>::~AutoRegisterCombatObject<CombatTargetSelectorFixed>();
template AutoRegisterCombatObject<CombatTargetSelectorPreferred>::~AutoRegisterCombatObject<CombatTargetSelectorPreferred>();
template AutoRegisterCombatObject<CombatTargetSelectorRandom>::~AutoRegisterCombatObject<CombatTargetSelectorRandom>();
template AutoRegisterCombatObject<CombatTargetSelectorStandard>::~AutoRegisterCombatObject<CombatTargetSelectorStandard>();
template AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatTargetSelectorPreferred, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatTargetSelectorStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::~BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>();
template BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::~BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>();
template BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::~BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>();
template BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::~BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>();
template void BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
