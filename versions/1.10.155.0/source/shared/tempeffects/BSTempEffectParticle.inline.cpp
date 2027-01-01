// The inline functions and templates of headers that the original's compiler wrote out for BSTempEffectParticle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) NiPSysGravityModifier;
class __declspec(dllexport) BSTempEffectParticle;

#include "bscore/bscoretypes.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bsmain/bsmodeldb.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/niparticle/nipsysgravitymodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "shared/tempeffects/bstempeffectparticle.h"
#include "shared/tempeffects/bstempeffectparticle.local.h"

template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, NiAVObject *const &, NiAVObject *const &, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(NiAVObject *const &, NiAVObject *const &, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSResource::Replicate<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &);
template bool BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(NiAVObject *const &, NiAVObject *const &, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTBTree<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiAVObject *, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiAVObject *, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>();
template BSTScrapSet<NiAVObject *>::BSTScrapSet<NiAVObject *>();
template NiPointer<BGSParticleObjectCloneTask>::NiPointer<BGSParticleObjectCloneTask>();
template BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<NiAVObject *>::Entry::Entry(BSTScrapSet<NiAVObject *>::Entry const &);
template BSTScrapSet<NiAVObject *>::Entry::Entry();
template BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTree<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiAVObject *, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiAVObject *, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>();
template BSTScrapSet<NiAVObject *>::~BSTScrapSet<NiAVObject *>();
template NiPointer<BGSParticleObjectCloneTask>::~NiPointer<BGSParticleObjectCloneTask>();
template BSTScrapSet<NiAVObject *>::Entry::~Entry();
template BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template NiPointer<BGSParticleObjectCloneTask> & NiPointer<BGSParticleObjectCloneTask>::operator=(BGSParticleObjectCloneTask *);
template BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(NiAVObject *const &);
template BSTScrapSet<NiAVObject *>::Entry const & BSTScrapSet<NiAVObject *>::Entry::operator=(BSTScrapSet<NiAVObject *>::Entry const &);
template BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(NiAVObject *const &);
template BGSParticleObjectCloneTask * NiPointer<BGSParticleObjectCloneTask>::operator->() const;
template BSContainer::ForEachResult BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(NiAVObject *const &, NiAVObject *const &);
template BGSParticleObjectCloneTask * NiPointer<BGSParticleObjectCloneTask>::Acquire(BGSParticleObjectCloneTask *);
template bool BSTScrapSet<NiAVObject *>::AddElement(NiAVObject *const &);
template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template unsigned int NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::GetSize() const;
template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template NiAVObject *const & BSTScrapSet<NiAVObject *>::Entry::QKey() const;
template BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template NiAVObject *const & BSTScrapSet<NiAVObject *>::Entry::QValue() const;
template void NiPointer<BGSParticleObjectCloneTask>::Release(BGSParticleObjectCloneTask *);
template void BSTScrapSet<NiAVObject *>::Entry::Set(NiAVObject *const &, NiAVObject *const &);
template bool BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiAVObject *, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(NiAVObject *const &, NiAVObject *const &);
template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScrapSet<NiAVObject *>::Entry::SetValue(NiAVObject *const &);
template void BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);

#ifdef BETAVERSION
template bool BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(NiAVObject *const &, NiAVObject *const &);
#endif
