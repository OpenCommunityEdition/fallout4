// The inline functions and templates of headers that the original's compiler wrote out for CombatInventoryItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatInventoryItem;
class __declspec(dllexport) CombatInventoryItemComposite;
class __declspec(dllexport) CombatInventoryItemGrenade;
class __declspec(dllexport) CombatInventoryItemMelee;
class __declspec(dllexport) CombatInventoryItemOneHandedBlock;
class __declspec(dllexport) CombatInventoryItemRanged;
class __declspec(dllexport) CombatInventoryItemResource;
class __declspec(dllexport) CombatInventoryItemShield;
class __declspec(dllexport) CombatInventoryItemThrown;
class __declspec(dllexport) CombatInventoryItemTorch;
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) CombatInventory;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"

template AutoRegisterCombatObject<CombatInventoryItemGrenade>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemMelee>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemRanged>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemShield>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemThrown>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemTorch>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>::BSTDerivedCreator();
template CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::CombatObjectT();
template AutoRegisterCombatObject<CombatInventoryItemGrenade>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemMelee>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemRanged>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemShield>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemThrown>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatInventoryItemTorch>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>::~BSTDerivedCreator();
template CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::~CombatObjectT();
template CombatObjectBase * BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>::Create() const;
template void BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
