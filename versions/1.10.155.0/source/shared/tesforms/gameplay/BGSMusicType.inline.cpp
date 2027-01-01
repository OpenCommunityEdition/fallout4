// The inline functions and templates of headers that the original's compiler wrote out for BGSMusicType.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSIMusicType;
class __declspec(dllexport) BGSMusicType;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmusic/bsimusictrack.h"
#include "bsmusic/bsimusictype.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsmusictrackformwrapper.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESForm::InitItemT<BGSMusicTrackFormWrapper>(BGSMusicTrackFormWrapper *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSMusicTrackFormWrapper, TESForm::DefaultFormIDResolver<BGSMusicTrackFormWrapper>>(BGSMusicTrackFormWrapper *&, unsigned int &, TESForm *);
template bool IsInArray<unsigned int, ArrayEqualFunctor<unsigned int, unsigned int>, BSScrapArrayAllocator, unsigned int>(BSTArray<unsigned int, BSScrapArrayAllocator> const &, unsigned int const &, ArrayEqualFunctor<unsigned int, unsigned int> const &);
template bool IsInArray<unsigned int, BSScrapArrayAllocator, unsigned int>(BSTArray<unsigned int, BSScrapArrayAllocator> const &, unsigned int const &);
template void Shuffle<unsigned int, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> &);
template BSTArrayConstIterator<unsigned int>::BSTArrayConstIterator(BSTArrayConstIterator<unsigned int> const &);
template BSTArrayIterator<unsigned int>::BSTArrayIterator(BSTArrayIterator<unsigned int> const &);
template ConcreteFormFactory<BGSMusicType, 113>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSMusicType, 113>::~ConcreteFormFactory<BGSMusicType, 113>();
template ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::~ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>();
template BSTArrayIterator<unsigned int> const & BSTArrayIterator<unsigned int>::operator=(BSTArrayIterator<unsigned int> const &);
template BGSMusicTrackFormWrapper * TESForm::DefaultFormIDResolver<BGSMusicTrackFormWrapper>::operator()(unsigned int &);
template void BSTArray<BSIMusicTrack *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<BGSMusicType, 113>::GetFormID() const;
template char const * ConcreteFormFactory<BGSMusicType, 113>::GetFormName() const;
template unsigned int BSTArray<unsigned int, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<unsigned int>);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::GetObjectType() const;
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<unsigned int>);
template bool BSTArray<BSIMusicTrack *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
