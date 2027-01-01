// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureSandbox.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureSandbox;
class __declspec(dllexport) SandBoxTarget;
class __declspec(dllexport) BGSIdleMarker;
class __declspec(dllexport) SandboxFurnitureInfo;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BSPathingLocation;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BSPathingStart;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) BGSVisitProceduresInitActorLocation;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbinaryheap.h"
#include "bscore/bstpriorityqueue.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsproceduresandbox.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgsscenefiller.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsidlemarker.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#ifdef BETAVERSION
#include "bscore/bstscattertable.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
template unsigned int BSTArray<int, BSScrapArrayAllocator>::Add<unsigned int>(unsigned int);
template unsigned int AddUnique<SandBoxTarget, BSTArrayHeapAllocator>(BSTArray<SandBoxTarget, BSTArrayHeapAllocator> &, SandBoxTarget const &);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<unsigned int, float> const &>(unsigned int, unsigned int, BSTTuple<unsigned int, float> const &);
template void BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::ConstructItems<SandBoxTarget const &>(unsigned int, unsigned int, SandBoxTarget const &);
template void BSTArray<int, BSScrapArrayAllocator>::ConstructItems<unsigned int>(unsigned int, unsigned int, unsigned int);
template unsigned int Find<SandBoxTarget, ArrayEqualFunctor<SandBoxTarget, SandBoxTarget>, BSTArrayHeapAllocator, SandBoxTarget>(BSTArray<SandBoxTarget, BSTArrayHeapAllocator> const &, SandBoxTarget const &, unsigned int, ArrayEqualFunctor<SandBoxTarget, SandBoxTarget> const &);
template unsigned int Find<SandBoxTarget, BSTArrayHeapAllocator, SandBoxTarget>(BSTArray<SandBoxTarget, BSTArrayHeapAllocator> const &, SandBoxTarget const &);
template SandboxFurnitureInfo && std::move<SandboxFurnitureInfo &>(SandboxFurnitureInfo &);
template AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::BGSProcedureTyped();
template BSScrapArray<int>::BSScrapArray(unsigned int);
template BSTArray<int, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::BSTArray();
template BSTBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTArrayHeapAllocator>::BSTBinaryHeap(unsigned int);
template BSTDefaultBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>>::BSTDefaultBinaryHeap(unsigned int);
template BSTDerivedCreator<BGSProcedureSandbox, IProcedure>::BSTDerivedCreator();
template BSTPriorityQueue<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, ::BSTDefaultBinaryHeap>::BSTPriorityQueue(unsigned int);
template BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTTuple<unsigned int, float>::BSTTuple(unsigned int const &, float const &);
template BSTTuple<unsigned int, float>::BSTTuple(BSTTuple<unsigned int, float> const &);
template BSTTuple<unsigned int, float>::BSTTuple();
template TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>::SecondObjectGreaterThanOperator();
template AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::~BGSProcedureTyped();
template BSTArray<int, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::~BSTArray();
template BSTBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTArrayHeapAllocator>::~BSTBinaryHeap();
template BSTDefaultBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>>::~BSTDefaultBinaryHeap();
template BSTDerivedCreator<BGSProcedureSandbox, IProcedure>::~BSTDerivedCreator();
template BSTTuple<unsigned int, float> & BSTTuple<unsigned int, float>::operator=(BSTTuple<unsigned int, float> const &);
template int & BSTArray<int, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, float> & BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::operator[](unsigned int);
template InteractionUtils::EntryPoint & BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::operator[](unsigned int);
template BSPathingStart & BSTArray<BSPathingStart, BSTArrayHeapAllocator>::operator[](unsigned int);
template SandBoxTarget & BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::operator[](unsigned int);
template SandBoxTarget const & BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template SandboxFurnitureInfo & BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template SandboxFurnitureInfo const & BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<SandBoxTarget, SandBoxTarget>::operator()(SandBoxTarget const &, SandBoxTarget const &) const;
template bool TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>::operator()(BSTTuple<unsigned int, float> const &, BSTTuple<unsigned int, float> const &) const;
template unsigned int BSTArray<int, BSScrapArrayAllocator>::Add(int &&);
template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::Add(BSTTuple<unsigned int, float> const &);
template unsigned int BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::Add(SandBoxTarget const &);
template unsigned int BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::Add(SandboxFurnitureInfo &&);
template unsigned int BSTArray<int, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<int, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::Clear(bool);
template IProcedure * BSTDerivedCreator<BGSProcedureSandbox, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureSandbox, IProcedure>::Destroy(IProcedure const *) const;
template void BSTArray<int, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTTuple<unsigned int, float> const & BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::GetParamRequired(unsigned int) const;
template bool BSTArray<int, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template bool BSTPriorityQueue<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, ::BSTDefaultBinaryHeap>::Push(BSTTuple<unsigned int, float> const &);
template bool BSTBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTArrayHeapAllocator>::PushImpl(BSTTuple<unsigned int, float> const &);
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BGSSceneFillerSingleton & BSTSingletonSDM<BGSSceneFillerSingleton, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSSceneFillerSingleton & BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>::QInstance();
template BGSSceneFillerSingleton *& BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>>>::QInstancePtr();
template unsigned int BSTPriorityQueue<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, ::BSTDefaultBinaryHeap>::QSize() const;
template unsigned int BSTBinaryHeap<BSTTuple<unsigned int, float>, TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float>, BSTArrayHeapAllocator>::QSizeImpl() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QTypeS();
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::RemoveLast();
template void BSTTuple<unsigned int, float>::Set(BSTTuple<unsigned int, float> const &);
template bool BSTArray<SandBoxTarget, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTTuple<unsigned int, float>, 8>::Swap(BSTTuple<unsigned int, float> *, BSTTuple<unsigned int, float> *);
template struct Emit<BGSSandbox::PROCEDURE (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::GetSandboxProcedure>;
template struct Emit<bool (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::QAllowEating>;
template struct Emit<bool (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::QAllowIdleMarkers>;
template struct Emit<bool (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::QAllowOtherFurniture>;
template struct Emit<bool (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::QAllowSitting>;
template struct Emit<bool (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::QAllowSleeping>;
template struct Emit<bool (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::QAllowWandering>;
template struct Emit<bool (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::QUseOwnedOnly>;
template struct Emit<void (BGSProcedureSandboxExecState::*)(bool), &BGSProcedureSandboxExecState::SetAllowEating>;
template struct Emit<void (BGSProcedureSandboxExecState::*)(bool), &BGSProcedureSandboxExecState::SetAllowIdleMarkers>;
template struct Emit<void (BGSProcedureSandboxExecState::*)(bool), &BGSProcedureSandboxExecState::SetAllowOtherFurniture>;
template struct Emit<void (BGSProcedureSandboxExecState::*)(bool), &BGSProcedureSandboxExecState::SetAllowSitting>;
template struct Emit<void (BGSProcedureSandboxExecState::*)(bool), &BGSProcedureSandboxExecState::SetAllowSleeping>;
template struct Emit<void (BGSProcedureSandboxExecState::*)(bool), &BGSProcedureSandboxExecState::SetAllowWandering>;

#ifdef BETAVERSION
template struct Emit<BGSSandbox::ACTIVITY (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::GetSandboxActivity>;
template struct Emit<float (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::GetSandboxActivityDuration>;
template struct Emit<float (BGSProcedureSandboxExecState::*)() const, &BGSProcedureSandboxExecState::GetSandboxActivityStartTime>;
#endif
