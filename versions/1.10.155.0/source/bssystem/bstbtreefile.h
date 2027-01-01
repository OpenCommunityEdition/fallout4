#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bssystem/bssystemfile.h"
#include <new>
#include <string.h>

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSSystem/BSTBTreeFile.h"

// B+ trees in pages of a file or of memory. The last four bytes of a page are its count of keys or entries, with the highest bit set in
// a leaf.
namespace BSBTreeFile {

static const unsigned int uiLeafFlagC = 0x80000000;

template <class Key, int PageSize>
struct PageBasics {
    enum { MaxKeys = ((PageSize - sizeof(unsigned int) - sizeof(unsigned __int64)) / (sizeof(Key) + sizeof(unsigned __int64))) & ~1 };

    enum { PageBytes = PageSize };

    // Keys less than KeyA[i] are in the page uiPageIndexA[i], the others in those after it.
    struct InteriorNode {
        Key KeyA[MaxKeys];
        unsigned __int64 uiPageIndexA[MaxKeys + 1];
    };
    typedef Key KeyType;

    static const unsigned int *QFlagsAddr(const void *apPage) {
        return reinterpret_cast<const unsigned int *>(static_cast<const char *>(apPage) + PageSize - sizeof(unsigned int));
    }
    static unsigned int *QFlagsAddr(void *apPage) {
        return reinterpret_cast<unsigned int *>(static_cast<char *>(apPage) + PageSize - sizeof(unsigned int));
    }

    // nullptr if the page is a leaf.
    static const InteriorNode *QInteriorNode(const void *apPage) {
        return *QFlagsAddr(apPage) & uiLeafFlagC ? nullptr : static_cast<const InteriorNode *>(apPage);
    }
    static InteriorNode *QInteriorNode(void *apPage) {
        return *QFlagsAddr(apPage) & uiLeafFlagC ? nullptr : static_cast<InteriorNode *>(apPage);
    }

    static void SetInteriorNode(void *apPage, unsigned int auiInitialCount) { *QFlagsAddr(apPage) = auiInitialCount; }
    static void SetLeafNode(void *apPage, unsigned int auiInitialCount) { *QFlagsAddr(apPage) = auiInitialCount | uiLeafFlagC; }

    static unsigned int QActiveCount(const InteriorNode *apNode) { return *QFlagsAddr(apNode); }
    static void SetActiveCount(InteriorNode *apNode, unsigned int auiCount) {
        BSASSERT(262, auiCount <= MaxKeys, "Invalid count");
        *QFlagsAddr(apNode) = auiCount;
    }

