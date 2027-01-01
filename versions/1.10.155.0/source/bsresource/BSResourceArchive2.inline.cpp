// The inline functions and templates of headers that the original's compiler wrote out for BSResourceArchive2.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) Stream; }
namespace BSResource { class __declspec(dllexport) StreamBase; }
namespace BSResource { class __declspec(dllexport) AsyncStream; }
namespace BSResource { class __declspec(dllexport) Location; }
namespace BSResource { namespace Archive2 { class __declspec(dllexport) DataReader; } }
#ifdef BETAVERSION
namespace BSResource { namespace Archive2 { class __declspec(dllexport) ReaderStream; } }
#endif

#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthread.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bscore/newoverloads.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourcearchive2.local.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"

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

template void BSSwap<BSResource::Archive2::DataReader::DataLoader *>(BSResource::Archive2::DataReader::DataLoader *&, BSResource::Archive2::DataReader::DataLoader *&);
template void BSSwap<BSResource::Archive2::DataReader::StringLoader *>(BSResource::Archive2::DataReader::StringLoader *&, BSResource::Archive2::DataReader::StringLoader *&);
template void BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &);
template void BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const &);
template void BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSResource::Archive2::RegisteredEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSResource::Archive2::RegisteredEvent> *const &);
template void BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const &);
template void BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::ConstructItems<BSResource::SDirectory2::Cursor *const &>(unsigned int, unsigned int, BSResource::SDirectory2::Cursor *const &);
template unsigned int Find<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTEventSink<BSResource::ArchiveRegisteredEvent> *> const &);
template unsigned int Find<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &);
template unsigned int Find<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *> const &);
template unsigned int Find<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const &);
template unsigned int Find<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTEventSink<BSResource::Archive2::RegisteredEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::RegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::RegisteredEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTEventSink<BSResource::Archive2::RegisteredEvent> *> const &);
template unsigned int Find<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::RegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::RegisteredEvent> *const &);
template unsigned int Find<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *> const &);
template unsigned int Find<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const &);
template unsigned int Find<BSResource::SDirectory2::Cursor *, ArrayEqualFunctor<BSResource::SDirectory2::Cursor *, BSResource::SDirectory2::Cursor *>, BSTArrayHeapAllocator, BSResource::SDirectory2::Cursor *>(BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator> const &, BSResource::SDirectory2::Cursor *const &, unsigned int, ArrayEqualFunctor<BSResource::SDirectory2::Cursor *, BSResource::SDirectory2::Cursor *> const &);
template unsigned int Find<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator, BSResource::SDirectory2::Cursor *>(BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator> const &, BSResource::SDirectory2::Cursor *const &);
template bool IsInArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTEventSink<BSResource::ArchiveRegisteredEvent> *> const &);
template bool IsInArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &);
template bool IsInArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *> const &);
template bool IsInArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const &);
template bool IsInArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTEventSink<BSResource::Archive2::RegisteredEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::RegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::RegisteredEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTEventSink<BSResource::Archive2::RegisteredEvent> *> const &);
template bool IsInArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::RegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::RegisteredEvent> *const &);
template bool IsInArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *> const &);
template bool IsInArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>(BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const &);
template BSResource::Archive2::DataReader::DataLoader *&& std::move<BSResource::Archive2::DataReader::DataLoader *&>(BSResource::Archive2::DataReader::DataLoader *&);
template BSResource::Archive2::DataReader::StringLoader *&& std::move<BSResource::Archive2::DataReader::StringLoader *&>(BSResource::Archive2::DataReader::StringLoader *&);
template BSResource::Archive2::Index::Loose && std::move<BSResource::Archive2::Index::Loose &>(BSResource::Archive2::Index::Loose &);
template BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> && std::move<BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &>(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &);
template BSResource::Archive2::DataReader && std::move<BSResource::Archive2::DataReader &>(BSResource::Archive2::DataReader &);
template BSContainer::ArrayElementDeleter<BSResource::SDirectory2::Cursor>::ArrayElementDeleter();
template BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::BPTree(BSResource::Archive2::Index::Pager *);
template BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::BSTArrayConstIterator(BSTEventSink<BSResource::ArchiveRegisteredEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>::BSTArrayConstIterator(BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *>::BSTArrayConstIterator(BSTEventSink<BSResource::Archive2::RegisteredEvent> *const *);
template BSTArrayConstIterator<BSResource::SDirectory2::Cursor *>::BSTArrayConstIterator(BSResource::SDirectory2::Cursor *const *);
template BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::BSTArrayIterator(BSTEventSink<BSResource::ArchiveRegisteredEvent> **);
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>::BSTArrayIterator(BSTEventSink<BSResource::Archive2::ClearRegistryEvent> **);
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *>::BSTArrayIterator(BSTEventSink<BSResource::Archive2::RegisteredEvent> **);
template BSTArrayIterator<BSResource::SDirectory2::Cursor *>::BSTArrayIterator(BSResource::SDirectory2::Cursor **);
template BSTEventSource<BSResource::ArchiveRegisteredEvent>::BSTEventSource();
template BSTEventSource<BSResource::Archive2::ClearRegistryEvent>::BSTEventSource();
template BSTEventSource<BSResource::Archive2::RegisteredEvent>::BSTEventSource();
template BSTEventSource<BSResource::Archive2::StreamOpenedEvent>::BSTEventSource();
template BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTSingletonSDM<BSResource::Archive2::Manager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::Archive2::Manager, BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor, BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSResource::Archive2::Index::NameIDAccess>>::BSTSmallIndexScatterTable(unsigned short);
template BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>::BSTSmartPointer(BSResource::SDirectory2::Cursor *);
template BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy>::BSTSmartPointer(BSResource::SDirectory2::Cursor *);
template BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSResource::Archive2::Index::Entry *, BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor::PageEntry::PageEntry();
template BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr::PagePtr(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr const &);
template BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr::PagePtr();
template BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::~BPTree();
template BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSResource::SDirectory2::Cursor *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSResource::SDirectory2::Cursor *>::~BSTArrayIterator();
template BSTEventSink<BSThreadEvent::ThreadEvent>::~BSTEventSink();
template BSTSingletonSDM<BSResource::Archive2::Manager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::Archive2::Manager, BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor, BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSResource::Archive2::Index::NameIDAccess>>::~BSTSmallIndexScatterTable();
template BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor::~Cursor();
template BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor::PageEntry::~PageEntry();
template BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr::~PagePtr();
template BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr const & BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr::operator=(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr const &);
template BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr const & BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr::operator=(void *);
template bool BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr::operator==(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *> const &) const;
template bool BSTArrayConstIterator<BSResource::SDirectory2::Cursor *>::operator!=(BSTArrayConstIterator<BSResource::SDirectory2::Cursor *> const &) const;
template bool BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr::operator!=(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr const &) const;
template BSTEventSink<BSResource::ArchiveRegisteredEvent> *const & BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const & BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSResource::Archive2::RegisteredEvent> *const & BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const & BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSResource::SDirectory2::Cursor *const & BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr, void *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr, void const *>;
template struct EmitConversion<BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr, bool>;
template BSResource::SDirectory2::Cursor * BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>::operator->() const;
template BSResource::SDirectory2::Cursor * BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy>::operator->() const;
template BSTEventSink<BSResource::ArchiveRegisteredEvent> *& BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::operator*() const;
template BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *& BSTArrayIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>::operator*() const;
template BSTEventSink<BSResource::Archive2::RegisteredEvent> *& BSTArrayIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *>::operator*() const;
template BSResource::SDirectory2::Cursor *& BSTArrayIterator<BSResource::SDirectory2::Cursor *>::operator*() const;
template BSResource::SDirectory2::Cursor & BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>::operator*() const;
template BSResource::SDirectory2::Cursor & BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy>::operator*() const;
template BSResource::Archive2::Index::Entry & BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *> & BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *> & BSTArrayIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *> & BSTArrayIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *>::operator++();
template BSTArrayIterator<BSResource::SDirectory2::Cursor *> & BSTArrayIterator<BSResource::SDirectory2::Cursor *>::operator++();
template BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::operator()(BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *>::operator()(BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const &, BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTEventSink<BSResource::Archive2::RegisteredEvent> *>::operator()(BSTEventSink<BSResource::Archive2::RegisteredEvent> *const &, BSTEventSink<BSResource::Archive2::RegisteredEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>::operator()(BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const &, BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const &) const;
template bool ArrayEqualFunctor<BSResource::SDirectory2::Cursor *, BSResource::SDirectory2::Cursor *>::operator()(BSResource::SDirectory2::Cursor *const &, BSResource::SDirectory2::Cursor *const &) const;
template void BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::NOOPFunctor::operator()(BSResource::Archive2::Index::Entry const &);
template BSResource::SDirectory2::Cursor * BSResource::SDirectory2::ReaderHandlePolicy<BSResource::SDirectory2::Cursor>::Acquire(BSResource::SDirectory2::Cursor *&);
template BSResource::SDirectory2::Cursor * BSResource::SDirectory2::WriterHandlePolicy<BSResource::SDirectory2::Cursor>::Acquire(BSResource::SDirectory2::Cursor *&);
template unsigned int BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSResource::Archive2::RegisteredEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const &);
template unsigned int BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::Add(BSResource::SDirectory2::Cursor *const &);
template unsigned int BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSResource::Archive2::Index::NameIDAccess>>::Clear(bool);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::Clear(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *);
template BSResource::Archive2::Manager * BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>::Create();
template BSResource::SDirectory2::ThreadCursor * BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>::Create();
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::CursorBalancedInsert(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor &, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *, BSResource::Archive2::Index::Entry const &, unsigned int, unsigned int, BSIntToType<1>);
template void BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::CursorClear(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor &);
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::CursorGetAt(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor const &, BSResource::Archive2::Index::Entry &) const;
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::CursorGoto(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor &, BSResource::ID const &) const;
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::CursorInsertAt(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor &, BSResource::Archive2::Index::Entry const &, BSResource::Archive2::Index::Entry &, bool);
template void BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::CursorRelease(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor &) const;
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::CursorTrySiblingOverflow(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::Cursor const &, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *, BSResource::Archive2::Index::Entry const &, unsigned int, unsigned int) const;
template void BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>::Destroy(BSResource::Archive2::Manager *);
template void BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>::Destroy(BSResource::SDirectory2::ThreadCursor *);
template void BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::GetAt(BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *, unsigned int, BSResource::Archive2::Index::Entry &);
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSResource::Archive2::Index::NameIDAccess>>::GetFirst(unsigned int) const;
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::GetLeftSibling(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr &, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *, unsigned int) const;
template unsigned int BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSResource::Archive2::Index::NameIDAccess>>::GetNext(unsigned int) const;
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::GetPage(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr &, unsigned __int64) const;
template struct Emit<BSResource::SDirectory2::Cursor * (*)(const BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy> &), &GetPtr>;
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::GetRightSibling(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr &, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *, unsigned int) const;
template unsigned int BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::GetSiblings(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr &, BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr &, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *, unsigned int) const;
template void BSTSingletonSDM<BSResource::Archive2::Manager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::Archive2::Manager, BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor, BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>>>::InitSDM();
template bool BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::InitializeRoot(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, BSResource::ID const &, unsigned __int64, unsigned __int64);
template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSResource::Archive2::Index::NameIDAccess>>::Insert(unsigned int, BSResource::ID *const &);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::InsertSplit(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, BSResource::ID &, unsigned __int64, unsigned int);
template void BSTSingletonSDM<BSResource::Archive2::Manager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::Archive2::Manager, BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor, BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>>>::KillSDM();
template void BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::MoveLeft(BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::MoveLeft(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::MoveRight(BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::MoveRight(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::MoveToNode(BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *__restrict, unsigned int, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *__restrict, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::MoveToNode(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, unsigned int, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, unsigned int, unsigned int);
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::NewPage(BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr &, unsigned __int64 &) const;
template void BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::NewRoot(BSResource::ID const &, unsigned __int64);
template void BSTEventSource<BSResource::ArchiveRegisteredEvent>::Notify(BSResource::ArchiveRegisteredEvent const &);
template void BSTEventSource<BSResource::Archive2::ClearRegistryEvent>::Notify(BSResource::Archive2::ClearRegistryEvent const &);
template void BSTEventSource<BSResource::Archive2::RegisteredEvent>::Notify(BSResource::Archive2::RegisteredEvent const &);
template char const * BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSResource::Archive2::Index::Entry const * BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::QActiveCount(BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode const *);
template unsigned int BSBTreeFile::PageBasics<BSResource::ID, 4096>::QActiveCount(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *);
template void * BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>::QBuffer();
template bool BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int * BSBTreeFile::PageBasics<BSResource::ID, 4096>::QFlagsAddr(void *);
template unsigned int const * BSBTreeFile::PageBasics<BSResource::ID, 4096>::QFlagsAddr(void const *);
template BSResource::Archive2::Manager & BSTSingletonSDM<BSResource::Archive2::Manager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::SDirectory2::ThreadCursor & BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::Archive2::Manager & BSTSingletonSDMBase<BSTSDMTraits<BSResource::Archive2::Manager, BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>>>::QInstance();
template BSResource::SDirectory2::ThreadCursor & BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor, BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>>>::QInstance();
template BSResource::Archive2::Manager *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::Archive2::Manager, BSTSingletonSDMOpStaticBuffer<BSResource::Archive2::Manager>>>::QInstancePtr();
template BSResource::SDirectory2::ThreadCursor *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor, BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>>>::QInstancePtr();
template BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const * BSBTreeFile::PageBasics<BSResource::ID, 4096>::QInteriorNode(void const *);
template unsigned int BSBTreeFile::PageBasics<BSResource::ID, 4096>::QPosForKey(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *, BSResource::ID const &);
template unsigned int BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTEventSource<BSResource::ArchiveRegisteredEvent>::RegisterSink(BSTEventSink<BSResource::ArchiveRegisteredEvent> *);
template void BSTEventSource<BSResource::Archive2::ClearRegistryEvent>::RegisterSink(BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *);
template void BSTEventSource<BSResource::Archive2::RegisteredEvent>::RegisterSink(BSTEventSink<BSResource::Archive2::RegisteredEvent> *);
template void BSTEventSource<BSResource::Archive2::StreamOpenedEvent>::RegisterSink(BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *);
template void BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::SetActiveCount(BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::SetActiveCount(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::SetAt(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, BSResource::ID const &, unsigned __int64, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::SetLeafNode(void *, unsigned int);
template void BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::ShiftRight(BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::ShiftRight(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, unsigned int, unsigned int);
template bool BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::TryInsertAt(BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *, BSResource::Archive2::Index::Entry const &, unsigned int);
template bool BSBTreeFile::PageBasics<BSResource::ID, 4096>::TryInsertAt(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, BSResource::ID const &, unsigned __int64, unsigned int);
template bool BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::TryReplaceAt(BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode *, BSResource::Archive2::Index::Entry const &, unsigned int, BSResource::Archive2::Index::Entry &);
template void BSTEventSource<BSResource::ArchiveRegisteredEvent>::UnregisterSink(BSTEventSink<BSResource::ArchiveRegisteredEvent> *);
template void BSTEventSource<BSResource::Archive2::ClearRegistryEvent>::UnregisterSink(BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *);
template void BSTEventSource<BSResource::Archive2::RegisteredEvent>::UnregisterSink(BSTEventSink<BSResource::Archive2::RegisteredEvent> *);
template void BSTEventSource<BSResource::Archive2::StreamOpenedEvent>::UnregisterSink(BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *);
template BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *> BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *> BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *> BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSResource::SDirectory2::Cursor *> BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *> BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *> BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::RegisteredEvent> *> BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSResource::SDirectory2::Cursor *> BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::end() const;
template struct Emit<void (*)(void *, void *), &simpleFree>;
template struct Emit<void * (*)(void *, unsigned int, unsigned int), &simpleMalloc>;

#ifdef BETAVERSION
template void ClearArray<BSResource::SDirectory2::Cursor, BSTArrayHeapAllocator>(BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator> &, bool);
template BSContainer::ForEachResult BSTArray<BSResource::SDirectory2::Cursor *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSResource::SDirectory2::Cursor>>(BSContainer::ArrayElementDeleter<BSResource::SDirectory2::Cursor> &);
template BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>::BSTArrayConstIterator(BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>::BSTArrayIterator(BSTEventSink<BSResource::Archive2::StreamOpenedEvent> **);
template BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>::~BSTArrayIterator();
template bool BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>::PagePtr::operator!() const;
template bool BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *> const &) const;
template BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *& BSTArrayIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *> & BSTArrayIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BSResource::SDirectory2::Cursor>::operator()(BSResource::SDirectory2::Cursor *);
template unsigned int BSTObjectArena<BSResource::Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32>::Add(BSResource::Archive2::Index::Entry const &);
template void BSTEventSource<BSResource::Archive2::StreamOpenedEvent>::Notify(BSResource::Archive2::StreamOpenedEvent const &);
template BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::LeafNode const * BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::QLeafNode(void const *);
template bool BSBTreeFile::PageBasics<BSResource::ID, 4096>::TryOverflowLeft(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, BSResource::ID const &, unsigned __int64, unsigned int, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, unsigned int);
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *> BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *> BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent> *, BSTArrayHeapAllocator>::end();
#endif
