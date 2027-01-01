#pragma once
#include "bssystem/bssystemfile.h"

template <int T> struct BSIntToType;
namespace BSBTreeFile { class MemoryPager; struct PageInfo; template <class T, int U> struct PageBasics; }

namespace BSBTreeFile {

template <class T, int U>
struct PageBasics {
    struct InteriorNode {
        // TODO KeyA: its type differs between instantiations, such as BGSCombinedCellGeometryDB::CDXInfoKey[170]
        // TODO uiPageIndexA: its type differs between instantiations, such as unsigned __int64[171]
    };
    typedef T KeyType;
    static unsigned int * QFlagsAddr(void * apPage);
    static const unsigned int * QFlagsAddr(const void * apPage);
    static typename BSBTreeFile::PageBasics<T, U>::InteriorNode * QInteriorNode(void * apPage);
    static const typename BSBTreeFile::PageBasics<T, U>::InteriorNode * QInteriorNode(const void * apPage);
    static void SetInteriorNode(void *, unsigned int);
    static void SetLeafNode(void * apPage, unsigned int auiInitialCount);
    static unsigned int QActiveCount(const typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode);
    static void SetActiveCount(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, unsigned int auiCount);
    static void ShiftRight(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, unsigned int auiStart, unsigned int auiEnd);
    static void ShiftLeft(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, unsigned int auiStart, unsigned int auiEnd);
    static void MoveToNode(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apDest, unsigned int auiDestPos, typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apSrc, unsigned int auiSourcePos, unsigned int auiCount);
    static void MoveLeft(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount);
    static void MoveRight(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
    static unsigned int QPosForKey(const typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, const T & arKey);
    static void SetAt(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, const T & arKey, unsigned __int64 auiPageIndex, unsigned int auiPos);
    static bool TryInsertAt(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, const T & arKey, unsigned __int64 auiPageIndex, unsigned int auiPos);
    static void InsertSplit(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apDest, typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apSrc, T & arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos);
    static bool TryOverflowLeft(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apLeft, typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, const T & arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apParent, unsigned int auiParentPos);
    static bool TryOverflowRight(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apRight, typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, const T & arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apParent, unsigned int auiParentPos);
    static void RemoveAt(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, unsigned int auiPos);
    static typename BSBTreeFile::PageBasics<T, U>::InteriorNode * Underflow(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apLeft, typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apRight, typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, unsigned int auiDelPos, typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apParent, unsigned int auiParentPos, unsigned int & aruiDirtyMask);
    static void InitializeRoot(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode, const T & arKey, unsigned __int64 auiLeft, unsigned __int64 auiRight);
    static void Clear(typename BSBTreeFile::PageBasics<T, U>::InteriorNode * apNode);
};

template <class T, class U, int V>
class BPTree : public U {
public:
    struct NOOPFunctor {
        void operator()(const typename U::EntryType &);
    };
    struct Cursor {
        struct PageEntry {
            PageEntry();
            typename BSBTreeFile::BPTree<T, U, V>::PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };
        Cursor();
        ~Cursor();
        typename BSBTreeFile::BPTree<T, U, V>::Cursor::PageEntry PageA[V];
        unsigned int uiPosA[V];
        unsigned int uiDepth;
    };
    class PagePtr {
    public:
        PagePtr(const typename BSBTreeFile::BPTree<T, U, V>::PagePtr & aRhs);
        PagePtr(void * aRhs);
        PagePtr(typename U::LeafNode * aRhs);
        PagePtr(typename U::InteriorNode * aRhs);
        PagePtr();
        ~PagePtr();
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        bool operator!() const;
        const typename BSBTreeFile::BPTree<T, U, V>::PagePtr & operator=(void * arRhs);
        const typename BSBTreeFile::BPTree<T, U, V>::PagePtr & operator=(typename U::LeafNode * arRhs);
        const typename BSBTreeFile::BPTree<T, U, V>::PagePtr & operator=(typename U::InteriorNode * arRhs);
        const typename BSBTreeFile::BPTree<T, U, V>::PagePtr & operator=(const typename BSBTreeFile::BPTree<T, U, V>::PagePtr & arRhs);
        bool operator==(const typename U::LeafNode * arRhs) const;
        bool operator==(const typename U::InteriorNode * arRhs) const;
        bool operator==(const void * arRhs) const;
        bool operator==(const typename BSBTreeFile::BPTree<T, U, V>::PagePtr & arRhs) const;
        bool operator!=(const typename U::LeafNode * arRhs) const;
        bool operator!=(const typename U::InteriorNode * arRhs) const;
        bool operator!=(const void * arRhs) const;
        bool operator!=(const typename BSBTreeFile::BPTree<T, U, V>::PagePtr & arRhs) const;
    private:
        union {
            typename U::InteriorNode * pIN;
            typename U::LeafNode * pLN;
            void * pV;
        };
    };
    typedef typename U::KeyType KeyType;
    typedef typename U::EntryType EntryType;
    typedef typename U::BaseType PB;
    typedef typename U::InteriorNode InteriorNode;
    BPTree(T * apFPol);
    ~BPTree();
    unsigned int QSize() const;
    bool CursorGoto(typename BSBTreeFile::BPTree<T, U, V>::Cursor & arCursor, const typename U::KeyType & arKey) const;
    bool CursorGetAt(const typename BSBTreeFile::BPTree<T, U, V>::Cursor & arCursor, typename U::EntryType & arEntry) const;
    bool CursorNext(typename BSBTreeFile::BPTree<T, U, V>::Cursor & arCursor, typename U::EntryType & arEntry) const;
    bool CursorAdvance(typename BSBTreeFile::BPTree<T, U, V>::Cursor &) const;
    bool CursorInsertAt(typename BSBTreeFile::BPTree<T, U, V>::Cursor & arCursor, const typename U::EntryType & arEntry, typename U::EntryType & arPrevious, bool abKeyFound);
    bool CursorInsert(typename BSBTreeFile::BPTree<T, U, V>::Cursor &, const typename U::EntryType &);
    bool CursorInsert(typename BSBTreeFile::BPTree<T, U, V>::Cursor &, const typename U::EntryType &, typename U::EntryType &);
    bool CursorRemoveAt(typename BSBTreeFile::BPTree<T, U, V>::Cursor & arCursor, typename U::EntryType & arPrev);
    void CursorRelease(typename BSBTreeFile::BPTree<T, U, V>::Cursor & arCursor) const;
    void CursorClear(typename BSBTreeFile::BPTree<T, U, V>::Cursor & arCursor);
private:
    bool CursorBalancedInsert(typename BSBTreeFile::BPTree<T, U, V>::Cursor &, typename U::LeafNode *, const typename U::EntryType &, unsigned int, unsigned int, BSIntToType<0>);
    bool CursorBalancedInsert(typename BSBTreeFile::BPTree<T, U, V>::Cursor &, typename U::LeafNode *, const typename U::EntryType &, unsigned int, unsigned int, BSIntToType<1>);
    bool CursorTrySiblingOverflow(const typename BSBTreeFile::BPTree<T, U, V>::Cursor & arCursor, typename U::LeafNode * apLeaf, const typename U::EntryType & arEntry, unsigned int auiLeafPos, unsigned int auiParentIndex) const;
    bool CursorInsertSplitNonRoot(typename BSBTreeFile::BPTree<T, U, V>::Cursor & arCursor, typename U::LeafNode * apLeaf, const typename U::EntryType & arEntry, unsigned int auiLeafPos, unsigned int auiParentIndex);
    bool CursorUnderflow(typename BSBTreeFile::BPTree<T, U, V>::Cursor & arCursor, typename U::LeafNode * apLeaf, unsigned int auiParentIndex);
    unsigned int GetSiblings(typename BSBTreeFile::BPTree<T, U, V>::PagePtr & arpLeft, typename BSBTreeFile::BPTree<T, U, V>::PagePtr & arpRight, const typename U::InteriorNode * apParent, unsigned int auiPos) const;
    bool GetLeftSibling(typename BSBTreeFile::BPTree<T, U, V>::PagePtr & arpSibling, const typename U::InteriorNode * apParent, unsigned int auiPos) const;
    bool GetRightSibling(typename BSBTreeFile::BPTree<T, U, V>::PagePtr & arpSibling, const typename U::InteriorNode * apParent, unsigned int auiPos) const;
    bool GetPage(typename BSBTreeFile::BPTree<T, U, V>::PagePtr & arResult, unsigned __int64 auiPageIndex) const;
    bool NewPage(typename BSBTreeFile::BPTree<T, U, V>::PagePtr & arResult, unsigned __int64 & aruiPageIndex) const;
    void NewRoot(const typename U::KeyType & arKey, unsigned __int64 auiRight);
    T * pFPol;
    typename BSBTreeFile::BPTree<T, U, V>::PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

template <class T, class U, int V>
struct PGFSEDL : public BSBTreeFile::PageBasics<U, V> {
    struct LeafNode {
        // TODO EntryA: its type differs between instantiations, such as BGSCombinedCellGeometryDB::CDXInfoKey[254]
    };
    typedef BSBTreeFile::PageBasics<U, V> BaseType;
    typedef U KeyType;
    typedef T EntryType;
    static unsigned int QActiveCount(const typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode);
    static void SetActiveCount(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, unsigned int auiCount);
    static typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * QLeafNode(void * apPage);
    static const typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * QLeafNode(const void * apPage);
    static bool Search(const typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, const U & arKey, unsigned int & aruiPos);
    static bool GetAt(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, unsigned int auiPos, T & arEntry);
    static bool TryReplaceAt(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, const T & arEntry, unsigned int auiPos, T & arPrevious);
    static bool TryReplaceAt(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode *, const T &, unsigned int);
    static bool TryInsertAt(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, const T & arEntry, unsigned int auiPos);
    static void InsertSplit(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apDest, typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apSrc, const T & arEntry, unsigned int auiPos, U & arKeySplit);
    static bool BalancedInsert(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apLeft, typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apRight, typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, const T & arEntry, unsigned int auiPos, typename BSBTreeFile::PageBasics<U, V>::InteriorNode * apParent, unsigned int auiParentPos, unsigned int & aruiDirtyFlags);
    static bool TryRemoveAt(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, T & arPrev, unsigned int auiPos, unsigned int & aruiUnderflow);
    static typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * Underflow(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apLeft, typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apRight, typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, typename BSBTreeFile::PageBasics<U, V>::InteriorNode * apParent, unsigned int auiParentPos, unsigned int & aruiDirtyMask);
private:
    static void MoveToNode(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apDest, unsigned int auiDestPos, typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apSrc, unsigned int auiSrcPos, unsigned int auiCount);
    static void ShiftRight(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, unsigned int auiStart, unsigned int auiEnd);
    static void ShiftLeft(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, unsigned int auiStart, unsigned int auiEnd);
    static void MoveRight(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
    static void MoveLeft(typename BSBTreeFile::PGFSEDL<T, U, V>::LeafNode * apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount);
};

struct PageInfo {
    BSBTreeFile::PageInfo * pLeft;  // 0x0
    BSBTreeFile::PageInfo * pRight;  // 0x8
    unsigned int uiFlags;  // 0x10
    unsigned int uiData;  // 0x14
};

class PageFile {
public:
    struct Params {
        unsigned int uiMagic;  // 0x0
        unsigned int uiLogicalSize;  // 0x4
        unsigned int uiPageSize;  // 0x8
        unsigned int uiPageShift;  // 0xc
    };
    PageFile(const char * apPath, unsigned int auiPageSize, unsigned int auiInitialSize, BSSystemFile::AccessMode aeAccessMode, BSSystemFile::OpenMode aeOpenMode);
    ~PageFile();
    void Acquire();
    void Release();
    unsigned __int64 Allocate(unsigned int auiPageCount);
    unsigned __int64 Allocate();
    BSSystemFile::ErrorCode Read(void * apDest, unsigned __int64 auiPageIndex);
    BSSystemFile::ErrorCode Write(const void * apSrc, unsigned __int64 auiPageIndex);
    unsigned int QPageSize() const;
    bool QValid() const;
private:
    BSSystemFile File;  // 0x0
    unsigned int uiOwnerCount;  // 0x10
    unsigned int uiPhysicalSize;  // 0x14
    unsigned int uiLogicalSize;  // 0x18
    unsigned int uiPageSize;  // 0x1c
    unsigned int uiPageShift;  // 0x20
    bool bValid;  // 0x24
};

class PageInfoTable {
public:
    static unsigned int QRequiredTableSize(unsigned int auiPageCount);
    PageInfoTable(BSBTreeFile::PageInfo ** appTable, unsigned int auiTableSize, BSBTreeFile::PageInfo * apInfoA, unsigned int auiPageCount);
    ~PageInfoTable();
    static void MarkInfoDirty(BSBTreeFile::PageInfo *);
    static void IncInfoAcquireCount(BSBTreeFile::PageInfo *);
    bool AcquireInfo(BSBTreeFile::PageInfo *& arpPage, unsigned __int64 auiPageIndex, unsigned __int64 & aruiDirtyIndex);
    bool AcquireInfo(BSBTreeFile::PageInfo *& arpPage, unsigned __int64 auiPageIndex, unsigned __int64 & aruiDirtyIndex, unsigned __int64 & aruiCached, unsigned __int64 auiToAcquireIfCached);
    void ReleaseInfo(BSBTreeFile::PageInfo *& arpPage);
    void RemoveUnusedDirtyPages(const BSBTreeFile::PageInfo *& arpHead, bool abSort);
    void ReturnPageListToAvail(const BSBTreeFile::PageInfo *& arpHead);
    BSBTreeFile::PageInfo * QInfoA() const;
private:
    BSBTreeFile::PageInfo * AllocatePage(unsigned __int64 & aruiDirtyIndex);
    BSBTreeFile::PageInfo * PopLRU();
    void RemoveFromLRU(BSBTreeFile::PageInfo * apPage);
    void RemoveFromTable(const BSBTreeFile::PageInfo * apPage);
    static BSBTreeFile::PageInfo * QTombstone();
    BSBTreeFile::PageInfo * pAvail;  // 0x0
    BSBTreeFile::PageInfo * pLRU;  // 0x8
    BSBTreeFile::PageInfo ** ppTable;  // 0x10
    BSBTreeFile::PageInfo * pInfoA;  // 0x18
    unsigned int uiTableSize;  // 0x20
    unsigned int uiActiveCount;  // 0x24
    unsigned int uiDirtyOnLRU;  // 0x28
};

template <int T>
class PageCache : public BSBTreeFile::PageInfoTable {
    // TODO PageCache: DEPENDENT PageCache(BSBTreeFile::PageInfo **, DEPENDENT, BSBTreeFile::PageInfo *, DEPENDENT *, DEPENDENT)
    // TODO ~PageCache: DEPENDENT ~PageCache()
    // TODO QPageOfCache: DEPENDENT QPageOfCache(const DEPENDENT *)
    // TODO MarkDirty: DEPENDENT MarkDirty(const DEPENDENT *)
    // TODO IncAcquireCount: DEPENDENT IncAcquireCount(const DEPENDENT *)
    // TODO Release: DEPENDENT Release(DEPENDENT *&)
    // TODO ReleaseDirty: DEPENDENT ReleaseDirty(DEPENDENT *&)
    // TODO Acquire: DEPENDENT * Acquire(DEPENDENT, DEPENDENT &)
    // TODO Acquire: DEPENDENT * Acquire(DEPENDENT, DEPENDENT &, DEPENDENT &, DEPENDENT)
    // TODO QInfoToPage: DEPENDENT * QInfoToPage(const BSBTreeFile::PageInfo *)
    // TODO QPageToInfo: BSBTreeFile::PageInfo * QPageToInfo(const DEPENDENT *)
    // TODO pMemory: its type differs between instantiations, such as ?
    // TODO uiPageCount: its type differs between instantiations, such as unsigned int
};

class MemoryPager {
    MemoryPager(const BSBTreeFile::MemoryPager &);
protected:
    MemoryPager(unsigned int auiPageCount, unsigned int auiPageSize);
    ~MemoryPager();
public:
    bool AcquireRoot(void *& arpPage, unsigned __int64 & aruiRootPageIndex, unsigned int & aruiFresh);
    bool AllocatePage(void *& arpPage, unsigned __int64 & aruiPageIndex);
    void DeallocatePage(void * apPage);
    static bool Acquire(void *& arpPage, unsigned __int64 auiPageIndex);
    static void Release(void * apPage);
    static void ReleaseDirty(void * apPage);
    static void MarkDirty(const void * apPage);
    static void IncAcquireCount(const void * apPage);
    static void FlushUnusedDirtyPages();
private:
    BSBTreeFile::MemoryPager & operator=(const BSBTreeFile::MemoryPager &);
    unsigned int uiPageSize;  // 0x0
};

}  // namespace BSBTreeFile
