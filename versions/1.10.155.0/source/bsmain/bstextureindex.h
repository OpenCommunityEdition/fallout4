#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallindexscattertable.h"
#include "bsmain/bstexturestreamertypes.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstbtreefile.h"

class BSTArrayHeapAllocator;
template <class T, class U> struct BSTSmallIndexScatterTableTraits;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSAutoLockReadLockPolicy;
template <class T> struct BSAutoLockWriteLockPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSBTreeFile { template <class T, class U, int V> struct PGFSEDL; }
namespace BSGraphics { struct TextureHeader; }
namespace BSResource { class Stream; struct ID; }
namespace BSTextureIndex { template <class T, class U> class Index; }
namespace BSTextureIndex { namespace BTree { template <class T, class U> struct BTTraits; }}
namespace BSTextureStreamer { class Pager; template <class T> struct NativeDesc; }

namespace BSTextureIndex {

namespace BTree {

template <class T, class U>
struct BTTraits {
    typedef T PagerType;
    typedef BSTextureStreamer::NativeDesc<U> EntryType;
    // TODO typedef BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<U>, BSResource::ID, DEPENDENT> PG
    // TODO typedef BSBTreeFile::BPTree<T, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<U>, BSResource::ID, DEPENDENT>, DEPENDENT> TreeType
    typedef BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor CursorType;
};

}  // namespace BTree

template <class T, class U>
class Index {
public:
    class CursorWithEntry : public BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor {
        // TODO CursorWithEntry: DEPENDENT CursorWithEntry()
        // TODO ~CursorWithEntry: DEPENDENT ~CursorWithEntry()
    public:
        BSTextureStreamer::NativeDesc<U> E;
    };
    class Writer : public BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::CursorWithEntry {
        // TODO Writer: DEPENDENT Writer(const BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Writer &)
        // TODO Writer: DEPENDENT Writer(BSTextureIndex::Index<T, U> &)
        // TODO ~Writer: DEPENDENT ~Writer()
        BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Writer & operator=(const BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Writer &);
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> Lock;
        BSTextureIndex::Index<T, U> & rIndex;
    };
    class Reader : public BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::CursorWithEntry {
        // TODO Reader: DEPENDENT Reader(const BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Reader &)
        // TODO Reader: DEPENDENT Reader(BSTextureIndex::Index<T, U> &)
        // TODO ~Reader: DEPENDENT ~Reader()
        BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Reader & operator=(const BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Reader &);
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> Lock;
        BSTextureIndex::Index<T, U> & rIndex;
    };
    struct NameIDAccess {
        // TODO QKeyHash: DEPENDENT QKeyHash(const BSResource::ID *, DEPENDENT)
    };
    typedef BSTextureIndex::Index<T, U> MyType;
    typedef BSTextureIndex::BTree::BTTraits<T, U> Traits;
    typedef T PagerType;
    // TODO typedef BSBTreeFile::BPTree<T, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<U>, BSResource::ID, DEPENDENT>, DEPENDENT> TreeType
    typedef BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor CursorType;
    typedef BSTextureStreamer::NativeDesc<U> EntryType;
    // TODO Index: DEPENDENT Index(T *)
    // TODO CursorGoto: DEPENDENT CursorGoto(BSBTreeFile::BPTree<BSTextureStreamer::Pager, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>, 16>::Cursor &, const BSResource::ID &)
    // TODO CursorGetAt: DEPENDENT CursorGetAt(BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::CursorWithEntry &)
    // TODO CursorNext: DEPENDENT CursorNext(BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::CursorWithEntry &)
    // TODO CursorInsertAt: DEPENDENT CursorInsertAt(BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Writer &, const BSTextureStreamer::NativeDesc<U> &, DEPENDENT)
    // TODO CursorInsert: DEPENDENT CursorInsert(BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Writer &, const BSTextureStreamer::NativeDesc<U> &)
    // TODO CursorRemoveAt: DEPENDENT CursorRemoveAt(BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::Writer &, BSTextureStreamer::NativeDesc<U> &)
    // TODO QTotalEntries: DEPENDENT QTotalEntries()
    // TODO QDataFileCount: DEPENDENT QDataFileCount()
    // TODO GetDataFileAt: DEPENDENT GetDataFileAt(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, DEPENDENT)
    // TODO GetDataFileIndex: DEPENDENT GetDataFileIndex(const BSResource::ID &)
    // TODO AddDataFile: DEPENDENT AddDataFile(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const BSResource::ID &, DEPENDENT)
    // TODO OnClearRegistry: DEPENDENT OnClearRegistry()
    // TODO ~Index: DEPENDENT ~Index()
private:
    static const DEPENDENT MaxDataFilesC;
    // TODO Tr: its type differs between instantiations, such as ?
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *, BSTextureIndex::Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>::NameIDAccess> > NameTable;
    BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataFileA;
    BSResource::ID DataFileNameIDA[256];
    BSReadWriteLock RWLock;
};

}  // namespace BSTextureIndex
