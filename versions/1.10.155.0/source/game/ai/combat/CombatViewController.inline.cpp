// The inline functions and templates of headers that the original's compiler wrote out for CombatViewController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatViewController;
class __declspec(dllexport) CombatViewControllerGlance;
class __declspec(dllexport) CombatViewControllerPath;
class __declspec(dllexport) CombatViewControllerStandard;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) AITimer;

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
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combatviewcontroller.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<CombatPtr, CombatViewControllerPath *>;
template CombatDelegate<void (CombatPathStateChangeEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatViewControllerPath, void, CombatPathStateChangeEvent const &>::CreateDelegate<&CombatViewControllerPath::ProcessEvent>(CombatViewControllerPath *);
template CombatDelegateUtilities::CombatDelegateFactory1<CombatViewControllerPath, void, CombatPathStateChangeEvent const &> CombatDelegateUtilities::GetDelegateFactory<CombatViewControllerPath, void, CombatPathStateChangeEvent const &>(void (CombatViewControllerPath::*)(CombatPathStateChangeEvent const &));
template AutoRegisterCombatObject<CombatViewControllerGlance>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatViewControllerPath>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatViewControllerStandard>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::BSTDerivedCreator();
template AutoRegisterCombatObject<CombatViewControllerGlance>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatViewControllerPath>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatViewControllerStandard>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::~BSTDerivedCreator();
template CombatObjectBase * BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::Create() const;
template void BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
