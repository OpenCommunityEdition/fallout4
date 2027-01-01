// The inline functions and templates of headers that the original's compiler wrote out for BGSMusicTrackFormWrapper.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSIMusicTrack;

#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bsmusic/bsimusictrack.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsmusictrackformwrapper.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIMusicTrack> const *, 8, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<IBSTCreator<BSIMusicTrack> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<BSIMusicTrack> const *&) const;
template ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSMusicTrackFormWrapper, 120, 77, 8>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSMusicTrackFormWrapper, 120, 77, 8>::~ConcreteObjectFormFactory();
template BSIMusicTrack * BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>::Create(unsigned int const &);
template void BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>::Destroy(unsigned int const &, BSIMusicTrack const *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<BSIMusicTrack> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIMusicTrack> const *, 8, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSIMusicTrack> const *>>>::GetAt(unsigned int const &, IBSTCreator<BSIMusicTrack> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIMusicTrack> const *, 8, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIMusicTrack> const *, 8, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, IBSTCreator<BSIMusicTrack> const *&) const;
template IBSTCreator<BSIMusicTrack> const * BSTFactoryManager<unsigned int, IBSTCreator<BSIMusicTrack>, 8, ::BSTSingletonImplicit>::GetFactory(unsigned int const &);
template ENUM_FORM_ID ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::GetFormID() const;
template char const * ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSMusicTrackFormWrapper, 120, 77, 8>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSMusicTrackFormWrapper, 120, 77, 8>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSMusicTrackFormWrapper, 120, 77, 8>::GetObjectType() const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIMusicTrack> const *, 8, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSIMusicTrack> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
