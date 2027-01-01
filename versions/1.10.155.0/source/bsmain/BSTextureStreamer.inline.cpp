// The inline functions and templates of headers that the original's compiler wrote out for BSTextureStreamer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { struct __declspec(dllexport) TextureHeader; }
namespace BSTextureStreamer { struct __declspec(dllexport) TextureModifyBatch; }

#include <memory>
#include <xmemory0>
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/bstextureindex.h"
#include "bsmain/bstexturestreamer.h"
#include "bsmain/bstexturestreamer.local.h"
#include "bsmain/bstexturestreamertypes.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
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

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSTextureStreamer::TextureRequest * BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Allocate<bool>(bool const &);
template void BSSwap<BSTextureStreamer::LocalHeap::FreeBlock *>(BSTextureStreamer::LocalHeap::FreeBlock *&, BSTextureStreamer::LocalHeap::FreeBlock *&);
template void BSSwap<BSTextureStreamer::TextureRequest *>(BSTextureStreamer::TextureRequest *&, BSTextureStreamer::TextureRequest *&);
template void BSSwap<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *>(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *&, BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *&);
template void BSTArray<BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSResource::Replicate<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> &, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> const &);
template int BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresent<BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, unsigned int, BSResource::ID const &, BSResource::ID const &, BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSResource::ID const &, BSResource::ID const &, BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template BSTextureStreamer::StreamDetailI * std::addressof<BSTextureStreamer::StreamDetailI>(BSTextureStreamer::StreamDetailI &);
template BSTextureStreamer::LocalHeap::FreeBlock *&& std::move<BSTextureStreamer::LocalHeap::FreeBlock *&>(BSTextureStreamer::LocalHeap::FreeBlock *&);
template BSTextureStreamer::TextureRequest *&& std::move<BSTextureStreamer::TextureRequest *&>(BSTextureStreamer::TextureRequest *&);
template BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *&& std::move<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *&>(BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> *&);
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::BPTree(BSTextureStreamer::Pager *);
template BSTArray<BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::BSTObjectArena();
template BSTSingletonSDM<BSTextureStreamer::Manager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager, BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::NameIDAccess>>::BSTSmallIndexScatterTable();
template BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Index(BSTextureStreamer::Pager *);
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 64, 0>, BSTextureStreamer::TextureEscalateRequest, 32, 0>::ObjQueueBase();
template BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 64, 0>::PtrMultiProdCons();
template BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>::PtrMultiProdCons();
template std::_Unique_ptr_base<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI>, 1>::_Unique_ptr_base(BSTextureStreamer::StreamDetailI *);
template std::default_delete<BSTextureStreamer::StreamDetailI>::default_delete();
template std::unique_ptr<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI>>::unique_ptr(std::nullptr_t);
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator::Iterator(BSTextureStreamer::TextureRequest *, BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Page *);
template BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator::Iterator(BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator const &);
template BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Page::Page(BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Page **&);
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor::PageEntry::PageEntry();
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr::PagePtr(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr const &);
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr::PagePtr(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *);
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr::PagePtr();
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::~BPTree();
template BSTArray<BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::~BSTObjectArena();
template BSTSingletonSDM<BSTextureStreamer::Manager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager, BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::NameIDAccess>>::~BSTSmallIndexScatterTable();
template BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::~Index();
template std::unique_ptr<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI>>::~unique_ptr();
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor::~Cursor();
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor::PageEntry::~PageEntry();
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr::~PagePtr();
template BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> & BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::operator=(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> &&);
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr const & BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr::operator=(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr const &);
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr const & BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr::operator=(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *);
template BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr const & BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr::operator=(void *);
template bool BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator::operator==(BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator const &) const;
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr::operator==(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template bool BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator::operator!=(BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator const &) const;
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr::operator!=(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr const &) const;
template BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr, void *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr, void const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr, bool>;
template BSTextureStreamer::StreamDetailI * std::unique_ptr<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI>>::operator->() const;
template BSTextureStreamer::StreamDetailI & std::unique_ptr<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI>>::operator*() const;
template BSTextureStreamer::TextureRequest & BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator::operator*();
template unsigned int BSTAtomicValue<unsigned int>::operator++(int);
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator & BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator::operator++();
template void std::default_delete<BSTextureStreamer::StreamDetailI>::operator()(BSTextureStreamer::StreamDetailI *) const;
template void BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::NOOPFunctor::operator()(BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> const &);
template unsigned int BSTArray<BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 64, 0>::Add(BSTextureStreamer::TextureEscalateRequest *);
template void BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>::Add(BSTextureStreamer::TextureRequest *);
template void BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::AddDataFile(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const &, BSResource::ID const &, unsigned int);
template bool BSTSetBase<BSTSetTraits<BSResource::ID, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElementUnique(BSResource::ID const &);
template unsigned int BSTArray<BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTextureStreamer::TextureEscalateRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 64, 0>, BSTextureStreamer::TextureEscalateRequest, 32, 0>::AllocObject();
template BSTextureStreamer::TextureRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>, BSTextureStreamer::TextureRequest, 2048, 0>::AllocObject();
template BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSResource::EntryDB<BSTextureDB::DBTraits>::Cancel(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> &);
template void BSTArray<BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Clear(bool);
template void BSTSetBase<BSTSetTraits<BSResource::ID, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::NameIDAccess>>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 64, 0>::Clear();
template void BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>::Clear();
template void BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template BSTextureStreamer::TextureEscalateRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 64, 0>, BSTextureStreamer::TextureEscalateRequest, 32, 0>::Consume();
template BSTextureStreamer::TextureRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>, BSTextureStreamer::TextureRequest, 2048, 0>::Consume();
template BSTextureStreamer::Manager * BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>::Create();
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorBalancedInsert(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor &, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> const &, unsigned int, unsigned int, BSIntToType<1>);
template void BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorClear(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor &);
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorGetAt(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor const &, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &) const;
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorGoto(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor &, BSResource::ID const &) const;
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorInsertAt(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor &, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> const &, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &, bool);
template bool BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::CursorInsertAt(BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Writer &, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> const &, bool);
template void BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorRelease(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor &) const;
template bool BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::CursorRemoveAt(BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Writer &, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &);
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::CursorTrySiblingOverflow(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor const &, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> const &, unsigned int, unsigned int) const;
template void BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>::Destroy(BSTextureStreamer::Manager *);
template void BSTArray<BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 64, 0>, BSTextureStreamer::TextureEscalateRequest, 32, 0>::FreeObject(BSTextureStreamer::TextureEscalateRequest *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>, BSTextureStreamer::TextureRequest, 2048, 0>::FreeObject(BSTextureStreamer::TextureRequest *);
template bool BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::GetAt(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, unsigned int, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &);
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::NameIDAccess>>::GetFirst(unsigned int) const;
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::GetLeftSibling(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr &, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *, unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::NameIDAccess>>::GetNext(unsigned int) const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const *);
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::GetPage(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr &, unsigned __int64) const;
template BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::GetPtr() const;
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::GetRightSibling(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr &, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *, unsigned int) const;
template unsigned int BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::GetSiblings(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr &, BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr &, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *, unsigned int) const;
template BSTextureStreamer::TextureRequest * BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest, unsigned __int64, BSTextureStreamer::TextureRequestAccess>::GetSuccessor(BSTextureStreamer::TextureRequest *);
template void BSTSingletonSDM<BSTextureStreamer::Manager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager, BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>>>::InitSDM();
template void BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::InsertSplit(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *__restrict, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *__restrict, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> const &, unsigned int, BSResource::ID &);
template void BSTSingletonSDM<BSTextureStreamer::Manager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager, BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>>>::KillSDM();
template void BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::MoveLeft(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::MoveRight(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::MoveToNode(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *__restrict, unsigned int, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *__restrict, unsigned int, unsigned int);
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::NewPage(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr &, unsigned __int64 &) const;
template void BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::NewRoot(BSResource::ID const &, unsigned __int64);
template BSTextureStreamer::TextureEscalateRequest * BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 64, 0>::Next();
template BSTextureStreamer::TextureRequest * BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>::Next();
template char const * BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::PageEnd(BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Page const *);
template BSTextureStreamer::TextureRequest const * BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::PageEndT(BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Page const *);
template unsigned int BSResource::EntryDB<BSTextureDB::DBTraits>::PriorityToResourcePriority(unsigned int) const;
template unsigned int BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>>::PriorityToResourcePriority(unsigned int) const;
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 64, 0>, BSTextureStreamer::TextureEscalateRequest, 32, 0>::Produce(BSTextureStreamer::TextureEscalateRequest *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>, BSTextureStreamer::TextureRequest, 2048, 0>::Produce(BSTextureStreamer::TextureRequest *);
template unsigned int BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::QActiveCount(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode const *);
template void * BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>::QBuffer();
template unsigned int BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::QDataFileCount() const;
template bool BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::QEmpty() const;
template BSTextureStreamer::TextureRequest & BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::QFront();
template BSTextureStreamer::Manager & BSTSingletonSDM<BSTextureStreamer::Manager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTextureStreamer::Manager & BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager, BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>>>::QInstance();
template BSTextureStreamer::Manager *& BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager, BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>>>::QInstancePtr();
template unsigned int BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::QSize() const;
template struct Emit<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & (NiTexture::*)(), &NiTexture::QStream>;
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::RemoveAt(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, unsigned int);
template void BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Reserve();
template bool BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::Search(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode const *, BSResource::ID const &, unsigned int &);
template void BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::SetActiveCount(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl(BSResource::ID const &, BSResource::ID const &);
template void BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::ShiftLeft(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::ShiftLeft(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::ShiftRight(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, unsigned int, unsigned int);
template void BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureEscalateRequest, 64, 0>::Sync(BSIntToType<0>);
template void BSTLocklessQueue::PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>::Sync(BSIntToType<0>);
template bool BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::TryInsertAt(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> const &, unsigned int);
template bool BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::TryReplaceAt(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> const &, unsigned int, BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> &);
template BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode * BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::Underflow(BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *__restrict, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *__restrict, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode *__restrict, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, unsigned int, unsigned int &);
template void std::unique_ptr<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI>>::_Delete();
template BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::begin() const;
template BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::Iterator BSTObjectArena<BSTextureStreamer::TextureRequest, BSTObjectArenaHeapAlloc, 512>::end() const;
template BSTextureStreamer::StreamDetailI * std::unique_ptr<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI>>::get() const;
template std::default_delete<BSTextureStreamer::StreamDetailI> & std::_Unique_ptr_base<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI>, 1>::get_deleter();
template BSTextureStreamer::StreamDetailI * std::pointer_traits<BSTextureStreamer::StreamDetailI *>::pointer_to(BSTextureStreamer::StreamDetailI &);
template void std::unique_ptr<BSTextureStreamer::StreamDetailI, std::default_delete<BSTextureStreamer::StreamDetailI>>::reset(BSTextureStreamer::StreamDetailI *);

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const *, unsigned int);
template BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Reader::~Reader();
template BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Writer::~Writer();
template bool BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::PagePtr::operator!() const;
template BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode const * BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::QLeafNode(void const *);
#endif
