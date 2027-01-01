// The inline functions and templates of headers that the original's compiler wrote out for TaskQueueInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RagdollSystemUtils { struct __declspec(dllexport) AddRagdollToWorldFunctor; }
class __declspec(dllexport) BSPackedTaskQueue;
class __declspec(dllexport) TaskQueueInterface;
class __declspec(dllexport) NiSwitchNode;

#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bspackedtaskqueue.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"
#include "shared/animation/ragdollsystemutils.h"
#include "shared/misc/vatseffectcontrol.h"

template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>>();
template BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>(NiPointer<NiNode> const &, NiPointer<NiNode> const &);
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>::~BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>>();
template BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::~BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>();
template NiPointer<BSTextureSet> & NiPointer<BSTextureSet>::operator=(BSTextureSet *);
template BSTextureSet * NiPointer<BSTextureSet>::Acquire(BSTextureSet *);
template BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy> *) const;
template VatsEffectTarget * BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template bool BSTCommonScrapHeapMessageQueue<BSPackedTask>::QEmpty() const;
template NiPointer<NiNode> const & BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>::QKey() const;
template NiPointer<NiNode> const & BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::QKey() const;
template NiPointer<NiNode> const & BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>::QValue() const;
template NiPointer<NiNode> const & BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::QValue() const;
template void NiPointer<BSTextureSet>::Release(BSTextureSet *);
template void BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>::SetValue(NiPointer<NiNode> const &);
template void BSTSetKeyValuePolicy<NiPointer<NiNode>, NiPointer<NiNode>>::SetValue(NiPointer<NiNode> const &);
