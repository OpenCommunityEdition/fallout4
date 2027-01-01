// The inline functions and templates of headers that the original's compiler wrote out for CombatViewController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatViewController;
class __declspec(dllexport) CombatViewControllerGlance;
class __declspec(dllexport) CombatViewControllerPath;
class __declspec(dllexport) CombatViewControllerStandard;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) AITimer;

#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatviewcontroller.h"

template AutoRegisterCombatObject<CombatViewControllerGlance>::AutoRegisterCombatObject<CombatViewControllerGlance>();
template AutoRegisterCombatObject<CombatViewControllerPath>::AutoRegisterCombatObject<CombatViewControllerPath>();
template AutoRegisterCombatObject<CombatViewControllerStandard>::AutoRegisterCombatObject<CombatViewControllerStandard>();
template AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>();
template BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>::BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>();
template BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>();
template AutoRegisterCombatObject<CombatViewControllerGlance>::~AutoRegisterCombatObject<CombatViewControllerGlance>();
template AutoRegisterCombatObject<CombatViewControllerPath>::~AutoRegisterCombatObject<CombatViewControllerPath>();
template AutoRegisterCombatObject<CombatViewControllerStandard>::~AutoRegisterCombatObject<CombatViewControllerStandard>();
template AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::~BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>();
template BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>::~BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>();
template BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::~BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>();
template void BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
