// The inline functions and templates of headers that the original's compiler wrote out for BGSRefAlias.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESContainer;

#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "shared/ai/package.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesfaction.h"

template bool TESForm::InitItemT<BGSVoiceType>(BGSVoiceType *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSVoiceType, TESForm::DefaultFormIDResolver<BGSVoiceType>>(BGSVoiceType *&, unsigned int &, TESForm *);
template SpellItem *&& std::move<SpellItem *&>(SpellItem *&);
template TESFaction *&& std::move<TESFaction *&>(TESFaction *&);
template TESPackage *&& std::move<TESPackage *&>(TESPackage *&);
template BSTArray<SpellItem *, BSTArrayHeapAllocator>::BSTArray<SpellItem *, BSTArrayHeapAllocator>();
template BSTArray<TESFaction *, BSTArrayHeapAllocator>::BSTArray<TESFaction *, BSTArrayHeapAllocator>();
template BSTArray<TESPackage *, BSTArrayHeapAllocator>::BSTArray<TESPackage *, BSTArrayHeapAllocator>();
template BSTArray<SpellItem *, BSTArrayHeapAllocator>::~BSTArray<SpellItem *, BSTArrayHeapAllocator>();
template BSTArray<TESFaction *, BSTArrayHeapAllocator>::~BSTArray<TESFaction *, BSTArrayHeapAllocator>();
template BSTArray<TESPackage *, BSTArrayHeapAllocator>::~BSTArray<TESPackage *, BSTArrayHeapAllocator>();
template BSTTuple<BGSKeyword *, unsigned int> & BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSVoiceType * TESForm::DefaultFormIDResolver<BGSVoiceType>::operator()(unsigned int &);
template unsigned int BSTArray<SpellItem *, BSTArrayHeapAllocator>::Add(SpellItem *&&);
template unsigned int BSTArray<TESFaction *, BSTArrayHeapAllocator>::Add(TESFaction *&&);
template unsigned int BSTArray<TESPackage *, BSTArrayHeapAllocator>::Add(TESPackage *&&);
template unsigned int BSTArray<SpellItem *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESFaction *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESPackage *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<SpellItem *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESFaction *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESPackage *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<SpellItem *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESFaction *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESPackage *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template SpellItem *const & BSTArray<SpellItem *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template TESFaction *const & BSTArray<TESFaction *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void BSTArray<SpellItem *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESFaction *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESPackage *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<SpellItem *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<TESFaction *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<TESPackage *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<SpellItem *, BSTArrayHeapAllocator>::SetAt(unsigned int, SpellItem *const &);
template void BSTArray<TESFaction *, BSTArrayHeapAllocator>::SetAt(unsigned int, TESFaction *const &);
template void BSTArray<TESPackage *, BSTArrayHeapAllocator>::SetAt(unsigned int, TESPackage *const &);
