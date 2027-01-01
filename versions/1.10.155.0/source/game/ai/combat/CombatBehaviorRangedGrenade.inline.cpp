// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedGrenade.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdialoguemanager.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template unsigned int BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::Add<float, CombatController *>(float, CombatController *);
template void BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::ConstructItems<float, CombatController *>(unsigned int, unsigned int, float, CombatController *);
template AITimeStamp * CombatBehaviorStack::GetObjectA<AITimeStamp>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<AITimeStamp>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<AITimeStamp>();
template BSTTuple<float, CombatController *>::BSTTuple(float const &, CombatController *const &);
template NiPointer<CombatProjectileAimController>::NiPointer<CombatProjectileAimController>();
template NiPointer<CombatProjectileAimController>::~NiPointer<CombatProjectileAimController>();
template NiPointer<CombatProjectileAimController> & NiPointer<CombatProjectileAimController>::operator=(CombatProjectileAimController *);
template CombatProjectileAimController * NiPointer<CombatProjectileAimController>::operator->() const;
template CombatSuppressiveFireBehavior * NiPointer<CombatSuppressiveFireBehavior>::operator->() const;
template CombatProjectileAimController * NiPointer<CombatProjectileAimController>::Acquire(CombatProjectileAimController *);
template unsigned int BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::AddUninitialized();
template CombatDialogueManager & BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatDialogueManager & BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::QInstance();
template CombatDialogueManager *& BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::QInstancePtr();
template void NiPointer<CombatProjectileAimController>::Release(CombatProjectileAimController *);
