// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorFlight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatBehaviorFlyingAttack;
class __declspec(dllexport) CombatBehaviorLand;
class __declspec(dllexport) CombatBehaviorLandNearby;
class __declspec(dllexport) CombatBehaviorRepeat;
class __declspec(dllexport) WeightedRandomChildSelector;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflight.h"
#include "game/ai/combat/combatbehaviorflight.local.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/processlists.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>>::operator==<FLY_STATE>(FLY_STATE const &);
template struct EmitConversion<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE>;
template struct EmitConversion<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>, bool>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>, bool>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>, bool>;
template struct EmitConversion<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, bool>;
template struct EmitConversion<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>, bool>;
template unsigned int BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::Add<CombatHandlePtr<Actor>>(CombatHandlePtr<Actor>);
template unsigned int BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::Add<NiPointer<PlayerCharacter>>(NiPointer<PlayerCharacter>);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSelectorNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSelectorNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDiveBomb>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFlyingAttack>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGroundAttack>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorHover>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLand>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLand, float>(float const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLandNearby>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLandNearby, float>(float const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorOrbit>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorOrbitDistant>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorPerchAttack>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>(CombatBehaviorRepeat::FLAGS const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorTakeoff>();
template bool OpEquals::Apply<unsigned int, CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE>(CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> const &, FLY_STATE const &);
template bool OpEquals::Apply<bool, CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE>(CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> const &, FLY_STATE const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckXYDistance<CombatHandlePtr<Actor>, NiPoint3>(CombatHandlePtr<Actor> const &, NiPoint3 const &);
template void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::ConstructItems<BSPathingGoal const &>(unsigned int, unsigned int, BSPathingGoal const &);
template void BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::ConstructItems<CombatHandlePtr<Actor>>(unsigned int, unsigned int, CombatHandlePtr<Actor>);
template void BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::ConstructItems<NiPointer<PlayerCharacter>>(unsigned int, unsigned int, NiPointer<PlayerCharacter>);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>> const &, bool);
template CombatBehaviorExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>> CombatBehaviorTree::CreateExpression<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>(bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker const &, CombatBehaviorTree::CombatBehaviorTarget const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>> CombatBehaviorTree::CreateExpression<Actor, FLY_STATE (ActorState::*)() const>(FLY_STATE (ActorState::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>> CombatBehaviorTree::CreateExpression<Actor, bool (ActorState::*)() const>(bool (ActorState::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorDiveBomb>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFlyingAttack>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGroundAttack>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorHover>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorLand>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorLand, float>(float const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorLandNearby, float>(float const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorOrbit>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorOrbitDistant>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorPerchAttack>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>(CombatBehaviorRepeat::FLAGS const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorTakeoff>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorDiveBomb>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFlyingAttack>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGroundAttack>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorHover>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorLand>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorLandNearby>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorOrbit>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorOrbitDistant>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorPerchAttack>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorTakeoff>();
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTDefaultScatterTable<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>>>::ForEach<FindPerchFunctor>(FindPerchFunctor &) const;
template void LoadedReferenceMap::ForEach<FindPerchFunctor>(FindPerchFunctor &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<FindPerchFunctor>(FindPerchFunctor &) const;
template CombatBehaviorFallbackSelector<WeightedRandomChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>(unsigned int) const;
template CombatBehaviorDiveBomb * CombatBehaviorStack::GetObjectA<CombatBehaviorDiveBomb>(unsigned int) const;
template CombatBehaviorFlyingAttack * CombatBehaviorStack::GetObjectA<CombatBehaviorFlyingAttack>(unsigned int) const;
template CombatBehaviorGroundAttack * CombatBehaviorStack::GetObjectA<CombatBehaviorGroundAttack>(unsigned int) const;
template CombatBehaviorHover * CombatBehaviorStack::GetObjectA<CombatBehaviorHover>(unsigned int) const;
template CombatBehaviorLand * CombatBehaviorStack::GetObjectA<CombatBehaviorLand>(unsigned int) const;
template CombatBehaviorLandNearby * CombatBehaviorStack::GetObjectA<CombatBehaviorLandNearby>(unsigned int) const;
template CombatBehaviorOrbit * CombatBehaviorStack::GetObjectA<CombatBehaviorOrbit>(unsigned int) const;
template CombatBehaviorOrbitDistant * CombatBehaviorStack::GetObjectA<CombatBehaviorOrbitDistant>(unsigned int) const;
template CombatBehaviorPerchAttack * CombatBehaviorStack::GetObjectA<CombatBehaviorPerchAttack>(unsigned int) const;
template CombatBehaviorTakeoff * CombatBehaviorStack::GetObjectA<CombatBehaviorTakeoff>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorDiveBomb>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorDiveBomb>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFlyingAttack>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFlyingAttack>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGroundAttack>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGroundAttack>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorHover>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorHover>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorLand>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorLand>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorLandNearby>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorLandNearby>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorOrbit>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorOrbit>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorOrbitDistant>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorOrbitDistant>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorPerchAttack>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorPerchAttack>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorTakeoff>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorTakeoff>();
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatTargetSelectorFixed>(BGSLoadGameBuffer *, NiPointer<CombatTargetSelectorFixed> &);
template void Shuffle<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>(BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator> &);
template void Shuffle<NiPoint3, BSScrapArrayAllocator>(BSTArray<NiPoint3, BSScrapArrayAllocator> &);
template AutoRegisterCombatObject<DiveBombPathController>::AutoRegisterCombatObject();
template AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSScrapArray<BSPathingGoal>::BSScrapArray();
template BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::BSTArray();
template BSTArray<BSPathingGoal, BSScrapArrayAllocator>::BSTArray();
template BSTDerivedCreator<DiveBombPathController, CombatObjectBase>::BSTDerivedCreator();
template BSTSmallArray<Actor *, 128>::BSTSmallArray();
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>::CombatBehaviorBinaryExpression(CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> const &, FLY_STATE const &);
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals> const &);
template CombatBehaviorExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>::CombatBehaviorExpression(CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot> const &);
template CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::CombatBehaviorFallbackSelector();
template CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>::CombatBehaviorFunc2(bool (*const)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker const &, CombatBehaviorTree::CombatBehaviorTarget const &);
template CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>::CombatBehaviorMemberFunc(FLY_STATE (ActorState::*)() const);
template CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>::CombatBehaviorMemberFunc(bool (ActorState::*)() const);
template CombatBehaviorTrackedFlightAction<CombatBehaviorGroundAttack>::CombatBehaviorTrackedFlightAction();
template CombatBehaviorTrackedFlightAction<CombatBehaviorHover>::CombatBehaviorTrackedFlightAction();
template CombatBehaviorTrackedFlightAction<CombatBehaviorLand>::CombatBehaviorTrackedFlightAction();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &, bool);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>> const &, bool);
template CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::CombatBehaviorTreeNodeCondition(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>::CombatBehaviorTreeNodeObject1(float const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>::CombatBehaviorTreeNodeObject1(float const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>::CombatBehaviorTreeNodeObject1(CombatBehaviorRepeat::FLAGS const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorHover>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorLand>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> const &);
template NiPointer<CombatTargetSelectorFixed>::NiPointer();
template AutoRegisterCombatObject<DiveBombPathController>::~AutoRegisterCombatObject();
template AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::~BSTArray();
template BSTArray<BSPathingGoal, BSScrapArrayAllocator>::~BSTArray();
template BSTDerivedCreator<DiveBombPathController, CombatObjectBase>::~BSTDerivedCreator();
template CombatBehaviorTrackedFlightAction<CombatBehaviorGroundAttack>::~CombatBehaviorTrackedFlightAction();
template CombatBehaviorTrackedFlightAction<CombatBehaviorHover>::~CombatBehaviorTrackedFlightAction();
template CombatBehaviorTrackedFlightAction<CombatBehaviorLand>::~CombatBehaviorTrackedFlightAction();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::~CombatBehaviorTreeNodeCondition();
template CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorHover>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorLand>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template NiPointer<CombatTargetSelectorFixed>::~NiPointer();
template NiPointer<CombatTargetSelectorFixed> & NiPointer<CombatTargetSelectorFixed>::operator=(CombatTargetSelectorFixed *);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>> CombatBehaviorExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>>::operator!();
template Actor *& BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::operator[](unsigned int);
template struct EmitConversion<NiPointer<CombatTargetSelectorFixed>, CombatTargetSelectorFixed *>;
template CombatTargetSelectorFixed * NiPointer<CombatTargetSelectorFixed>::operator->() const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::Abort(CombatBehaviorThread *) const;
template CombatTargetSelectorFixed * NiPointer<CombatTargetSelectorFixed>::Acquire(CombatTargetSelectorFixed *);
template unsigned int BSTArray<BSPathingGoal, BSScrapArrayAllocator>::Add(BSPathingGoal const &);
template unsigned int BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::AddUninitialized();
template unsigned int BSTArray<BSPathingGoal, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::Clear(bool);
template void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::Clear(bool);
template void BSTDerivedCreator<DiveBombPathController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTArray<Actor *, BSTSmallArrayHeapAllocator<1024>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorHover>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorLand>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::Exit(CombatBehaviorThread *) const;
template NiPoint3 const & BSTArray<NiPoint3, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>::GetValue() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>::GetValue() const;
template void CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template unsigned int CombatBehaviorTrackedFlightAction<CombatBehaviorGroundAttack>::QActiveCount();
template unsigned int CombatBehaviorTrackedFlightAction<CombatBehaviorHover>::QActiveCount();
template unsigned int CombatBehaviorTrackedFlightAction<CombatBehaviorLand>::QActiveCount();
template void NiPointer<CombatTargetSelectorFixed>::Release(CombatTargetSelectorFixed *);
template void CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, 8>::Swap(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> *, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> *);
template void CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::Update(CombatBehaviorThread *) const;
template bool CombatBehaviorChildSelector<WeightedRandomChildSelector>::Validate(CombatBehaviorTreeNode const *);
template bool CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Validate(CombatBehaviorTreeNode const *);
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorFunc2<bool (*)(Actor *, Actor *), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, OpNot>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template void ProcessLists::ForHighProcessArray<FindLandingAvoidActorsFunctor>(FindLandingAvoidActorsFunctor &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