    static void ShiftRight(InteriorNode *apNode, unsigned int auiStart, unsigned int auiEnd);
    static void ShiftLeft(InteriorNode *apNode, unsigned int auiStart, unsigned int auiEnd);
    static void MoveToNode(InteriorNode *__restrict apDest, unsigned int auiDestPos, InteriorNode *__restrict apSrc,
                           unsigned int auiSourcePos, unsigned int auiCount);
    static void MoveLeft(InteriorNode *apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount);
    static void MoveRight(InteriorNode *apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
    static unsigned int QPosForKey(const InteriorNode *apNode, const Key &arKey);
    static void SetAt(InteriorNode *apNode, const Key &arKey, unsigned __int64 auiPageIndex, unsigned int auiPos);
    static bool TryInsertAt(InteriorNode *apNode, const Key &arKey, unsigned __int64 auiPageIndex, unsigned int auiPos);
    static void InsertSplit(InteriorNode *__restrict apDest, InteriorNode *__restrict apSrc, Key &arKeySplit, unsigned __int64 auiPageIndex,
                            unsigned int auiPos);
    static bool TryOverflowLeft(InteriorNode *__restrict apLeft, InteriorNode *__restrict apNode, const Key &arKey, unsigned __int64 auiPageIndex,
                                unsigned int auiPos, InteriorNode *__restrict apParent, unsigned int auiParentPos);
    static bool TryOverflowRight(InteriorNode *__restrict apRight, InteriorNode *__restrict apNode, const Key &arKey,
                                 unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode *__restrict apParent, unsigned int auiParentPos);
    static void RemoveAt(InteriorNode *__restrict apNode, unsigned int auiPos);
    static InteriorNode *Underflow(InteriorNode *__restrict apLeft, InteriorNode *__restrict apRight, InteriorNode *__restrict apNode,
                                   unsigned int auiDelPos, InteriorNode *__restrict apParent, unsigned int auiParentPos,
                                   unsigned int &aruiDirtyMask);
    static void InitializeRoot(InteriorNode *apNode, const Key &arKey, unsigned __int64 auiLeft, unsigned __int64 auiRight);
    static void Clear(InteriorNode *apNode) { SetActiveCount(apNode, 0); }
};

// Makes room at auiStart: the keys up to auiEnd go one place to the right.
template <class Key, int PageSize>
void PageBasics<Key, PageSize>::ShiftRight(InteriorNode *apNode, unsigned int auiStart, unsigned int auiEnd) {
    BSASSERT(270, auiStart <= auiEnd, "Invalid shift right");
    BSASSERT(271, auiEnd < MaxKeys, "Shift right overflow");
    unsigned int uiCount = auiEnd - auiStart;
    if (uiCount) {
        unsigned int uiKeyBytes = uiCount * sizeof(Key);
        unsigned int uiPageBytes = uiCount * sizeof(unsigned __int64);
        Key *pKeys = apNode->KeyA + auiStart;
        memmove_s(pKeys + 1, uiKeyBytes, pKeys, uiKeyBytes);
        memmove_s(apNode->uiPageIndexA + auiStart + 2, uiPageBytes, apNode->uiPageIndexA + 1 + auiStart, uiPageBytes);
    }
}

// Closes the gap at auiStart.
template <class Key, int PageSize>
void PageBasics<Key, PageSize>::ShiftLeft(InteriorNode *apNode, unsigned int auiStart, unsigned int auiEnd) {
    BSASSERT(286, auiStart <= auiEnd, "Invalid shift left");
    BSASSERT(287, auiEnd < MaxKeys, "Shift right overflow");
    unsigned int uiCount = auiEnd - auiStart;
    if (uiCount) {
        unsigned int uiKeyBytes = uiCount * sizeof(Key);
        unsigned int uiPageBytes = uiCount * sizeof(unsigned __int64);
        Key *pKeys = apNode->KeyA + auiStart;
        memmove_s(pKeys, uiKeyBytes, pKeys + 1, uiKeyBytes);
        memmove_s(apNode->uiPageIndexA + auiStart + 1, uiPageBytes, apNode->uiPageIndexA + 2 + auiStart, uiPageBytes);
    }
}

template <class Key, int PageSize>
void PageBasics<Key, PageSize>::MoveToNode(InteriorNode *__restrict apDest, unsigned int auiDestPos, InteriorNode *__restrict apSrc,
                                           unsigned int auiSourcePos, unsigned int auiCount) {
    BSASSERT(305, auiDestPos + auiCount <= MaxKeys, "Invalid destination offset or count.");
    BSASSERT(306, auiSourcePos + auiCount <= MaxKeys, "Invalid source offset or count.");
    if (auiCount) {
        unsigned int uiKeyBytes = auiCount * sizeof(Key);
        unsigned int uiPageBytes = auiCount * sizeof(unsigned __int64);
        memcpy_s(apDest->KeyA + auiDestPos, uiKeyBytes, apSrc->KeyA + auiSourcePos, uiKeyBytes);
        memcpy_s(apDest->uiPageIndexA + auiDestPos + 1, uiPageBytes, apSrc->uiPageIndexA + auiSourcePos + 1, uiPageBytes);
    }
}

template <class Key, int PageSize>
void PageBasics<Key, PageSize>::MoveLeft(InteriorNode *apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount) {
    BSASSERT(325, auiDest <= auiStart, "Invalid move left");
    BSASSERT(326, auiStart + auiCount <= MaxKeys, "Invalid move left");
    if (auiStart != auiDest && auiCount) {
        unsigned int uiKeyBytes = auiCount * sizeof(Key);
        unsigned int uiPageBytes = auiCount * sizeof(unsigned __int64);
        memmove_s(apNode->KeyA + auiDest, uiKeyBytes, apNode->KeyA + auiStart, uiKeyBytes);
        memmove_s(apNode->uiPageIndexA + auiDest + 1, uiPageBytes, apNode->uiPageIndexA + auiStart + 1, uiPageBytes);
    }
}

template <class Key, int PageSize>
void PageBasics<Key, PageSize>::MoveRight(InteriorNode *apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount) {
    BSASSERT(346, auiDest >= auiStart, "Invalid move right");
    if (auiDest != auiStart && auiCount) {
        unsigned int uiKeyBytes = auiCount * sizeof(Key);
        unsigned int uiPageBytes = auiCount * sizeof(unsigned __int64);
        memmove_s(apNode->KeyA + auiDest, uiKeyBytes, apNode->KeyA + auiStart, uiKeyBytes);
        memmove_s(apNode->uiPageIndexA + auiDest + 1, uiPageBytes, apNode->uiPageIndexA + auiStart + 1, uiPageBytes);
    }
}

// The index in uiPageIndexA of the page for a key.
template <class Key, int PageSize>
unsigned int PageBasics<Key, PageSize>::QPosForKey(const InteriorNode *apNode, const Key &arKey) {
    unsigned int uiLow = 0;
    unsigned int uiHigh = QActiveCount(apNode);
    while (uiLow < uiHigh) {
        unsigned int uiMid = (uiHigh + uiLow) / 2;
        if (arKey == apNode->KeyA[uiMid]) {
            uiHigh = uiMid;
            break;
        }
        if (arKey < apNode->KeyA[uiMid])
            uiHigh = uiMid;
        else
            uiLow = uiMid + 1;
    }
    return uiHigh;
}

template <class Key, int PageSize>
void PageBasics<Key, PageSize>::SetAt(InteriorNode *apNode, const Key &arKey, unsigned __int64 auiPageIndex, unsigned int auiPos) {
    new (&apNode->KeyA[auiPos]) Key(arKey);
    apNode->uiPageIndexA[auiPos + 1] = auiPageIndex;
}

template <class Key, int PageSize>
bool PageBasics<Key, PageSize>::TryInsertAt(InteriorNode *apNode, const Key &arKey, unsigned __int64 auiPageIndex, unsigned int auiPos) {
    unsigned int uiCount = QActiveCount(apNode);
    bool bRoom = uiCount < MaxKeys;
    if (bRoom) {
        ShiftRight(apNode, auiPos, uiCount);
        SetAt(apNode, arKey, auiPageIndex, auiPos);
        SetActiveCount(apNode, uiCount + 1);
    }
    return bRoom;
}

// Inserts into a full node, and moves its upper half to apDest. arKeySplit is the key to insert, and afterwards the one between the two.
template <class Key, int PageSize>
void PageBasics<Key, PageSize>::InsertSplit(InteriorNode *__restrict apDest, InteriorNode *__restrict apSrc, Key &arKeySplit,
                                            unsigned __int64 auiPageIndex, unsigned int auiPos) {
    const unsigned int uiHalf = MaxKeys / 2;
    unsigned __int64 uiFirst = auiPageIndex;
    if (auiPos < uiHalf) {
        Key key(arKeySplit);
        uiFirst = apSrc->uiPageIndexA[uiHalf];
        arKeySplit = apSrc->KeyA[uiHalf - 1];
        MoveToNode(apDest, 0, apSrc, uiHalf, uiHalf);
        ShiftRight(apSrc, auiPos, uiHalf - 1);
        SetAt(apSrc, key, auiPageIndex, auiPos);
    } else {
        unsigned int uiDestPos = 0;
        auiPos -= uiHalf;
        if (auiPos) {
            Key key(arKeySplit);
            uiFirst = apSrc->uiPageIndexA[uiHalf + 1];
            arKeySplit = apSrc->KeyA[uiHalf];
            MoveToNode(apDest, 0, apSrc, uiHalf + 1, auiPos - 1);
            SetAt(apDest, key, auiPageIndex, auiPos - 1);
            uiDestPos = auiPos;
        }
        if (uiDestPos < uiHalf)
            MoveToNode(apDest, uiDestPos, apSrc, uiHalf + uiDestPos, uiHalf - uiDestPos);
    }
    SetActiveCount(apDest, uiHalf);
    apDest->uiPageIndexA[0] = uiFirst;
    SetActiveCount(apSrc, uiHalf);
}

template <class Key, int PageSize>
void PageBasics<Key, PageSize>::RemoveAt(InteriorNode *__restrict apNode, unsigned int auiPos) {
    unsigned int uiCount = QActiveCount(apNode) - 1;
    ShiftLeft(apNode, auiPos - 1, uiCount);
    SetActiveCount(apNode, uiCount);
}

template <class Key, int PageSize>
void PageBasics<Key, PageSize>::InitializeRoot(InteriorNode *apNode, const Key &arKey, unsigned __int64 auiLeft, unsigned __int64 auiRight) {
    new (&apNode->KeyA[0]) Key(arKey);
    apNode->uiPageIndexA[0] = auiLeft;
    apNode->uiPageIndexA[1] = auiRight;
    SetActiveCount(apNode, 1);
}

// Leaves whose entries all have one size and contain their key. BalancedInserts says whether an insertion into a full leaf first tries the
// leaves beside it.
template <class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    enum { MaxEntries = ((PageSize - sizeof(unsigned int)) / sizeof(Entry)) & ~1 };
    enum { BalancedInserts = 1 };

