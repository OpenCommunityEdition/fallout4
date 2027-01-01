// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorAcquire.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatAcquireObject;
class __declspec(dllexport) CombatBehaviorAcquireFurniture;
class __declspec(dllexport) CombatBehaviorAcquireItem;
class __declspec(dllexport) CombatBehaviorRepeat;
class __declspec(dllexport) CombatBehaviorContextAcquireObject;
class __declspec(dllexport) CombatAcquireSearchDebugData;
class __declspec(dllexport) BGSLoadedReferenceCollection;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) FindObjectIterator;

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehavioracquire.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatutilities.h"
#include "game/misc/actorutils.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/aitimer.h"
#include "game/gameenums.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>> CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>>::operator==<bool>(bool const &);
template struct EmitConversion<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>, CombatAcquireObject>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>, CombatAcquireObject>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>, bool>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>, bool>;
template struct EmitConversion<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>, bool>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>, bool>;
template unsigned int BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::Add<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float);
template unsigned int BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::Add<CombatAcquireObject, CombatAcquireObject, float>(CombatAcquireObject, CombatAcquireObject, float);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireFurniture>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY, CombatBehaviorAcquireResource::FLAGS>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &, CombatBehaviorAcquireResource::FLAGS const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextAcquireObject>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFindObject>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFollowPath>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat, float>(float const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorUseTurret>();
template bool OpEquals::Apply<unsigned int, CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool>(CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()> const &, bool const &);
template void ArrayQuickSortRecursive<CombatBehaviorFindObject::ObjectData, ArrayQuickSortFunctor<CombatBehaviorFindObject::ObjectData>, BSTArrayHeapAllocator>(BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator> &, ArrayQuickSortFunctor<CombatBehaviorFindObject::ObjectData> const &, unsigned int, unsigned int);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>, CombatHandlePtrProxy<Actor>>(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &, CombatHandlePtrProxy<Actor> const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<CombatHandlePtr<Actor>, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>>(CombatHandlePtr<Actor> const &, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> const &);
template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<BGSWorldLocation, BGSWorldLocation>(BGSWorldLocation const &, BGSWorldLocation const &);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>(unsigned int, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float);
template void BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::ConstructItems<CombatAcquireObject, CombatAcquireObject, float>(unsigned int, unsigned int, CombatAcquireObject, CombatAcquireObject, float);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextAcquireObject>();
template CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>> CombatBehaviorTree::CreateExpression<AIProcess, bool (AIProcess::*)() const>(bool (AIProcess::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>(NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)());
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>(bool (CombatBehaviorContextAcquireObject::*)());
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>(CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>(bool (CombatBehaviorContextAcquireObject::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY, CombatBehaviorAcquireResource::FLAGS>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &, CombatBehaviorAcquireResource::FLAGS const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFindObject>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorRepeat, float>(float const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorUseTurret>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorAcquireFurniture>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorAcquireItem>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextAcquireObject>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFindObject>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFollowPath>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorUseTurret>();
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ActorUtils::ArmorRatingVisitor>(ActorUtils::ArmorRatingVisitor &) const;
template void BGSInventoryList::ForEach<ActorUtils::ArmorRatingVisitor>(ActorUtils::ArmorRatingVisitor &) const;
template void TESObjectREFR::ForEachInventoryItem<ActorUtils::ArmorRatingVisitor>(ActorUtils::ArmorRatingVisitor &, bool) const;
template struct Emit<AIProcess * (*)(), &CombatBehaviorController::GetClass<class AIProcess>>;
template CombatBehaviorContextAcquireObject * CombatBehaviorController::GetClass<CombatBehaviorContextAcquireObject>();
template CombatBehaviorAcquireFurniture * CombatBehaviorStack::GetObjectA<CombatBehaviorAcquireFurniture>(unsigned int) const;
template CombatBehaviorAcquireItem * CombatBehaviorStack::GetObjectA<CombatBehaviorAcquireItem>(unsigned int) const;
template CombatBehaviorContextAcquireObject * CombatBehaviorStack::GetObjectA<CombatBehaviorContextAcquireObject>(unsigned int) const;
template CombatBehaviorContextAcquireObject * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextAcquireObject>() const;
template CombatBehaviorContextAcquireObject * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextAcquireObject>() const;
template CombatBehaviorFindObject * CombatBehaviorStack::GetObjectA<CombatBehaviorFindObject>(unsigned int) const;
template CombatBehaviorFollowPath * CombatBehaviorStack::GetObjectA<CombatBehaviorFollowPath>(unsigned int) const;
template CombatBehaviorUseTurret * CombatBehaviorStack::GetObjectA<CombatBehaviorUseTurret>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorAcquireFurniture>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorAcquireFurniture>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorAcquireItem>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorAcquireItem>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextAcquireObject>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextAcquireObject>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFindObject>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFindObject>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFollowPath>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFollowPath>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorUseTurret>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorUseTurret>();
template void QuickSort<CombatBehaviorFindObject::ObjectData, ArrayQuickSortFunctor<CombatBehaviorFindObject::ObjectData>, BSTArrayHeapAllocator>(BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator> &, ArrayQuickSortFunctor<CombatBehaviorFindObject::ObjectData> const &);
template void QuickSort<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>(BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator> &);
template AutoRegisterCombatObject<CombatAcquireSearchDebugData>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::BSTArray();
template BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::BSTDerivedCreator();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>::CombatBehaviorBinaryExpression(CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()> const &, bool const &);
template CombatBehaviorContext<CombatBehaviorContextAcquireObject>::CombatBehaviorContext();
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const> const &);
template CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>::CombatBehaviorMemberFunc(bool (AIProcess::*)() const);
template CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>::CombatBehaviorMemberFunc(NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)());
template CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>::CombatBehaviorMemberFunc(bool (CombatBehaviorContextAcquireObject::*)());
template CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>::CombatBehaviorMemberFunc(CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const);
template CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>::CombatBehaviorMemberFunc(bool (CombatBehaviorContextAcquireObject::*)() const);
template CombatBehaviorStaticBlackboard<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>> const &, bool);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>> const &, bool);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>>::CombatBehaviorTreeNodeObject1(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>> const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>>::CombatBehaviorTreeNodeObject1(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>> const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>::CombatBehaviorTreeNodeObject1(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>> const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>::CombatBehaviorTreeNodeObject1(float const &);
template CombatBehaviorTreeNodeObject3<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY, CombatBehaviorAcquireResource::FLAGS>::CombatBehaviorTreeNodeObject3(BSFixedString const &, CombatBehaviorResource::PRIORITY const &, CombatBehaviorAcquireResource::FLAGS const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>> const &, CombatBehaviorTreeNode *);
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>::CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template NiPointer<CombatPath>::NiPointer(NiPointer<CombatPath> const &);
template AutoRegisterCombatObject<CombatAcquireSearchDebugData>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::~BSTArray();
template BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::~BSTDerivedCreator();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextAcquireObject>::~CombatBehaviorContext();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject3<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY, CombatBehaviorAcquireResource::FLAGS>::~CombatBehaviorTreeNodeObject3();
template CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>::~CombatBehaviorTreeValueNodeT();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template CombatAcquireSearchDebugData::ObjectData & BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatAcquireSearchDebugData::ObjectData const & BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatBehaviorFindObject::ObjectData & BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatBehaviorFindObject::ObjectData const & BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::Abort(CombatBehaviorThread *) const;
template unsigned int BSTArray<float, BSScrapArrayAllocator>::Add(float const &);
template unsigned int BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::AddUninitialized();
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, CombatAcquireObject const & (CombatBehaviorContextAcquireObject::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject3<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY, CombatBehaviorAcquireResource::FLAGS>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Fail();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template FindObjectIterator::ObjectData const & BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template CombatBehaviorFindObject::ObjectData const & BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>::GetBuffer() const;
template CombatBehaviorContextAcquireObject * CombatBehaviorContext<CombatBehaviorContextAcquireObject>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::GetClassType();
template CombatBehaviorContextAcquireObject * CombatBehaviorContext<CombatBehaviorContextAcquireObject>::GetContext();
template CombatBehaviorContextAcquireObject * CombatBehaviorContextChild<CombatBehaviorContextAcquireObject, CombatBehaviorAction>::GetContext() const;
template InteractionUtils::EntryPoint & BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::GetFirst();
template InteractionUtils::MarkerData & BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::GetFirst();
template CombatBehaviorFindObject::ObjectData & BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::GetFirst();
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorContextAcquireObject>::GetObjectExtraSize();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>::GetValue() const;
template bool BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void CombatBehaviorContext<CombatBehaviorContextAcquireObject>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>>::QInstance();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>::QMemberSize() const;
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (CombatAcquireObject::*)() const, &CombatAcquireObject::QRef>;
template struct Emit<NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)(), &CombatBehaviorContextAcquireObject::RetrievePath>;
template void CombatBehaviorContext<CombatBehaviorContextAcquireObject>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template bool BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<CombatBehaviorFindObject::ObjectData, 104>::Swap(CombatBehaviorFindObject::ObjectData *, CombatBehaviorFindObject::ObjectData *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::Update(CombatBehaviorThread *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatAcquireSearchDebugData>>, BSTArrayHeapAllocator>::Add<float, NiPointer<CombatAcquireSearchDebugData>>(float, NiPointer<CombatAcquireSearchDebugData>);
template unsigned int BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::Add<CombatAcquireObject, CombatAcquireObject, float, ACQUIRE_RESULT>(CombatAcquireObject, CombatAcquireObject, float, ACQUIRE_RESULT);
template void BSTArray<NiPointer<CombatAcquireSearchDebugData>, BSScrapArrayAllocator>::ConstructItems<NiPointer<CombatAcquireSearchDebugData> const &>(unsigned int, unsigned int, NiPointer<CombatAcquireSearchDebugData> const &);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatAcquireSearchDebugData>>, BSTArrayHeapAllocator>::ConstructItems<float, NiPointer<CombatAcquireSearchDebugData>>(unsigned int, unsigned int, float, NiPointer<CombatAcquireSearchDebugData>);
template void BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::ConstructItems<CombatAcquireObject, CombatAcquireObject, float, ACQUIRE_RESULT>(unsigned int, unsigned int, CombatAcquireObject, CombatAcquireObject, float, ACQUIRE_RESULT);
template BSScrapArray<NiPointer<CombatAcquireSearchDebugData>>::BSScrapArray();
template BSTArray<NiPointer<CombatAcquireSearchDebugData>, BSScrapArrayAllocator>::BSTArray();
template BSTTuple<AITimeStamp, NiPointer<CombatAcquireSearchDebugData>>::BSTTuple(AITimeStamp const &, NiPointer<CombatAcquireSearchDebugData> const &);
template BSScrapArray<NiPointer<CombatAcquireSearchDebugData>>::~BSScrapArray();
template BSTArray<NiPointer<CombatAcquireSearchDebugData>, BSScrapArrayAllocator>::~BSTArray();
template unsigned int BSTArray<NiPointer<CombatAcquireSearchDebugData>, BSScrapArrayAllocator>::Add(NiPointer<CombatAcquireSearchDebugData> const &);
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatAcquireSearchDebugData>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<CombatAcquireSearchDebugData>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<NiPointer<CombatAcquireSearchDebugData>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatAcquireSearchDebugData>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (*)(), &CombatBehaviorAccessors::GetAttackerHandle>;
template BSTTuple<AITimeStamp, NiPointer<CombatAcquireSearchDebugData>> & BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatAcquireSearchDebugData>>, BSTArrayHeapAllocator>::GetLast();
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatAcquireSearchDebugData>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatAcquireSearchDebugData>>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) CombatAcquireSearchDebugData::ObjectData(); }
#pragma inline_depth()
