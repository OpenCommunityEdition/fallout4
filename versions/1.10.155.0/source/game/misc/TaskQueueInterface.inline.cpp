// The inline functions and templates of headers that the original's compiler wrote out for TaskQueueInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RagdollSystemUtils { struct __declspec(dllexport) AddRagdollToWorldFunctor; }
namespace RagdollSystemUtils { struct __declspec(dllexport) SetPhysicsWorldFunctor; }
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) BSPackedTaskQueue;
class __declspec(dllexport) TaskQueueInterface;
class __declspec(dllexport) ShaderReferenceEffect;
class __declspec(dllexport) NiSwitchNode;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bspackedtaskqueue.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/processlists.h"
#include "game/magic/shaderreferenceeffect.h"
#include "game/misc/taskqueueinterface.h"
#include "game/misc/taskqueueinterface.local.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/vatseffectcontrol.h"
#ifdef BETAVERSION
#include "shared/facegen/bsfacegenmanager.h"
#endif

template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::AddRagdollToWorldFunctor>(RagdollSystemUtils::AddRagdollToWorldFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::AddRagdollToWorldFunctor>(RagdollSystemUtils::AddRagdollToWorldFunctor &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::SetPhysicsWorldFunctor>(RagdollSystemUtils::SetPhysicsWorldFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::SetPhysicsWorldFunctor>(RagdollSystemUtils::SetPhysicsWorldFunctor &);
template void ProcessLists::ForHighProcessArray<bool (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &)>(bool (&)(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &)) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<NiPointer<NiNode>>(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> const *, unsigned int, NiPointer<NiNode> const &, NiPointer<NiNode> &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (NiPointer<NiNode> const &, NiPointer<NiNode> const &)>(void (&)(NiPointer<NiNode> const &, NiPointer<NiNode> const &), bool);
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(unsigned int);
template BSTScatterTable<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *, NiPointer<NiNode> const &, NiPointer<NiNode> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTSet<NiPointer<NiNode>, NiNodeSetHashPolicy>::BSTSet(unsigned int);
template BSTSetBase<BSTSetTraits<NiPointer<NiNode>, NiNodeSetHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase(unsigned int);
template BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::BSTSetKeyValuePolicy(NiPointer<NiNode> const &, NiPointer<NiNode> const &);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTScatterTable<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<NiPointer<NiNode>, NiNodeSetHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::~BSTSetKeyValuePolicy();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template NiPointer<BSTextureSet> & NiPointer<BSTextureSet>::operator=(BSTextureSet *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(NiPointer<NiNode> const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template BSTextureSet * NiPointer<BSTextureSet>::Acquire(BSTextureSet *);
template bool BSTSetBase<BSTSetTraits<NiPointer<NiNode>, NiNodeSetHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(NiPointer<NiNode> const &);
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTSetBase<BSTSetTraits<NiPointer<NiNode>, NiNodeSetHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *, NiPointer<NiNode> const &, NiPointer<NiNode> const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> const *, unsigned int, NiPointer<NiNode> const &) const;
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> const *);
template VatsEffectTarget * BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(NiPointer<NiNode> const &, NiPointer<NiNode> const &);
template bool BSTCommonScrapHeapMessageQueue<BSPackedTask>::QEmpty() const;
template NiPointer<NiNode> const & BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>::QKey() const;
template NiPointer<NiNode> const & BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::QKey() const;
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template NiPointer<NiNode> const & BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>::QValue() const;
template NiPointer<NiNode> const & BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::QValue() const;
template void NiPointer<BSTextureSet>::Release(BSTextureSet *);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::RoundUp(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>::SetValue(NiPointer<NiNode> const &);
template void BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::SetValue(NiPointer<NiNode> const &);

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> const *, unsigned int);
#endif