    struct LeafNode {
        Entry EntryA[MaxEntries];
    };
    typedef PageBasics<Key, PageSize> BaseType;
    typedef Key KeyType;
    typedef Entry EntryType;
    typedef typename BaseType::InteriorNode InteriorNode;

    static unsigned int QActiveCount(const LeafNode *apNode) { return *BaseType::QFlagsAddr(apNode) & ~uiLeafFlagC; }
    static void SetActiveCount(LeafNode *apNode, unsigned int auiCount) { *BaseType::QFlagsAddr(apNode) = auiCount | uiLeafFlagC; }

    static LeafNode *QLeafNode(void *apPage) { return *BaseType::QFlagsAddr(apPage) & uiLeafFlagC ? static_cast<LeafNode *>(apPage) : nullptr; }
    static const LeafNode *QLeafNode(const void *apPage) {
        return *BaseType::QFlagsAddr(apPage) & uiLeafFlagC ? static_cast<const LeafNode *>(apPage) : nullptr;
    }

    static bool Search(const LeafNode *apNode, const Key &arKey, unsigned int &aruiPos);
    static bool GetAt(LeafNode *apNode, unsigned int auiPos, Entry &arEntry);
    static bool TryReplaceAt(LeafNode *apNode, const Entry &arEntry, unsigned int auiPos, Entry &arPrevious);
    static bool TryReplaceAt(LeafNode *apNode, const Entry &arEntry, unsigned int auiPos);
    static bool TryInsertAt(LeafNode *apNode, const Entry &arEntry, unsigned int auiPos);
    static void InsertSplit(LeafNode *__restrict apDest, LeafNode *__restrict apSrc, const Entry &arEntry, unsigned int auiPos, Key &arKeySplit);
    static bool BalancedInsert(LeafNode *__restrict apLeft, LeafNode *__restrict apRight, LeafNode *__restrict apNode, const Entry &arEntry,
                               unsigned int auiPos, InteriorNode *__restrict apParent, unsigned int auiParentPos, unsigned int &aruiDirtyFlags);
    static bool TryRemoveAt(LeafNode *__restrict apNode, Entry &arPrev, unsigned int auiPos, unsigned int &aruiUnderflow);
    static LeafNode *Underflow(LeafNode *__restrict apLeft, LeafNode *__restrict apRight, LeafNode *__restrict apNode,
                               InteriorNode *__restrict apParent, unsigned int auiParentPos, unsigned int &aruiDirtyMask);

