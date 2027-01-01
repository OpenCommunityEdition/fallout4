// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorFindAttackLocation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatUtilities;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/bgsworldlocation.h"

template CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>::operator AITimeStamp() const;
template CombatBehaviorFunc<float (*)()>::operator AITimeStamp() const;
template unsigned int BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::Add<BGSWorldLocation, float>(BGSWorldLocation, float);
template float CombatUtilities::CalculateDistance<CombatHandlePtr<Actor>, NiPoint3>(CombatHandlePtr<Actor> const &, NiPoint3 const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<CombatHandlePtrProxy<Actor>, NiPoint3>(CombatHandlePtrProxy<Actor> const &, NiPoint3 const &);
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::ConstructItems<BGSWorldLocation, float>(unsigned int, unsigned int, BGSWorldLocation, float);
template void CombatBlackboard::Set<AITimeStamp, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>>>(CombatBlackboardKey<AITimeStamp> const &, CombatBehaviorExpression<CombatBehaviorFunc<float (*)()>> const &);
template BSScrapArray<BSTTuple<BGSWorldLocation, float>>::BSScrapArray();
template BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::BSTArray();
template BSTTuple<BGSWorldLocation, float>::BSTTuple(BGSWorldLocation const &, float const &);
template NiPointer<CombatAimController>::NiPointer(CombatAimController *);
template BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::~BSTArray();
template NiPointer<CombatAimController> & NiPointer<CombatAimController>::operator=(NiPointer<CombatAimController> const &);
template unsigned int BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void CombatFlagsT<__int64>::Set(__int64, bool);
template void CombatFlagsT<__int64>::SetValue(unsigned int, __int64, __int64);
