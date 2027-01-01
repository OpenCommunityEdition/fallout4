// The inline functions and templates of headers that the original's compiler wrote out for BSTextureArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { class __declspec(dllexport) Renderer; }

#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstsingleton.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/bstexturearray.local.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstbtreefile.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSScrapArray<BSTextureArray::MasterTexture *>::BSScrapArray(BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator> const &);
template BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::BSTArray(BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator> const &);
template void BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::ConstructItems<BSTextureArray::MasterTexture *const &>(unsigned int, unsigned int, BSTextureArray::MasterTexture *const &);
template void BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::ConstructItems<BSTextureArray::MasterTexture *const &>(unsigned int, unsigned int, BSTextureArray::MasterTexture *const &);
template BSTextureArray::MasterTexture::VirtualToPhysicalEntry && std::move<BSTextureArray::MasterTexture::VirtualToPhysicalEntry &>(BSTextureArray::MasterTexture::VirtualToPhysicalEntry &);
template NiPointer<BSTextureArray::MasterTexture> && std::move<NiPointer<BSTextureArray::MasterTexture> &>(NiPointer<BSTextureArray::MasterTexture> &);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::BPTree(BSTextureArray::PagerType *);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::BPTree(BSTextureArray::PagerType *);
template BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTextureArray::MasterTexture *>::BSTArrayConstIterator(BSTextureArray::MasterTexture *const *);
template BSTArrayIterator<BSTextureArray::MasterTexture *>::BSTArrayIterator(BSTextureArray::MasterTexture **);
template BSTSingletonSDM<BSTextureArray::MasterTextureDB, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>::BSTSingletonSDMOpStaticBuffer();
template NiPointer<BSTextureArray::MasterTexture>::NiPointer(NiPointer<BSTextureArray::MasterTexture> const &);
template NiPointer<BSTextureArray::MasterTexture>::NiPointer(BSTextureArray::MasterTexture *);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor::Cursor();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor::Cursor();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor::PageEntry::PageEntry();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor::PageEntry::PageEntry();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr::PagePtr(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr const &);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr::PagePtr(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr::PagePtr();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr::PagePtr(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr const &);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr::PagePtr(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr::PagePtr();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::~BPTree();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::~BPTree();
template BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTextureArray::MasterTexture *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTextureArray::MasterTexture *>::~BSTArrayIterator();
template BSTSingletonSDM<BSTextureArray::MasterTextureDB, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<BSTextureArray::MasterTexture>::~NiPointer();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor::~Cursor();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor::~Cursor();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor::PageEntry::~PageEntry();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor::PageEntry::~PageEntry();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr::~PagePtr();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr::~PagePtr();
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr const & BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr::operator=(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr const &);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr const & BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr::operator=(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr const & BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr::operator=(void *);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr const & BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr::operator=(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr const &);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr const & BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr::operator=(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *);
template BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr const & BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr::operator=(void *);
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr::operator==(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr const &) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr::operator==(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr const &) const;
template bool BSTArrayConstIterator<BSTextureArray::MasterTexture *>::operator!=(BSTArrayConstIterator<BSTextureArray::MasterTexture *> const &) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr::operator!=(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr const &) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr::operator!=(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr const &) const;
template BSResource::ID & BSTArray<BSResource::ID, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTextureArray::MasterTexture::VirtualToPhysicalEntry & BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr, BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr, void *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr, BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr, void const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr, bool>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr, BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr, void *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr, BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr, void const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr, bool>;
template BSTextureArray::MasterTexture *const & BSTArrayConstIterator<BSTextureArray::MasterTexture *>::operator*() const;
template BSTextureArray::MasterTexture *& BSTArrayIterator<BSTextureArray::MasterTexture *>::operator*() const;
template BSTArrayConstIterator<BSTextureArray::MasterTexture *> & BSTArrayConstIterator<BSTextureArray::MasterTexture *>::operator++();
template BSTArrayIterator<BSTextureArray::MasterTexture *> & BSTArrayIterator<BSTextureArray::MasterTexture *>::operator++();
template BSTextureArray::MasterTexture * NiPointer<BSTextureArray::MasterTexture>::Acquire(BSTextureArray::MasterTexture *);
template unsigned int BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::Add(BSTextureArray::MasterTexture *const &);
template unsigned int BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::Add(BSTextureArray::MasterTexture *const &);
template unsigned int BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::Add(BSTextureArray::MasterTexture::VirtualToPhysicalEntry &&);
template unsigned int BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::Add(NiPointer<BSTextureArray::MasterTexture> &&);
template unsigned int BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<unsigned int (*)(unsigned int *, unsigned int), &BSAtomicAdd>;
template void BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSResource::ID, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template BSTextureArray::MasterTextureDB * BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>::Create();
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::CursorBalancedInsert(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor &, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *, BSTextureArray::MasterTextureDB::Entry const &, unsigned int, unsigned int, BSIntToType<1>);
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::CursorBalancedInsert(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor &, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *, BSTextureArray::MasterTexture::IDToVirtualEntry const &, unsigned int, unsigned int, BSIntToType<1>);
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::CursorGoto(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor &, BSResource::ID const &) const;
template void BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::CursorRelease(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor &) const;
template void BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::CursorRelease(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor &) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::CursorTrySiblingOverflow(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::Cursor const &, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *, BSTextureArray::MasterTextureDB::Entry const &, unsigned int, unsigned int) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::CursorTrySiblingOverflow(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::Cursor const &, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *, BSTextureArray::MasterTexture::IDToVirtualEntry const &, unsigned int, unsigned int) const;
template void BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>::Destroy(BSTextureArray::MasterTextureDB *);
template void BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::GetLeftSibling(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr &, BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode const *, unsigned int) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::GetLeftSibling(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr &, BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode const *, unsigned int) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::GetPage(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr &, unsigned __int64) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::GetPage(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr &, unsigned __int64) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::GetRightSibling(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr &, BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode const *, unsigned int) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::GetRightSibling(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr &, BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode const *, unsigned int) const;
template unsigned int BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::GetSiblings(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr &, BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr &, BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode const *, unsigned int) const;
template unsigned int BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::GetSiblings(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr &, BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr &, BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode const *, unsigned int) const;
template void BSTSingletonSDM<BSTextureArray::MasterTextureDB, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::InitSDM();
template bool BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::InitializeRoot(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *, BSResource::ID const &, unsigned __int64, unsigned __int64);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InitializeRoot(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *, BSTextureArray::Info const &, unsigned __int64, unsigned __int64);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::InsertSplit(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *__restrict, BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *__restrict, BSResource::ID &, unsigned __int64, unsigned int);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InsertSplit(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *__restrict, BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *__restrict, BSTextureArray::Info &, unsigned __int64, unsigned int);
template void BSTSingletonSDM<BSTextureArray::MasterTextureDB, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::KillSDM();
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::MoveLeft(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::MoveLeft(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::MoveLeft(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::MoveLeft(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::MoveRight(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::MoveRight(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::MoveRight(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::MoveRight(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::MoveToNode(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *__restrict, unsigned int, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *__restrict, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::MoveToNode(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *__restrict, unsigned int, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *__restrict, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::MoveToNode(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *__restrict, unsigned int, BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *__restrict, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::MoveToNode(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *__restrict, unsigned int, BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *__restrict, unsigned int, unsigned int);
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::NewPage(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr &, unsigned __int64 &) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::NewPage(BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr &, unsigned __int64 &) const;
template void BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::NewRoot(BSTextureArray::Info const &, unsigned __int64);
template void BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::NewRoot(BSResource::ID const &, unsigned __int64);
template unsigned int BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::QActiveCount(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode const *);
template unsigned int BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::QActiveCount(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode const *);
template unsigned int BSBTreeFile::PageBasics<BSResource::ID, 2048>::QActiveCount(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode const *);
template unsigned int BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::QActiveCount(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode const *);
template unsigned int BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::QAllocSize() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>::QBuffer();
template unsigned int * BSBTreeFile::PageBasics<BSResource::ID, 2048>::QFlagsAddr(void *);
template unsigned int const * BSBTreeFile::PageBasics<BSResource::ID, 2048>::QFlagsAddr(void const *);
template unsigned int * BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::QFlagsAddr(void *);
template unsigned int const * BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::QFlagsAddr(void const *);
template BSTextureArray::MasterTextureDB & BSTSingletonSDM<BSTextureArray::MasterTextureDB, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTextureArray::MasterTextureDB & BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::QInstance();
template BSTextureArray::MasterTextureDB *& BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::QInstancePtr();
template BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode const * BSBTreeFile::PageBasics<BSResource::ID, 2048>::QInteriorNode(void const *);
template BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode const * BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::QInteriorNode(void const *);
template unsigned int BSBTreeFile::PageBasics<BSResource::ID, 2048>::QPosForKey(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode const *, BSResource::ID const &);
template void NiPointer<BSTextureArray::MasterTexture>::Release(BSTextureArray::MasterTexture *);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::RemoveAt(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *__restrict, unsigned int);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::RemoveAt(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *__restrict, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::SetActiveCount(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::SetActiveCount(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::SetActiveCount(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *, unsigned int);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::SetActiveCount(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::SetAt(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *, BSResource::ID const &, unsigned __int64, unsigned int);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::SetAt(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *, BSTextureArray::Info const &, unsigned __int64, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::SetLeafNode(void *, unsigned int);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::SetLeafNode(void *, unsigned int);
template bool BSTArray<BSResource::ID, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::ShiftLeft(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::ShiftLeft(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::ShiftLeft(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::ShiftLeft(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::ShiftRight(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode *, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::ShiftRight(BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode *, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 2048>::ShiftRight(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::ShiftRight(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *, unsigned int, unsigned int);
template bool BSBTreeFile::PageBasics<BSResource::ID, 2048>::TryInsertAt(BSBTreeFile::PageBasics<BSResource::ID, 2048>::InteriorNode *, BSResource::ID const &, unsigned __int64, unsigned int);
template bool BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::TryInsertAt(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *, BSTextureArray::Info const &, unsigned __int64, unsigned int);
template bool BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::TryOverflowLeft(BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *__restrict, BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *__restrict, BSTextureArray::Info const &, unsigned __int64, unsigned int, BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::InteriorNode *__restrict, unsigned int);
template BSTArrayIterator<BSTextureArray::MasterTexture *> BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTextureArray::MasterTexture *> BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSResource::ID> BSTArray<BSResource::ID, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTextureArray::MasterTexture *> BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTextureArray::MasterTexture *> BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSResource::ID> BSTArray<BSResource::ID, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSResource::ID, BSTArrayHeapAllocator>::AppendTo<BSResource::ID, BSTArrayHeapAllocator>(BSTArray<BSResource::ID, BSTArrayHeapAllocator> &) const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>, 7>::PagePtr::operator!() const;
template bool BSBTreeFile::BPTree<BSTextureArray::PagerType, BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>, 7>::PagePtr::operator!() const;
template BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode const * BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::QLeafNode(void const *);
template BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::LeafNode const * BSBTreeFile::PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::QLeafNode(void const *);
#endif