    template <class Functor>
    static void ClearEach(LeafNode *apNode, Functor &aFunctor) {
        for (unsigned int i = 0; i < QActiveCount(apNode); ++i)
            aFunctor(apNode->EntryA[i]);
        SetActiveCount(apNode, 0);
    }

private:
    static void MoveToNode(LeafNode *__restrict apDest, unsigned int auiDestPos, LeafNode *__restrict apSrc, unsigned int auiSrcPos,
                           unsigned int auiCount);
    static void ShiftRight(LeafNode *apNode, unsigned int auiStart, unsigned int auiEnd);
    static void ShiftLeft(LeafNode *apNode, unsigned int auiStart, unsigned int auiEnd);
    static void MoveRight(LeafNode *apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
    static void MoveLeft(LeafNode *apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount);
};

// Whether the key is there. aruiPos is its place, or where it would have to be inserted.
template <class Entry, class Key, int PageSize>
bool PGFSEDL<Entry, Key, PageSize>::Search(const LeafNode *apNode, const Key &arKey, unsigned int &aruiPos) {
    unsigned int uiCount = QActiveCount(apNode);
    unsigned int uiLow = 0;
    unsigned int uiHigh = uiCount;
    while (uiLow < uiHigh) {
        unsigned int uiMid = (uiHigh + uiLow) / 2;
        if (!(apNode->EntryA[uiMid].QKey() < arKey))
            uiHigh = uiMid;
        else
            uiLow = uiMid + 1;
    }
    aruiPos = uiHigh;
    return uiHigh < uiCount && apNode->EntryA[uiHigh].QKey() == arKey;
}

template <class Entry, class Key, int PageSize>
bool PGFSEDL<Entry, Key, PageSize>::GetAt(LeafNode *apNode, unsigned int auiPos, Entry &arEntry) {
    bool bValid = auiPos < QActiveCount(apNode);
    if (bValid)
        arEntry = apNode->EntryA[auiPos];
    return bValid;
}

template <class Entry, class Key, int PageSize>
bool PGFSEDL<Entry, Key, PageSize>::TryReplaceAt(LeafNode *apNode, const Entry &arEntry, unsigned int auiPos, Entry &arPrevious) {
    arPrevious = apNode->EntryA[auiPos];
    apNode->EntryA[auiPos] = arEntry;
    return true;
}

template <class Entry, class Key, int PageSize>
bool PGFSEDL<Entry, Key, PageSize>::TryReplaceAt(LeafNode *apNode, const Entry &arEntry, unsigned int auiPos) {
    apNode->EntryA[auiPos] = arEntry;
    return true;
}

template <class Entry, class Key, int PageSize>
bool PGFSEDL<Entry, Key, PageSize>::TryInsertAt(LeafNode *apNode, const Entry &arEntry, unsigned int auiPos) {
    unsigned int uiCount = QActiveCount(apNode);
    if (uiCount >= MaxEntries)
        return false;
    ShiftRight(apNode, auiPos, uiCount);
    new (&apNode->EntryA[auiPos]) Entry(arEntry);
    SetActiveCount(apNode, uiCount + 1);
    return true;
}

// Inserts into a full leaf, and moves its upper half to apDest. arKeySplit is the last key of the lower half.
template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::InsertSplit(LeafNode *__restrict apDest, LeafNode *__restrict apSrc, const Entry &arEntry,
                                                unsigned int auiPos, Key &arKeySplit) {
    const unsigned int uiHalf = MaxEntries / 2;
    if (auiPos < uiHalf) {
        MoveToNode(apDest, 0, apSrc, uiHalf, uiHalf);
        ShiftRight(apSrc, auiPos, uiHalf);
        new (&apSrc->EntryA[auiPos]) Entry(arEntry);
        SetActiveCount(apSrc, uiHalf + 1);
        SetActiveCount(apDest, uiHalf);
        arKeySplit = apSrc->EntryA[uiHalf].QKey();
    } else {
        auiPos -= uiHalf;
        MoveToNode(apDest, 0, apSrc, uiHalf, auiPos);
        new (&apDest->EntryA[auiPos]) Entry(arEntry);
        MoveToNode(apDest, auiPos + 1, apSrc, uiHalf + auiPos, uiHalf - auiPos);
        SetActiveCount(apSrc, uiHalf);
        SetActiveCount(apDest, uiHalf + 1);
        arKeySplit = apSrc->EntryA[uiHalf - 1].QKey();
    }
}

template <class Entry, class Key, int PageSize>
bool PGFSEDL<Entry, Key, PageSize>::TryRemoveAt(LeafNode *__restrict apNode, Entry &arPrev, unsigned int auiPos, unsigned int &aruiUnderflow) {
    unsigned int uiCount = QActiveCount(apNode);
    if (auiPos >= uiCount)
        return false;
    --uiCount;
    arPrev = apNode->EntryA[auiPos];
    ShiftLeft(apNode, auiPos, uiCount);
    SetActiveCount(apNode, uiCount);
    aruiUnderflow = uiCount < MaxEntries / 2;
    return true;
}

template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::MoveToNode(LeafNode *__restrict apDest, unsigned int auiDestPos, LeafNode *__restrict apSrc,
                                               unsigned int auiSrcPos, unsigned int auiCount) {
    if (auiCount) {
        unsigned int uiBytes = auiCount * sizeof(Entry);
        memcpy_s(apDest->EntryA + auiDestPos, uiBytes, apSrc->EntryA + auiSrcPos, uiBytes);
    }
}

template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::ShiftRight(LeafNode *apNode, unsigned int auiStart, unsigned int auiEnd) {
    unsigned int uiCount = auiEnd - auiStart;
    if (uiCount) {
        unsigned int uiBytes = uiCount * sizeof(Entry);
        Entry *pEntries = apNode->EntryA + auiStart;
        memmove_s(pEntries + 1, uiBytes, pEntries, uiBytes);
    }
}

template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::ShiftLeft(LeafNode *apNode, unsigned int auiStart, unsigned int auiEnd) {
    unsigned int uiCount = auiEnd - auiStart;
    if (uiCount) {
        unsigned int uiBytes = uiCount * sizeof(Entry);
        Entry *pEntries = apNode->EntryA + auiStart;
        memmove_s(pEntries, uiBytes, pEntries + 1, uiBytes);
    }
}

template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::MoveRight(LeafNode *apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount) {
    if (auiDest != auiStart && auiCount) {
        unsigned int uiBytes = auiCount * sizeof(Entry);
        memmove_s(apNode->EntryA + auiDest, uiBytes, apNode->EntryA + auiStart, uiBytes);
    }
}

template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::MoveLeft(LeafNode *apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount) {
    if (auiStart != auiDest && auiCount) {
        unsigned int uiBytes = auiCount * sizeof(Entry);
        memmove_s(apNode->EntryA + auiDest, uiBytes, apNode->EntryA + auiStart, uiBytes);
    }
}

// The tree. Pager gets and returns the pages.
template <class Pager, class LeafType, int MaxDepth>
class BPTree : public LeafType {
public:
    typedef typename LeafType::KeyType KeyType;
    typedef typename LeafType::EntryType EntryType;
    typedef typename LeafType::BaseType PB;
    typedef typename LeafType::InteriorNode InteriorNode;
    typedef typename LeafType::LeafNode LeafNode;

