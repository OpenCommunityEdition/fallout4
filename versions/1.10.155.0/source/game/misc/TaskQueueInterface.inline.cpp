// The inline functions and templates of headers that the original's compiler wrote out for TaskQueueInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RagdollSystemUtils { struct __declspec(dllexport) AddRagdollToWorldFunctor; }
namespace RagdollSystemUtils { struct __declspec(dllexport) SetPhysicsWorldFunctor; }
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) BSPackedTaskQueue;
class __declspec(dllexport) TaskQueueInterface;
class __declspec(dllexport) ShaderReferenceEffect;
class __declspec(dllexport) NiSwitchNode;

#include "bsanimation/bsanimationgraphmanager.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bspackedtaskqueue.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/processlists.h"
#include "game/magic/shaderreferenceeffect.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/misc/vatseffectcontrol.h"

template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::AddRagdollToWorldFunctor>(RagdollSystemUtils::AddRagdollToWorldFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::AddRagdollToWorldFunctor>(RagdollSystemUtils::AddRagdollToWorldFunctor &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::SetPhysicsWorldFunctor>(RagdollSystemUtils::SetPhysicsWorldFunctor &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::SetPhysicsWorldFunctor>(RagdollSystemUtils::SetPhysicsWorldFunctor &);
template void ProcessLists::ForHighProcessArray<bool (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &)>(bool (&)(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &)) const;
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(unsigned int);
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *, NiPointer<NiNode> const &, NiPointer<NiNode> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::BSTSetKeyValuePolicy(NiPointer<NiNode> const &, NiPointer<NiNode> const &);
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::~BSTSetKeyValuePolicy();
template NiPointer<BSTextureSet> & NiPointer<BSTextureSet>::operator=(BSTextureSet *);
template BSTextureSet * NiPointer<BSTextureSet>::Acquire(BSTextureSet *);
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy> *) const;
template VatsEffectTarget * BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template bool BSTCommonScrapHeapMessageQueue<BSPackedTask>::QEmpty() const;
template NiPointer<NiNode> const & BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>::QKey() const;
template NiPointer<NiNode> const & BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::QKey() const;
template NiPointer<NiNode> const & BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>::QValue() const;
template NiPointer<NiNode> const & BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::QValue() const;
template void NiPointer<BSTextureSet>::Release(BSTextureSet *);
template void BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, ::BSTSetKeyValuePolicy>::SetValue(NiPointer<NiNode> const &);
template void BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::SetValue(NiPointer<NiNode> const &);
