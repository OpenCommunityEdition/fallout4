// The inline functions and templates of headers that the original's compiler wrote out for BSTextureStreamer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSTextureStreamer { struct __declspec(dllexport) TextureModifyBatch; }

#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/bstexturestreamer.h"
#include "bsmain/bstexturestreamertypes.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSSwap<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *>(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *&, BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *&);
template void BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> const &);
template void BSResource::Replicate<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> &, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> const &);
template BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *&& std::move<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *&>(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *&);
template BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> const *);
template BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> &&);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTAtomicValue<unsigned int>::operator++(int);
template unsigned int BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSetBase<BSTSetTraits<BSResource::ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::AddElementUnique(BSResource::ID const &);
template unsigned int BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSResource::EntryDB<BSTextureDB::DBTraits>::Cancel(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> &);
template void BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSetBase<BSTSetTraits<BSResource::ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> const *);
template BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::GetPtr() const;
template unsigned int BSResource::EntryDB<BSTextureDB::DBTraits>::PriorityToResourcePriority(unsigned int) const;
template unsigned int BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>>::PriorityToResourcePriority(unsigned int) const;
template unsigned int BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::QActiveCount(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode const *);
template struct Emit<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & (NiTexture::*)(), &NiTexture::QStream>;
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::RemoveAt(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::SetActiveCount(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl(BSResource::ID const &, BSResource::ID const &);
template bool BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::TryInsertAt(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> const &, unsigned int);

#ifdef BETAVERSION
template BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode const * BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::QLeafNode(void const *);
#endif