    struct NOOPFunctor {
        void operator()(const EntryType &) {}
    };

    class PagePtr {
    public:
        PagePtr() : pV(nullptr) {}
        ~PagePtr() {}
        PagePtr(InteriorNode *aRhs) : pIN(aRhs) {}
        PagePtr(LeafNode *aRhs) : pLN(aRhs) {}
        PagePtr(void *aRhs) : pV(aRhs) {}
        PagePtr(const PagePtr &aRhs) : pV(aRhs.pV) {}

        operator const InteriorNode *() const { return pIN; }
        operator InteriorNode *() const { return pIN; }
        operator const LeafNode *() const { return pLN; }
        operator LeafNode *() const { return pLN; }
        operator const void *() const { return pV; }
        operator void *() const { return pV; }
        operator bool() const { return pV != nullptr; }
        bool operator!() const { return pV == nullptr; }

        const PagePtr &operator=(const PagePtr &arRhs) {
            pV = arRhs.pV;
            return *this;
        }
        const PagePtr &operator=(InteriorNode *arRhs) {
            pIN = arRhs;
            return *this;
        }
        const PagePtr &operator=(LeafNode *arRhs) {
            pLN = arRhs;
            return *this;
        }
        const PagePtr &operator=(void *arRhs) {
            pV = arRhs;
            return *this;
        }

        bool operator==(const PagePtr &arRhs) const { return pV == arRhs.pV; }
        bool operator==(const void *arRhs) const { return pV == arRhs; }
        bool operator==(const InteriorNode *arRhs) const { return pIN == arRhs; }
        bool operator==(const LeafNode *arRhs) const { return pLN == arRhs; }
        bool operator!=(const PagePtr &arRhs) const { return pV != arRhs.pV; }
        bool operator!=(const void *arRhs) const { return pV != arRhs; }
        bool operator!=(const InteriorNode *arRhs) const { return pIN != arRhs; }
        bool operator!=(const LeafNode *arRhs) const { return pLN != arRhs; }

    private:
        union {
            InteriorNode *pIN;
            LeafNode *pLN;
            void *pV;
        };
    };

    // A place in the tree: the pages from the root down to a leaf, and the position in each.
    struct Cursor {
        struct PageEntry {
            PageEntry() : uiPageIndex(0) {}

            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };

        Cursor() : uiDepth(0) { memset(uiPosA, 0, sizeof(uiPosA)); }
        ~Cursor() {}

        PageEntry PageA[MaxDepth];
        unsigned int uiPosA[MaxDepth];
        unsigned int uiDepth;
    };

    BPTree(Pager *apFPol);
    ~BPTree() {}

    unsigned int QSize() const { return uiActive; }

    bool CursorGoto(Cursor &arCursor, const KeyType &arKey) const;
    bool CursorGetAt(const Cursor &arCursor, EntryType &arEntry) const;
    bool CursorNext(Cursor &arCursor, EntryType &arEntry) const;
    bool CursorAdvance(Cursor &arCursor) const;
    bool CursorInsertAt(Cursor &arCursor, const EntryType &arEntry, EntryType &arPrevious, bool abKeyFound);
    bool CursorInsert(Cursor &arCursor, const EntryType &arEntry);
    bool CursorInsert(Cursor &arCursor, const EntryType &arEntry, EntryType &arPrevious);
    bool CursorRemoveAt(Cursor &arCursor, EntryType &arPrev);
    void CursorRelease(Cursor &arCursor) const;

