// The inline functions and templates of headers that the original's compiler wrote out for DebugTextActor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) ModelReferenceEffect;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) AIProcess;
class __declspec(dllexport) ActorValue;
#endif

#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aiprocess.h"
#include "game/magic/modelreferenceeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#endif

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::Add<NiPointer<BGSAttackData>, unsigned int>(NiPointer<BGSAttackData>, unsigned int);
template unsigned int ArrayPartitionRecursive<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, int (*)(BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &, BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &), BSScrapArrayAllocator>(BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator> &, int (*const &)(BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &, BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, int (*)(BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &, BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &), BSScrapArrayAllocator>(BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator> &, int (*const &)(BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &, BSTTuple<NiPointer<BGSAttackData>, unsigned int> const &), unsigned int, unsigned int);
template void BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::ConstructItems<BGSHeadPart const *const &>(unsigned int, unsigned int, BGSHeadPart const *const &);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::ConstructItems<NiPointer<BGSAttackData>, unsigned int>(unsigned int, unsigned int, NiPointer<BGSAttackData>, unsigned int);
template unsigned int Find<InteractionUtils::InteractionCombatData, bool (InteractionUtils::InteractionCombatData const &, BSFixedString const &), BSScrapArrayAllocator, BSFixedString>(BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator> const &, BSFixedString const &, unsigned int, bool (&)(InteractionUtils::InteractionCombatData const &, BSFixedString const &));
template BSScrapArray<BGSHeadPart const *>::BSScrapArray();
template BSScrapArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>>::BSScrapArray();
template BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BGSHeadPart const *>::BSTArrayConstIterator(BGSHeadPart const *const *);
template BSTArrayIterator<BGSHeadPart const *>::BSTArrayIterator(BGSHeadPart const **);
template BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSHeadPart const *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSHeadPart const *>::~BSTArrayIterator();
template BSTTuple<NiPointer<BGSAttackData>, unsigned int>::~BSTTuple();
template bool BSTArrayConstIterator<BGSHeadPart const *>::operator!=(BSTArrayConstIterator<BGSHeadPart const *> const &) const;
template BGSHeadPart const *& BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTTuple<NiPointer<BGSAttackData>, unsigned int> & BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template ModelReferenceEffect * NiPointer<ModelReferenceEffect>::operator->() const;
template TESObjectWEAP const & BGSObjectInstanceT<TESObjectWEAP>::operator*() const;
template BGSHeadPart const *& BSTArrayIterator<BGSHeadPart const *>::operator*() const;
template BSTArrayIterator<BGSHeadPart const *> & BSTArrayIterator<BGSHeadPart const *>::operator++();
template unsigned int BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::Add(BGSHeadPart const *const &);
template unsigned int BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int>, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<BGSHeadPart const *> BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSHeadPart const *> BSTArray<BGSHeadPart const *, BSScrapArrayAllocator>::end();
#endif
