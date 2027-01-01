// The inline functions and templates of headers that the original's compiler wrote out for CombatTunnelPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatPathController;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) BGSMaterialType;

#include "bspathfinding/movementmessage.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combattunnelpath.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

template AITimer * CombatBehaviorStack::GetObjectA<AITimer>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<AITimer>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<AITimer>();
template AutoRegisterCreator<CombatTunnelPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>::BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>();
template AutoRegisterCreator<CombatTunnelPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator<CombatTunnelPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>();
template BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>::~BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>();
template bool BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template MovementMessage * BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template void BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