    // Empties the tree. The functor gets each entry before.
    template <class Functor>
    void CursorClearEach(Cursor &arCursor, Functor &aFunctor);
    void CursorClear(Cursor &arCursor) {
        NOOPFunctor functor;
        CursorClearEach(arCursor, functor);
    }

private:
    bool CursorBalancedInsert(Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry, unsigned int auiLeafPos, unsigned int auiParentIndex,
                              BSIntToType<0>);
    bool CursorBalancedInsert(Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry, unsigned int auiLeafPos, unsigned int auiParentIndex,
                              BSIntToType<1>);
    bool CursorTrySiblingOverflow(const Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry, unsigned int auiLeafPos,
                                  unsigned int auiParentIndex) const;
    bool CursorInsertSplitNonRoot(Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry, unsigned int auiLeafPos,
                                  unsigned int auiParentIndex);
    bool CursorUnderflow(Cursor &arCursor, LeafNode *apLeaf, unsigned int auiParentIndex);

    unsigned int GetSiblings(PagePtr &arpLeft, PagePtr &arpRight, const InteriorNode *apParent, unsigned int auiPos) const;
    bool GetLeftSibling(PagePtr &arpSibling, const InteriorNode *apParent, unsigned int auiPos) const;
    bool GetRightSibling(PagePtr &arpSibling, const InteriorNode *apParent, unsigned int auiPos) const;
    bool GetPage(PagePtr &arResult, unsigned __int64 auiPageIndex) const;
    bool NewPage(PagePtr &arResult, unsigned __int64 &aruiPageIndex) const;
    void NewRoot(const KeyType &arKey, unsigned __int64 auiRight);

