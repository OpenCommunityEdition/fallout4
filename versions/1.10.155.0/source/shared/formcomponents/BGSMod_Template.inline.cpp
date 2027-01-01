// The inline functions and templates of headers that the original's compiler wrote out for BGSMod_Template.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSMod { namespace Template { class __declspec(dllexport) Items; } }
class __declspec(dllexport) TESFile;
class __declspec(dllexport) TESFullName;
namespace BGSMod { namespace Template { class __declspec(dllexport) Item; } }

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/tesforms/character/bgskeyword.h"

template void BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::ConstructItems<BGSMod::Template::Item *const &>(unsigned int, unsigned int, BGSMod::Template::Item *const &);
template bool TESFile::GetChunkData<unsigned int>(unsigned int &);
template BGSMod::Template::Items * TESForm::GetFormComponentT<BGSMod::Template::Items>();
template BSTArrayConstIterator<BGSMod::Template::Item *>::BSTArrayConstIterator(BGSMod::Template::Item *const *);
template BSTArrayIterator<BGSMod::Template::Item *>::BSTArrayIterator(BGSMod::Template::Item **);
template BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::~BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BGSMod::Template::Item *>::~BSTArrayConstIterator<BGSMod::Template::Item *>();
template BSTArrayIterator<BGSMod::Template::Item *>::~BSTArrayIterator<BGSMod::Template::Item *>();
template bool BSTArrayConstIterator<BGSMod::Template::Item *>::operator!=(BSTArrayConstIterator<BGSMod::Template::Item *> const &) const;
template BGSMod::Template::Item *& BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BGSKeyword *, unsigned int> const & BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BGSMod::Template::Item *& BSTArrayIterator<BGSMod::Template::Item *>::operator*() const;
template BSTArrayIterator<BGSMod::Template::Item *> & BSTArrayIterator<BGSMod::Template::Item *>::operator++();
template unsigned int BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::Add(BGSMod::Template::Item *const &);
template unsigned int BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<BGSMod::Template::Item *> BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSMod::Template::Item *> BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::end();