    Pager *pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

template <class Pager, class LeafType, int MaxDepth>
BPTree<Pager, LeafType, MaxDepth>::BPTree(Pager *apFPol) : pFPol(apFPol), uiRootPageIndex(0), uiActive(0), uiDepth(0) {
    void *pPage = nullptr;
    unsigned int uiFresh = 0;
    bool bAcquired = pFPol->AcquireRoot(pPage, uiRootPageIndex, uiFresh);
    pRoot = pPage;
    if (uiFresh)
        PB::SetLeafNode(pRoot, 0);
    uiDepth += bAcquired;
}

// Whether the key is in the tree. The cursor is then at it, otherwise where it would have to be.
template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorGoto(Cursor &arCursor, const KeyType &arKey) const {
    bool bFound = false;
    unsigned int uiLevel = 0;
    if (arCursor.PageA[0].pPage != pRoot) {
        arCursor.PageA[0].pPage = pRoot;
        arCursor.PageA[0].uiPageIndex = uiRootPageIndex;
    }
    do {
        const InteriorNode *pNode = PB::QInteriorNode(static_cast<const void *>(arCursor.PageA[uiLevel].pPage));
        if (pNode) {
            unsigned int uiPos = PB::QPosForKey(pNode, arKey);
            arCursor.uiPosA[uiLevel] = uiPos;
            ++uiLevel;
            if (arCursor.PageA[uiLevel].uiPageIndex != pNode->uiPageIndexA[uiPos]) {
                GetPage(arCursor.PageA[uiLevel].pPage, pNode->uiPageIndexA[uiPos]);
                arCursor.PageA[uiLevel].uiPageIndex = pNode->uiPageIndexA[uiPos];
            }
        } else {
            bFound = LeafType::Search(arCursor.PageA[uiLevel].pPage, arKey, arCursor.uiPosA[uiLevel]);
            ++uiLevel;
        }
    } while (uiLevel < uiDepth);
    arCursor.uiDepth = uiLevel;
    return bFound;
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorGetAt(const Cursor &arCursor, EntryType &arEntry) const {
    unsigned int uiLevel = uiDepth - 1;
    return arCursor.uiDepth == uiDepth && LeafType::GetAt(arCursor.PageA[uiLevel].pPage, arCursor.uiPosA[uiLevel], arEntry);
}

// Gets the entry at the cursor, and moves the cursor to the next.
template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorNext(Cursor &arCursor, EntryType &arEntry) const {
    unsigned int uiLeaf = uiDepth - 1;
    bool bFound = LeafType::GetAt(arCursor.PageA[uiLeaf].pPage, arCursor.uiPosA[uiLeaf], arEntry);
    if (bFound) {
        ++arCursor.uiPosA[arCursor.uiDepth - 1];
        return bFound;
    }
    if (uiDepth <= 1)
        return false;

    // Up to the first page that has another one on the right, then down along its left side.
    unsigned int uiLevel = arCursor.uiDepth - 2;
    do {
        InteriorNode *pNode = arCursor.PageA[uiLevel].pPage;
        unsigned int uiPos = arCursor.uiPosA[uiLevel] + 1;
        if (uiPos > PB::QActiveCount(pNode)) {
            if (uiLevel == 0)
                return false;
            --uiLevel;
            continue;
        }
        pNode = PB::QInteriorNode(static_cast<void *>(pNode));
        do {
            arCursor.uiPosA[uiLevel] = uiPos;
            ++uiLevel;
            GetPage(arCursor.PageA[uiLevel].pPage, pNode->uiPageIndexA[uiPos]);
            arCursor.PageA[uiLevel].uiPageIndex = pNode->uiPageIndexA[uiPos];
            pNode = PB::QInteriorNode(static_cast<void *>(arCursor.PageA[uiLevel].pPage));
            uiPos = 0;
        } while (pNode);
        arCursor.uiPosA[uiLevel] = 0;
        bFound = CursorGetAt(arCursor, arEntry);
        ++arCursor.uiPosA[uiLevel];
    } while (!bFound);
    return bFound;
}

// Inserts at the cursor, which CursorGoto has set for the key of the entry.
template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorInsertAt(Cursor &arCursor, const EntryType &arEntry, EntryType &arPrevious, bool abKeyFound) {
    unsigned int uiLevel = arCursor.uiDepth;
    if (uiLevel != uiDepth)
        return false;
    --uiLevel;
    unsigned int uiPos = arCursor.uiPosA[uiLevel];
    LeafNode *pLeaf = arCursor.PageA[uiLevel].pPage;
    if (abKeyFound)
        return LeafType::TryReplaceAt(pLeaf, arEntry, uiPos, arPrevious);

    bool bInserted = LeafType::TryInsertAt(pLeaf, arEntry, uiPos);
    if (!bInserted) {
        if (uiLevel > 0) {
            bInserted = CursorBalancedInsert(arCursor, pLeaf, arEntry, uiPos, uiLevel - 1, BSIntToType<LeafType::BalancedInserts>());
        } else {
            KeyType keySplit;
            PagePtr pRight;
            unsigned __int64 uiRight = 0;
            bInserted = NewPage(pRight, uiRight);
            if (bInserted) {
                LeafType::InsertSplit(pRight, pLeaf, arEntry, uiPos, keySplit);
                NewRoot(keySplit, uiRight);
            }
        }
    }
    if (bInserted)
        ++uiActive;
    return bInserted;
}

template <class Pager, class LeafType, int MaxDepth>
void BPTree<Pager, LeafType, MaxDepth>::CursorRelease(Cursor &arCursor) const {
    if (arCursor.uiDepth) {
        unsigned int uiLevel = arCursor.uiDepth - 1;
        do {
            arCursor.PageA[uiLevel].uiPageIndex = 0;
            arCursor.uiPosA[uiLevel] = 0;
        } while (uiLevel--);
        arCursor.uiDepth = 0;
    }
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorBalancedInsert(Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry, unsigned int auiLeafPos,
                                                            unsigned int auiParentIndex, BSIntToType<0>) {
    return CursorInsertSplitNonRoot(arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex);
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorBalancedInsert(Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry, unsigned int auiLeafPos,
                                                            unsigned int auiParentIndex, BSIntToType<1>) {
    return CursorTrySiblingOverflow(arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex) ||
           CursorInsertSplitNonRoot(arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex);
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorTrySiblingOverflow(const Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry,
                                                                unsigned int auiLeafPos, unsigned int auiParentIndex) const {
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];
    InteriorNode *pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr pLeft;
    PagePtr pRight;
    unsigned int uiDirtyFlags;
    return GetSiblings(pLeft, pRight, pParent, uiParentPos) != 0 && LeafType::BalancedInsert(pLeft, pRight, apLeaf, arEntry, auiLeafPos, pParent, uiParentPos, uiDirtyFlags);
}

template <class Pager, class LeafType, int MaxDepth>
unsigned int BPTree<Pager, LeafType, MaxDepth>::GetSiblings(PagePtr &arpLeft, PagePtr &arpRight, const InteriorNode *apParent,
                                                           unsigned int auiPos) const {
    unsigned int uiCount = GetLeftSibling(arpLeft, apParent, auiPos);
    uiCount += GetRightSibling(arpRight, apParent, auiPos);
    return uiCount;
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::GetLeftSibling(PagePtr &arpSibling, const InteriorNode *apParent, unsigned int auiPos) const {
    return auiPos > 0 ? GetPage(arpSibling, apParent->uiPageIndexA[auiPos - 1]) : false;
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::GetRightSibling(PagePtr &arpSibling, const InteriorNode *apParent, unsigned int auiPos) const {
    ++auiPos;
    return auiPos <= PB::QActiveCount(apParent) ? GetPage(arpSibling, apParent->uiPageIndexA[auiPos]) : false;
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::GetPage(PagePtr &arResult, unsigned __int64 auiPageIndex) const {
    void *pPage = nullptr;
    bool bAcquired = pFPol->Acquire(pPage, auiPageIndex);
    arResult = pPage;
    return bAcquired;
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::NewPage(PagePtr &arResult, unsigned __int64 &aruiPageIndex) const {
    void *pPage = nullptr;
    bool bAllocated = pFPol->AllocatePage(pPage, aruiPageIndex);
    arResult = pPage;
    return bAllocated;
}

// The root stays where it is: what was in it goes to a new page, on the left.
template <class Pager, class LeafType, int MaxDepth>
void BPTree<Pager, LeafType, MaxDepth>::NewRoot(const KeyType &arKey, unsigned __int64 auiRight) {
    PagePtr pLeft;
    unsigned __int64 uiLeft = 0;
    if (NewPage(pLeft, uiLeft)) {
        memcpy_s(static_cast<void *>(pLeft), PB::PageBytes, static_cast<const void *>(pRoot), PB::PageBytes);
        PB::InitializeRoot(pRoot, arKey, uiLeft, auiRight);
        ++uiDepth;
    }
}

struct PageInfo {
    PageInfo *pLeft;
    PageInfo *pRight;
    unsigned int uiFlags;
    unsigned int uiData;
};

class PageFile {
public:
    struct Params {
        unsigned int uiMagic;
        unsigned int uiLogicalSize;
        unsigned int uiPageSize;
        unsigned int uiPageShift;
    };
    PageFile(const char *apPath, unsigned int auiPageSize, unsigned int auiInitialSize, BSSystemFile::AccessMode aeAccessMode, BSSystemFile::OpenMode aeOpenMode);
    ~PageFile();
    void Acquire();
    void Release();
    unsigned __int64 Allocate(unsigned int auiPageCount);
    unsigned __int64 Allocate();
    BSSystemFile::ErrorCode Read(void *apDest, unsigned __int64 auiPageIndex);
    BSSystemFile::ErrorCode Write(const void *apSrc, unsigned __int64 auiPageIndex);
    unsigned int QPageSize() const;
    bool QValid() const;
private:
    BSSystemFile File;
    unsigned int uiOwnerCount;
    unsigned int uiPhysicalSize;
    unsigned int uiLogicalSize;
    unsigned int uiPageSize;
    unsigned int uiPageShift;
    bool bValid;
};

class PageInfoTable {
public:
    static unsigned int QRequiredTableSize(unsigned int auiPageCount);
    PageInfoTable(PageInfo **appTable, unsigned int auiTableSize, PageInfo *apInfoA, unsigned int auiPageCount);
    ~PageInfoTable();
    static void MarkInfoDirty(PageInfo *apInfo);
    static void IncInfoAcquireCount(PageInfo *apInfo);
    bool AcquireInfo(PageInfo *&arpPage, unsigned __int64 auiPageIndex, unsigned __int64 &aruiDirtyIndex);
    bool AcquireInfo(PageInfo *&arpPage, unsigned __int64 auiPageIndex, unsigned __int64 &aruiDirtyIndex, unsigned __int64 &aruiCached, unsigned __int64 auiToAcquireIfCached);
    void ReleaseInfo(PageInfo *&arpPage);
    void RemoveUnusedDirtyPages(const PageInfo *&arpHead, bool abSort);
    void ReturnPageListToAvail(const PageInfo *&arpHead);
    PageInfo *QInfoA() const { return pInfoA; }
private:
    PageInfo *AllocatePage(unsigned __int64 &aruiDirtyIndex);
    PageInfo *PopLRU();
    void RemoveFromLRU(PageInfo *apPage);
    void RemoveFromTable(const PageInfo *apPage);
    static PageInfo *QTombstone();
    PageInfo *pAvail;
    PageInfo *pLRU;
    PageInfo **ppTable;
    PageInfo *pInfoA;
    unsigned int uiTableSize;
    unsigned int uiActiveCount;
    unsigned int uiDirtyOnLRU;
};

// Pages of PageShift bits in memory, with what PageInfoTable knows of them.
template <int PageShift>
class PageCache : public PageInfoTable {
public:
    PageCache(PageInfo **appTable, unsigned int auiTableSize, PageInfo *apInfoA, char *apMemory, unsigned int auiPageCount)
        : PageInfoTable(appTable, auiTableSize, apInfoA, auiPageCount), pMemory(apMemory), uiPageCount(auiPageCount) {}
    ~PageCache() {}

    void Release(void *&arpPage) {
        PageInfo *pInfo = QPageToInfo(arpPage);
        ReleaseInfo(pInfo);
        if (!pInfo)
            arpPage = nullptr;
    }

    // nullptr if there is no page free.
    void *Acquire(unsigned __int64 auiPageIndex, unsigned __int64 &aruiDirtyIndex) {
        PageInfo *pInfo = nullptr;
        return AcquireInfo(pInfo, auiPageIndex, aruiDirtyIndex) ? QInfoToPage(pInfo) : nullptr;
    }
    void *Acquire(unsigned __int64 auiPageIndex, unsigned __int64 &aruiDirtyIndex, unsigned __int64 &aruiCached,
                  unsigned __int64 auiToAcquireIfCached) {
        PageInfo *pInfo = nullptr;
        return AcquireInfo(pInfo, auiPageIndex, aruiDirtyIndex, aruiCached, auiToAcquireIfCached) ? QInfoToPage(pInfo) : nullptr;
    }

    void MarkDirty(const void *apPage) { MarkInfoDirty(QPageToInfo(apPage)); }
    void IncAcquireCount(const void *apPage) { IncInfoAcquireCount(QPageToInfo(apPage)); }

    void *QInfoToPage(const PageInfo *apInfo) const { return pMemory + ((apInfo - QInfoA()) << PageShift); }
    PageInfo *QPageToInfo(const void *apPage) const {
        return QInfoA() + (static_cast<unsigned __int64>(static_cast<const char *>(apPage) - pMemory) >> PageShift);
    }

private:
    char *pMemory;
    unsigned int uiPageCount;
};

class MemoryPager {
    MemoryPager(const MemoryPager &);
protected:
    MemoryPager(unsigned int auiPageCount, unsigned int auiPageSize);
    ~MemoryPager();
public:
    bool AcquireRoot(void *&arpPage, unsigned __int64 &aruiRootPageIndex, unsigned int &aruiFresh);
    bool AllocatePage(void *&arpPage, unsigned __int64 &aruiPageIndex);
    void DeallocatePage(void *apPage);
    static bool Acquire(void *&arpPage, unsigned __int64 auiPageIndex) {
        arpPage = reinterpret_cast<void *>(auiPageIndex);
        return true;
    }
    static void Release(void *apPage) {}
    static void ReleaseDirty(void *apPage) {}
    static void MarkDirty(const void *apPage) {}
    static void IncAcquireCount(const void *apPage) {}
    static void FlushUnusedDirtyPages();
private:
    MemoryPager &operator=(const MemoryPager &);
    unsigned int uiPageSize;
};

}
