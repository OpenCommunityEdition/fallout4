#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/win32/bsmemoryutility_win32.inl"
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
    static bool TryOverflowLeft(InteriorNode *__restrict apLeft, InteriorNode *__restrict apNode, const Key &arKey,
                                unsigned __int64 auiPageIndex,
                                unsigned int auiPos, InteriorNode *__restrict apParent, unsigned int auiParentPos);
    static bool TryOverflowRight(InteriorNode *__restrict apRight, InteriorNode *__restrict apNode, const Key &arKey,
                                 unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode *__restrict apParent,
                                 unsigned int auiParentPos);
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
    BSASSERT(270, auiEnd >= auiStart, "Invalid shift right");
    BSASSERT(271, auiEnd < MaxKeys, "Shift right overflow");
    unsigned int uiShift = auiEnd - auiStart;
    if (uiShift) {
        unsigned int uiKeyShiftSize = uiShift * sizeof(Key);
        unsigned int uiPageShiftSize = uiShift * sizeof(unsigned __int64);
        BSmemmove(apNode->KeyA + auiStart + 1, uiKeyShiftSize, apNode->KeyA + auiStart, uiKeyShiftSize);
        BSmemmove(apNode->uiPageIndexA + auiStart + 2, uiPageShiftSize, apNode->uiPageIndexA + auiStart + 1, uiPageShiftSize);
    }
}

// Closes the gap at auiStart.
template <class Key, int PageSize>
void PageBasics<Key, PageSize>::ShiftLeft(InteriorNode *apNode, unsigned int auiStart, unsigned int auiEnd) {
    BSASSERT(286, auiEnd >= auiStart, "Invalid shift left");
    BSASSERT(287, auiEnd < MaxKeys, "Shift right overflow");
    unsigned int uiShift = auiEnd - auiStart;
    if (uiShift) {
        unsigned int uiKeyShiftSize = uiShift * sizeof(Key);
        unsigned int uiPageShiftSize = uiShift * sizeof(unsigned __int64);
        BSmemmove(apNode->KeyA + auiStart, uiKeyShiftSize, apNode->KeyA + auiStart + 1, uiKeyShiftSize);
        BSmemmove(apNode->uiPageIndexA + auiStart + 1, uiPageShiftSize, apNode->uiPageIndexA + auiStart + 2, uiPageShiftSize);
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
        BSmemcpy(apDest->KeyA + auiDestPos, uiKeyBytes, apSrc->KeyA + auiSourcePos, uiKeyBytes);
        BSmemcpy(apDest->uiPageIndexA + auiDestPos + 1, uiPageBytes, apSrc->uiPageIndexA + auiSourcePos + 1, uiPageBytes);
    }
}

template <class Key, int PageSize>
void PageBasics<Key, PageSize>::MoveLeft(InteriorNode *apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount) {
    BSASSERT(325, auiDest <= auiStart, "Invalid move left");
    BSASSERT(326, auiStart + auiCount <= MaxKeys, "Invalid move left");
    if (auiStart != auiDest && auiCount) {
        unsigned int uiKeyBytes = auiCount * sizeof(Key);
        unsigned int uiPageBytes = auiCount * sizeof(unsigned __int64);
        BSmemmove(apNode->KeyA + auiDest, uiKeyBytes, apNode->KeyA + auiStart, uiKeyBytes);
        BSmemmove(apNode->uiPageIndexA + auiDest + 1, uiPageBytes, apNode->uiPageIndexA + auiStart + 1, uiPageBytes);
    }
}

template <class Key, int PageSize>
void PageBasics<Key, PageSize>::MoveRight(InteriorNode *apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount) {
    BSASSERT(346, auiDest >= auiStart, "Invalid move right");
    BSASSERT(347, auiDest + auiCount <= MaxKeys, "Invalid move right");
    if (auiDest != auiStart && auiCount) {
        unsigned int uiKeyBytes = auiCount * sizeof(Key);
        unsigned int uiPageBytes = auiCount * sizeof(unsigned __int64);
        BSmemmove(apNode->KeyA + auiDest, uiKeyBytes, apNode->KeyA + auiStart, uiKeyBytes);
        BSmemmove(apNode->uiPageIndexA + auiDest + 1, uiPageBytes, apNode->uiPageIndexA + auiStart + 1, uiPageBytes);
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

// Inserts into a full node, after the left sibling has taken as many keys as make the two about equal. False if that one is full as well.
template <class Key, int PageSize>
bool PageBasics<Key, PageSize>::TryOverflowLeft(InteriorNode *__restrict apLeft, InteriorNode *__restrict apNode, const Key &arKey,
                                                unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode *__restrict apParent,
                                                unsigned int auiParentPos) {
    unsigned int uiLeftCount = QActiveCount(apLeft);
    bool bRoom = uiLeftCount < MaxKeys;
    if (bRoom) {
        unsigned int uiKeep = (uiLeftCount + MaxKeys) / 2;
        unsigned int uiMove = MaxKeys - uiKeep;
        unsigned int uiLast = uiMove - 1;

        // The key in the parent goes down to the left node, and another one takes its place.
        BSmemcpy(&apLeft->KeyA[uiLeftCount], sizeof(Key), apParent->KeyA + auiParentPos - 1, sizeof(Key));
        apLeft->uiPageIndexA[uiLeftCount + 1] = apNode->uiPageIndexA[0];
        if (uiLast < auiPos) {
            MoveToNode(apLeft, uiLeftCount + 1, apNode, 0, uiLast);
            BSmemcpy(apParent->KeyA + auiParentPos - 1, sizeof(Key), &apNode->KeyA[uiLast], sizeof(Key));
            apNode->uiPageIndexA[0] = apNode->uiPageIndexA[uiLast + 1];
            MoveLeft(apNode, 0, uiMove, auiPos - uiMove);
            SetAt(apNode, arKey, auiPageIndex, auiPos - uiMove);
            MoveLeft(apNode, auiPos - uiMove + 1, auiPos, MaxKeys - auiPos);
            SetActiveCount(apNode, uiKeep + 1);
            SetActiveCount(apLeft, uiLeftCount + uiMove);
        } else if (uiLast == auiPos) {
            new (apParent->KeyA + auiParentPos - 1) Key(arKey);
            apNode->uiPageIndexA[0] = auiPageIndex;
            MoveToNode(apLeft, uiLeftCount + 1, apNode, 0, uiLast);
            MoveLeft(apNode, 0, uiLast, MaxKeys - uiLast);
            SetActiveCount(apNode, uiKeep + 1);
            SetActiveCount(apLeft, uiLeftCount + uiMove);
        } else {
            BSmemcpy(apParent->KeyA + auiParentPos - 1, sizeof(Key), &apNode->KeyA[uiLast], sizeof(Key));
            apNode->uiPageIndexA[0] = apNode->uiPageIndexA[uiLast + 1];
            unsigned int uiDest = uiLeftCount + 1;
            MoveToNode(apLeft, uiDest, apNode, 0, auiPos);
            uiDest += auiPos;
            SetAt(apLeft, arKey, auiPageIndex, uiDest);
            MoveToNode(apLeft, uiDest + 1, apNode, auiPos, uiLast - auiPos);
            MoveLeft(apNode, 0, uiMove, uiKeep);
            SetActiveCount(apNode, uiKeep);
            SetActiveCount(apLeft, uiLeftCount + uiMove + 1);
        }
    }
    return bRoom;
}

// The same with the right sibling.
template <class Key, int PageSize>
bool PageBasics<Key, PageSize>::TryOverflowRight(InteriorNode *__restrict apRight, InteriorNode *__restrict apNode, const Key &arKey,
                                                 unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode *__restrict apParent,
                                                 unsigned int auiParentPos) {
    unsigned int uiRightCount = QActiveCount(apRight);
    bool bRoom = uiRightCount < MaxKeys;
    if (bRoom) {
        unsigned int uiKeep = (uiRightCount + MaxKeys) / 2;
        unsigned int uiMove = MaxKeys - uiKeep;
        unsigned int uiNext = uiKeep + 1;
        MoveRight(apRight, 0, uiMove, uiRightCount);
        apRight->uiPageIndexA[uiMove] = apRight->uiPageIndexA[0];
        BSmemcpy(&apRight->KeyA[uiMove - 1], sizeof(Key), &apParent->KeyA[auiParentPos], sizeof(Key));
        if (uiNext > auiPos) {
            MoveToNode(apRight, 0, apNode, uiNext, uiMove - 1);
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiNext];
            BSmemcpy(&apParent->KeyA[auiParentPos], sizeof(Key), &apNode->KeyA[uiKeep], sizeof(Key));
            ShiftRight(apNode, auiPos, uiKeep);
            SetAt(apNode, arKey, auiPageIndex, auiPos);
        } else if (uiNext == auiPos) {
            new (&apParent->KeyA[auiParentPos]) Key(arKey);
            MoveToNode(apRight, 0, apNode, uiNext, uiMove - 1);
            apRight->uiPageIndexA[0] = auiPageIndex;
        } else {
            unsigned int uiDest = auiPos - uiNext - 1;
            BSmemcpy(&apParent->KeyA[auiParentPos], sizeof(Key), &apNode->KeyA[uiNext], sizeof(Key));
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiNext + 1];
            MoveToNode(apRight, 0, apNode, uiNext + 1, uiDest);
            SetAt(apRight, arKey, auiPageIndex, uiDest);
            MoveToNode(apRight, uiDest + 1, apNode, auiPos, MaxKeys - auiPos);
        }
        SetActiveCount(apNode, uiNext);
        SetActiveCount(apRight, uiRightCount + uiMove);
    }
    return bRoom;
}

template <class Key, int PageSize>
void PageBasics<Key, PageSize>::RemoveAt(InteriorNode *__restrict apNode, unsigned int auiPos) {
    BSASSERT(622, auiPos, "Invalid deletion position.");
    unsigned int uiCount = QActiveCount(apNode) - 1;
    ShiftLeft(apNode, auiPos - 1, uiCount);
    SetActiveCount(apNode, uiCount);
#ifdef BETAVERSION
    apNode->uiPageIndexA[uiCount + 1] = 0xDEADBEEF;
#endif
}

// Removes the page at auiDelPos from a node that is then less than half full: it gets a key from a sibling that can spare one, or is joined
// with the sibling. Returns the page that is empty after that, which the parent still has to lose.
template <class Key, int PageSize>
typename PageBasics<Key, PageSize>::InteriorNode *
PageBasics<Key, PageSize>::Underflow(InteriorNode *__restrict apLeft, InteriorNode *__restrict apRight, InteriorNode *__restrict apNode,
                                     unsigned int auiDelPos, InteriorNode *__restrict apParent, unsigned int auiParentPos,
                                     unsigned int &aruiDirtyMask) {
    unsigned int uiLeftCount = apLeft ? QActiveCount(apLeft) : 0;
    unsigned int uiRightCount = apRight ? QActiveCount(apRight) : 0;
    unsigned int uiCount = QActiveCount(apNode);
    BSASSERT(649, auiDelPos, "Should never be deleting leftmost node");
    unsigned int uiDelKey = auiDelPos - 1;
    InteriorNode *pEmpty = nullptr;
    if (uiRightCount > MaxKeys / 2) {
        unsigned int uiNewRightCount = uiRightCount - 1;
        ShiftLeft(apNode, uiDelKey, uiCount - 1);
        BSmemcpy(&apNode->KeyA[uiCount - 1], sizeof(Key), &apParent->KeyA[auiParentPos], sizeof(Key));
        apNode->uiPageIndexA[uiCount] = apRight->uiPageIndexA[0];
        BSmemcpy(&apParent->KeyA[auiParentPos], sizeof(Key), apRight->KeyA, sizeof(Key));
        apRight->uiPageIndexA[0] = apRight->uiPageIndexA[1];
        ShiftLeft(apRight, 0, uiNewRightCount);
#ifdef BETAVERSION
        apRight->uiPageIndexA[uiRightCount] = 0xDEADBEEE;
#endif
        SetActiveCount(apRight, uiNewRightCount);
        aruiDirtyMask = 2;
    } else if (uiLeftCount > MaxKeys / 2) {
        ShiftRight(apNode, 0, uiDelKey);
        apNode->uiPageIndexA[1] = apNode->uiPageIndexA[0];
        BSmemcpy(apNode->KeyA, sizeof(Key), &apParent->KeyA[auiParentPos - 1], sizeof(Key));
        apNode->uiPageIndexA[0] = apLeft->uiPageIndexA[uiLeftCount];
        BSmemcpy(apParent->KeyA + (auiParentPos - 1), sizeof(Key), &apLeft->KeyA[uiLeftCount - 1], sizeof(Key));
#ifdef BETAVERSION
        apLeft->uiPageIndexA[uiLeftCount] = 0xDEADBEED;
#endif
        SetActiveCount(apLeft, uiLeftCount - 1);
        aruiDirtyMask = 1;
    } else if (uiRightCount) {
        ShiftLeft(apNode, uiDelKey, uiCount - 1);
        BSmemcpy(&apNode->KeyA[uiCount - 1], sizeof(Key), &apParent->KeyA[auiParentPos], sizeof(Key));
        apNode->uiPageIndexA[uiCount] = apRight->uiPageIndexA[0];
        MoveToNode(apNode, uiCount, apRight, 0, uiRightCount);
        SetActiveCount(apNode, uiCount + uiRightCount);
#ifdef BETAVERSION
        if (QActiveCount(apNode) < MaxKeys)
            apNode->uiPageIndexA[QActiveCount(apNode) + 1] = 0xDEADBEEC;
#endif
        pEmpty = apRight;
    } else if (uiLeftCount) {
        BSmemcpy(&apLeft->KeyA[uiLeftCount], sizeof(Key), &apParent->KeyA[auiParentPos - 1], sizeof(Key));
        unsigned int uiDest = uiLeftCount + 1;
        apLeft->uiPageIndexA[uiDest] = apNode->uiPageIndexA[0];
        MoveToNode(apLeft, uiDest, apNode, 0, uiDelKey);
        MoveToNode(apLeft, uiDest + uiDelKey, apNode, auiDelPos, uiCount - auiDelPos);
        SetActiveCount(apLeft, uiCount + uiLeftCount);
#ifdef BETAVERSION
        if (QActiveCount(apLeft) < MaxKeys)
            apLeft->uiPageIndexA[QActiveCount(apLeft) + 1] = 0xDEADBEEB;
#endif
        aruiDirtyMask = 1;
        pEmpty = apNode;
    }
    return pEmpty;
}

template <class Key, int PageSize>
void PageBasics<Key, PageSize>::InitializeRoot(InteriorNode *apNode, const Key &arKey, unsigned __int64 auiLeft,
                                               unsigned __int64 auiRight) {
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
    static void SetActiveCount(LeafNode *apNode, unsigned int auiCount) {
        BSASSERT(1754, auiCount <= MaxEntries, "Invalid count");
        *BaseType::QFlagsAddr(apNode) = auiCount | uiLeafFlagC;
    }

    static LeafNode *QLeafNode(void *apPage) { return *BaseType::QFlagsAddr(apPage) & uiLeafFlagC ? static_cast<LeafNode *>(apPage) : nullptr; }
    static const LeafNode *QLeafNode(const void *apPage) {
        return *BaseType::QFlagsAddr(apPage) & uiLeafFlagC ? static_cast<const LeafNode *>(apPage) : nullptr;
    }

    static bool Search(const LeafNode *apNode, const Key &arKey, unsigned int &aruiPos);
    static bool GetAt(LeafNode *apNode, unsigned int auiPos, Entry &arEntry);
    static bool TryReplaceAt(LeafNode *apNode, const Entry &arEntry, unsigned int auiPos, Entry &arPrevious);
    static bool TryReplaceAt(LeafNode *apNode, const Entry &arEntry, unsigned int auiPos);
    static bool TryInsertAt(LeafNode *apNode, const Entry &arEntry, unsigned int auiPos);
    static void InsertSplit(LeafNode *__restrict apDest, LeafNode *__restrict apSrc, const Entry &arEntry, unsigned int auiPos,
                            Key &arKeySplit);
    static bool BalancedInsert(LeafNode *__restrict apLeft, LeafNode *__restrict apRight, LeafNode *__restrict apNode, const Entry &arEntry,
                               unsigned int auiPos, InteriorNode *__restrict apParent, unsigned int auiParentPos,
                               unsigned int &aruiDirtyFlags);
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
        if (arKey <= apNode->EntryA[uiMid].QKey())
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
    arPrevious = *(apNode->EntryA + auiPos);
    *(apNode->EntryA + auiPos) = arEntry;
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
    if (uiCount < MaxEntries) {
        ShiftRight(apNode, auiPos, uiCount);
        new (&apNode->EntryA[auiPos]) Entry(arEntry);
        SetActiveCount(apNode, uiCount + 1);
        return true;
    }
    return false;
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

// Inserts into a full leaf, after a sibling has taken as many entries as make the two about equal. False if there is no sibling with room.
template <class Entry, class Key, int PageSize>
bool PGFSEDL<Entry, Key, PageSize>::BalancedInsert(LeafNode *__restrict apLeft, LeafNode *__restrict apRight, LeafNode *__restrict apNode,
                                                   const Entry &arEntry, unsigned int auiPos, InteriorNode *__restrict apParent,
                                                   unsigned int auiParentPos, unsigned int &aruiDirtyFlags) {
    BSASSERT(1895, apNode && apParent, "nullptr");
    unsigned int uiLeftCount = apLeft ? QActiveCount(apLeft) : MaxEntries;
    unsigned int uiRightCount = apRight ? QActiveCount(apRight) : MaxEntries;
    if (uiRightCount < MaxEntries) {
        unsigned int uiKeep = (uiRightCount + MaxEntries) / 2;
        unsigned int uiMove = MaxEntries - uiKeep;
        MoveRight(apRight, 0, uiMove, uiRightCount);
        if (auiPos <= uiKeep) {
            MoveToNode(apRight, 0, apNode, uiKeep, uiMove);
            ShiftRight(apNode, auiPos, uiKeep);
            new (apNode->EntryA + auiPos) Entry(arEntry);
        } else {
            MoveToNode(apRight, 0, apNode, uiKeep + 1, auiPos - uiKeep - 1);
            new (&apRight->EntryA[auiPos - uiKeep - 1]) Entry(arEntry);
            MoveToNode(apRight, auiPos - uiKeep, apNode, auiPos, MaxEntries - auiPos);
        }
        SetActiveCount(apNode, uiKeep + 1);
        SetActiveCount(apRight, uiMove + uiRightCount);
        apParent->KeyA[auiParentPos] = apNode->EntryA[uiKeep].QKey();
        aruiDirtyFlags = 2;
    } else if (uiLeftCount < uiRightCount) {
        unsigned int uiKeep = (uiLeftCount + MaxEntries) / 2;
        unsigned int uiMove = MaxEntries - uiKeep;
        if (uiMove <= auiPos) {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, uiMove);
            MoveLeft(apNode, 0, uiMove, auiPos - uiMove);
            new (apNode->EntryA + auiPos - uiMove) Entry(arEntry);
            MoveLeft(apNode, auiPos - uiMove + 1, auiPos, MaxEntries - auiPos);
        } else {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, auiPos);
            unsigned int uiRemain = uiMove - auiPos;
            unsigned int uiDest = uiLeftCount + auiPos;
            new (apLeft->EntryA + uiDest) Entry(arEntry);
            --uiRemain;
            MoveToNode(apLeft, uiDest + 1, apNode, auiPos, uiRemain);
            MoveLeft(apNode, 0, uiRemain + auiPos, uiKeep + 1);
        }
        SetActiveCount(apNode, uiKeep + 1);
        SetActiveCount(apLeft, uiMove + uiLeftCount);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiMove + uiLeftCount - 1].QKey();
        aruiDirtyFlags = 1;
    } else {
        aruiDirtyFlags = 0;
    }
    return aruiDirtyFlags != 0;
}

template <class Entry, class Key, int PageSize>
bool PGFSEDL<Entry, Key, PageSize>::TryRemoveAt(LeafNode *__restrict apNode, Entry &arPrev, unsigned int auiPos,
                                                unsigned int &aruiUnderflow) {
    unsigned int uiCount = QActiveCount(apNode);
    bool bResult = false;
    if (auiPos < uiCount) {
        unsigned int uiNewCount = uiCount - 1;
        arPrev = apNode->EntryA[auiPos];
        ShiftLeft(apNode, auiPos, uiNewCount);
        SetActiveCount(apNode, uiNewCount);
        aruiUnderflow = uiNewCount < MaxEntries / 2;
        bResult = true;
    }
    return bResult;
}

// For a leaf that is less than half full: it gets an entry from a sibling that can spare one, or is joined with the sibling. Returns the
// page that is empty after that, which the parent still has to lose.
template <class Entry, class Key, int PageSize>
typename PGFSEDL<Entry, Key, PageSize>::LeafNode *
PGFSEDL<Entry, Key, PageSize>::Underflow(LeafNode *__restrict apLeft, LeafNode *__restrict apRight, LeafNode *__restrict apNode,
                                         InteriorNode *__restrict apParent, unsigned int auiParentPos, unsigned int &aruiDirtyMask) {
    unsigned int uiLeftCount = apLeft ? QActiveCount(apLeft) : 0;
    unsigned int uiRightCount = apRight ? QActiveCount(apRight) : 0;
    unsigned int uiCount = QActiveCount(apNode);
    LeafNode *pEmpty = nullptr;
    if (uiRightCount > MaxEntries / 2) {
        unsigned int uiNewRightCount = uiRightCount - 1;
        apParent->KeyA[auiParentPos] = apRight->EntryA[0].QKey();
        MoveToNode(apNode, uiCount, apRight, 0, 1);
        ShiftLeft(apRight, 0, uiNewRightCount);
        SetActiveCount(apRight, uiNewRightCount);
        SetActiveCount(apNode, uiCount + 1);
        aruiDirtyMask = 2;
    } else if (uiLeftCount > MaxEntries / 2) {
        unsigned int uiNewLeftCount = uiLeftCount - 1;
        ShiftRight(apNode, 0, uiCount);
        MoveToNode(apNode, 0, apLeft, uiNewLeftCount, 1);
        SetActiveCount(apLeft, uiNewLeftCount);
        SetActiveCount(apNode, uiCount + 1);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiNewLeftCount - 1].QKey();
        aruiDirtyMask = 1;
    } else if (uiRightCount) {
        MoveToNode(apNode, uiCount, apRight, 0, uiRightCount);
        SetActiveCount(apNode, uiCount + uiRightCount);
        pEmpty = apRight;
    } else if (uiLeftCount) {
        MoveToNode(apLeft, uiLeftCount, apNode, 0, uiCount);
        SetActiveCount(apLeft, uiCount + uiLeftCount);
        aruiDirtyMask = 1;
        pEmpty = apNode;
    }
    return pEmpty;
}

template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::MoveToNode(LeafNode *__restrict apDest, unsigned int auiDestPos, LeafNode *__restrict apSrc,
                                               unsigned int auiSrcPos, unsigned int auiCount) {
    BSASSERT(2089, auiCount <= MaxEntries, "count overflow");
    if (auiCount) {
        BSASSERT(2092, auiDestPos + auiCount <= MaxEntries, "Destination overflow");
        BSASSERT(2093, auiSrcPos + auiCount <= MaxEntries, "Source overflow");
        unsigned int uiCopySize = auiCount * sizeof(Entry);
        BSmemcpy(&apDest->EntryA[auiDestPos], uiCopySize, &apSrc->EntryA[auiSrcPos], uiCopySize);
    }
}

template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::ShiftRight(LeafNode *apNode, unsigned int auiStart, unsigned int auiEnd) {
    BSASSERT(2103, auiEnd >= auiStart, "Invalid shift right");
    BSASSERT(2104, auiEnd < MaxEntries, "Shift right overflow");
    unsigned int uiShift = auiEnd - auiStart;
    if (uiShift) {
        unsigned int uiShiftSize = uiShift * sizeof(Entry);
        BSmemmove(apNode->EntryA + auiStart + 1, uiShiftSize, apNode->EntryA + auiStart, uiShiftSize);
    }
}

template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::ShiftLeft(LeafNode *apNode, unsigned int auiStart, unsigned int auiEnd) {
    BSASSERT(2117, auiEnd >= auiStart, "Invalid shift left");
    BSASSERT(2118, auiEnd < MaxEntries, "Shift left overflow");
    unsigned int uiShift = auiEnd - auiStart;
    if (uiShift) {
        unsigned int uiShiftSize = uiShift * sizeof(Entry);
        BSmemmove(apNode->EntryA + auiStart, uiShiftSize, apNode->EntryA + auiStart + 1, uiShiftSize);
    }
}

template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::MoveRight(LeafNode *apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount) {
    BSASSERT(2136, auiDest >= auiStart, "Invalid move right");
    BSASSERT(2137, auiDest + auiCount <= MaxEntries, "Invalid move right");
    unsigned int uiDistance = auiDest - auiStart;
    if (uiDistance && auiCount) {
        unsigned int uiMoveSize = auiCount * sizeof(Entry);
        BSmemmove(apNode->EntryA + auiDest, uiMoveSize, apNode->EntryA + auiStart, uiMoveSize);
    }
}

template <class Entry, class Key, int PageSize>
void PGFSEDL<Entry, Key, PageSize>::MoveLeft(LeafNode *apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount) {
    BSASSERT(2155, auiDest <= auiStart, "Invalid move left");
    BSASSERT(2156, auiStart + auiCount <= MaxEntries, "Invalid move left");
    unsigned int uiDistance = auiStart - auiDest;
    if (uiDistance && auiCount) {
        unsigned int uiMoveSize = auiCount * sizeof(Entry);
        BSmemmove(apNode->EntryA + auiDest, uiMoveSize, apNode->EntryA + auiStart, uiMoveSize);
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
        ~Cursor() { BSASSERT(1246, uiDepth == 0, "Cursor going out of scope with active pages thereby leaking"); }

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
    bool CursorBalancedInsert(Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry, unsigned int auiLeafPos,
                              unsigned int auiParentIndex,
                              BSIntToType<0>);
    bool CursorBalancedInsert(Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry, unsigned int auiLeafPos,
                              unsigned int auiParentIndex,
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
    BSASSERT(785, pFPol, "Can't have null pager.");
    void *pPage = nullptr;
    unsigned int uiFresh = 0;
    bool bAcquired = pFPol->AcquireRoot(pPage, uiRootPageIndex, uiFresh);
    BSASSERT(789, bAcquired, "Failed to acquire root page");
    pRoot = pPage;
    if (uiFresh)
        PB::SetLeafNode(pRoot, 0);
    uiDepth += bAcquired;
}

// Whether the key is in the tree. The cursor is then at it, otherwise where it would have to be.
template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorGoto(Cursor &arCursor, const KeyType &arKey) const {
    unsigned int uiLevel = 0;
    bool bResult = false;
    if (arCursor.PageA[0].pPage != pRoot) {
        arCursor.PageA[0].pPage = pRoot;
        arCursor.PageA[0].uiPageIndex = uiRootPageIndex;
    }
    do {
        const InteriorNode *pNode = PB::QInteriorNode(static_cast<const void *>(arCursor.PageA[uiLevel].pPage));
        if (pNode) {
            unsigned int uiPos = PB::QPosForKey(pNode, arKey);
            BSASSERT(827, pNode->uiPageIndexA[uiPos], "Corrupt interior node");
            BSASSERT(828, uiLevel < uiDepth, "Depth overflow");
            arCursor.uiPosA[uiLevel] = uiPos;
            ++uiLevel;
            if (arCursor.PageA[uiLevel].uiPageIndex != pNode->uiPageIndexA[uiPos]) {
                GetPage(arCursor.PageA[uiLevel].pPage, pNode->uiPageIndexA[uiPos]);
                arCursor.PageA[uiLevel].uiPageIndex = pNode->uiPageIndexA[uiPos];
            }
        } else {
            BSASSERT(845, uiLevel == uiDepth - 1, "Found a leaf at the wrong level");
            bResult = LeafType::Search(arCursor.PageA[uiLevel].pPage, arKey, arCursor.uiPosA[uiLevel]);
            ++uiLevel;
        }
    } while (uiLevel < uiDepth);
    arCursor.uiDepth = uiLevel;
    return bResult;
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorGetAt(const Cursor &arCursor, EntryType &arEntry) const {
    return arCursor.uiDepth == uiDepth && LeafType::GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);
}

// Gets the entry at the cursor, and moves the cursor to the next.
template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorNext(Cursor &arCursor, EntryType &arEntry) const {
    BSASSERT(872, arCursor.uiDepth == uiDepth, "Cursor not positioned");
    bool bResult = LeafType::GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);
    if (bResult) {
        ++arCursor.uiPosA[arCursor.uiDepth - 1];
    } else if (uiDepth > 1) {
        // Up to the first page that has another one on the right, then down along its left side.
        unsigned int uiLevel = arCursor.uiDepth - 2;
        do {
            unsigned int uiPos = arCursor.uiPosA[uiLevel] + 1;
            const InteriorNode *pInterior = arCursor.PageA[uiLevel].pPage;
            if (uiPos <= PB::QActiveCount(pInterior)) {
                pInterior = PB::QInteriorNode(static_cast<const void *>(pInterior));
                do {
                    BSASSERT(895, pInterior->uiPageIndexA[uiPos], "Corrupt interior node");
                    BSASSERT(896, uiLevel < uiDepth, "Depth overflow");
                    arCursor.uiPosA[uiLevel] = uiPos;
                    ++uiLevel;
                    GetPage(arCursor.PageA[uiLevel].pPage, pInterior->uiPageIndexA[uiPos]);
                    arCursor.PageA[uiLevel].uiPageIndex = pInterior->uiPageIndexA[uiPos];
                    pInterior = PB::QInteriorNode(static_cast<const void *>(arCursor.PageA[uiLevel].pPage));
                    uiPos = 0;
                } while (pInterior);
                BSASSERT(914, uiLevel == uiDepth - 1, "Found a leaf at the wrong level");
                arCursor.uiPosA[uiLevel] = 0;
                bResult = CursorGetAt(arCursor, arEntry);
                ++arCursor.uiPosA[uiLevel];
            } else if (uiLevel > 0) {
                --uiLevel;
            } else {
                break;
            }
        } while (!bResult);
    }
    return bResult;
}

// Inserts at the cursor, which CursorGoto has set for the key of the entry.
template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorInsertAt(Cursor &arCursor, const EntryType &arEntry, EntryType &arPrevious, bool abKeyFound) {
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth) {
        unsigned int uiLevel = arCursor.uiDepth - 1;
        unsigned int uiPos = arCursor.uiPosA[uiLevel];
        PagePtr pLeaf = arCursor.PageA[uiLevel].pPage;
        if (abKeyFound) {
            bResult = LeafType::TryReplaceAt(pLeaf, arEntry, uiPos, arPrevious);
        } else {
            bResult = LeafType::TryInsertAt(pLeaf, arEntry, uiPos);
            if (!bResult) {
                if (uiLevel > 0) {
                    bResult = CursorBalancedInsert(arCursor, pLeaf, arEntry, uiPos, uiLevel - 1, BSIntToType<LeafType::BalancedInserts>());
                } else {
                    KeyType keySplit;
                    unsigned __int64 uiNewPage = 0;
                    PagePtr pNewPage;
                    if (NewPage(pNewPage, uiNewPage)) {
                        LeafType::InsertSplit(pNewPage, pLeaf, arEntry, uiPos, keySplit);
                        NewRoot(keySplit, uiNewPage);
                        bResult = true;
                    }
                }
            }
            if (bResult)
                ++uiActive;
        }
    }
    return bResult;
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorRemoveAt(Cursor &arCursor, EntryType &arPrev) {
    bool bRemoved = false;
    if (arCursor.uiDepth == uiDepth) {
        unsigned int uiLevel = arCursor.uiDepth - 1;
        unsigned int uiPos = arCursor.uiPosA[uiLevel];
        PagePtr pLeaf = arCursor.PageA[uiLevel].pPage;
        unsigned int uiUnderflow = 0;
        if ((bRemoved = LeafType::TryRemoveAt(pLeaf, arPrev, uiPos, uiUnderflow)) == true) {
            --uiActive;
            if (uiUnderflow) {
                if (uiLevel > 0) {
                    bRemoved = CursorUnderflow(arCursor, pLeaf, uiLevel - 1);
                } else if (LeafType::QActiveCount(pLeaf) == 0) {
                    BSASSERT(1098, pLeaf == pRoot, "Leaf should be root");
                    BSASSERT(1099, uiActive == 0, "There should be no active entries.");
                    PB::SetLeafNode(pRoot, 0);
                    uiDepth = 1;
                }
            }
        }
    }
    return bRemoved;
}

template <class Pager, class LeafType, int MaxDepth>
template <class Functor>
void BPTree<Pager, LeafType, MaxDepth>::CursorClearEach(Cursor &arCursor, Functor &aFunctor) {
    if (uiDepth > 1) {
        unsigned int uiLevel = 0;
        if (arCursor.PageA[0].pPage != pRoot) {
            arCursor.PageA[0].pPage = pRoot;
            arCursor.PageA[0].uiPageIndex = uiRootPageIndex;
        }
        do {
            InteriorNode *pNode = PB::QInteriorNode(static_cast<void *>(arCursor.PageA[uiLevel].pPage));
            if (pNode) {
                BSASSERT(1149, pNode->uiPageIndexA[0], "Corrupt interior node");
                BSASSERT(1150, uiLevel < uiDepth, "Depth overflow");
                arCursor.uiPosA[uiLevel] = 0;
                ++uiLevel;
                if (arCursor.PageA[uiLevel].uiPageIndex != pNode->uiPageIndexA[0]) {
                    GetPage(arCursor.PageA[uiLevel].pPage, pNode->uiPageIndexA[0]);
                    arCursor.PageA[uiLevel].uiPageIndex = pNode->uiPageIndexA[0];
                }
            } else {
                BSASSERT(1166, uiLevel == uiDepth - 1, "Found a leaf at the wrong level");
                arCursor.uiPosA[uiLevel] = 0;
                ++uiLevel;
            }
        } while (uiLevel < uiDepth);
        --uiLevel;

        // Each page is returned once all below it are. The root stays.
        bool bMore = true;
        do {
            BSASSERT(1174, uiLevel == uiDepth - 1, "Found a leaf at the wrong level");
            LeafType::ClearEach(arCursor.PageA[uiLevel].pPage, aFunctor);
            InteriorNode *pNode;
            unsigned int uiPos;
            bool bUp;
            do {
                pFPol->DeallocatePage(arCursor.PageA[uiLevel].pPage);
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.PageA[uiLevel].pPage = static_cast<void *>(nullptr);
                --uiLevel;
                pNode = arCursor.PageA[uiLevel].pPage;
                uiPos = arCursor.uiPosA[uiLevel] + 1;
                bUp = uiPos > PB::QActiveCount(pNode);
                if (bUp) {
                    bMore = uiLevel > 0;
                    if (bMore)
                        PB::SetActiveCount(pNode, 0);
                }
            } while (bUp && bMore);

            if (bMore) {
                pNode = PB::QInteriorNode(static_cast<void *>(pNode));
                do {
                    BSASSERT(1192, pNode->uiPageIndexA[uiPos], "Corrupt interior node");
                    BSASSERT(1193, uiLevel < uiDepth, "Depth overflow");
                    arCursor.uiPosA[uiLevel] = uiPos;
                    ++uiLevel;
                    GetPage(arCursor.PageA[uiLevel].pPage, pNode->uiPageIndexA[uiPos]);
                    arCursor.PageA[uiLevel].uiPageIndex = pNode->uiPageIndexA[uiPos];
                    pNode = PB::QInteriorNode(static_cast<void *>(arCursor.PageA[uiLevel].pPage));
                    uiPos = 0;
                } while (pNode);
                BSASSERT(1201, uiLevel == uiDepth - 1, "Found a leaf at the wrong level");
            }
        } while (bMore);

        for (unsigned int i = 1; i < uiDepth; ++i) {
            arCursor.PageA[i].uiPageIndex = 0;
            arCursor.uiPosA[i] = 0;
        }
    } else {
        LeafType::ClearEach(pRoot, aFunctor);
    }
    PB::SetLeafNode(pRoot, 0);
    arCursor.uiDepth = 1;
    uiActive = 0;
    uiDepth = 1;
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
bool BPTree<Pager, LeafType, MaxDepth>::CursorBalancedInsert(Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry,
                                                             unsigned int auiLeafPos,
                                                            unsigned int auiParentIndex, BSIntToType<0>) {
    return CursorInsertSplitNonRoot(arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex);
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorBalancedInsert(Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry,
                                                             unsigned int auiLeafPos,
                                                            unsigned int auiParentIndex, BSIntToType<1>) {
    bool bResult = CursorTrySiblingOverflow(arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex);
    if (!bResult)
        bResult = CursorInsertSplitNonRoot(arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex);
    return bResult;
}

template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorTrySiblingOverflow(const Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry,
                                                                unsigned int auiLeafPos, unsigned int auiParentIndex) const {
    InteriorNode *pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr pLeftLeaf;
    PagePtr pRightLeaf;
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];
    bool bResult = false;
    if (GetSiblings(pLeftLeaf, pRightLeaf, pParent, uiParentPos)) {
        BSASSERT(1304, !pLeftLeaf || LeafType::QLeafNode(static_cast<void *>(pLeftLeaf)), "Node not a leaf node");
        BSASSERT(1305, !pRightLeaf || LeafType::QLeafNode(static_cast<void *>(pRightLeaf)), "Node not a leaf node");
        unsigned int uiDirtyMask;
        bResult = LeafType::BalancedInsert(pLeftLeaf, pRightLeaf, apLeaf, arEntry, auiLeafPos, pParent, uiParentPos,
                                           uiDirtyMask);
    }
    return bResult;
}

// Splits the leaf, then adds the new page to the nodes above, which may have to be split as well.
template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorInsertSplitNonRoot(Cursor &arCursor, LeafNode *apLeaf, const EntryType &arEntry,
                                                                unsigned int auiLeafPos, unsigned int auiParentIndex) {
    PagePtr pNewPage;
    unsigned __int64 uiNewPage = 0;
    if (NewPage(pNewPage, uiNewPage)) {
        KeyType keySplit;
        unsigned int uiInsert = 1;
        unsigned int uiCurr = auiParentIndex;
        unsigned __int64 uiInsertPage = uiNewPage;
        unsigned int uiLevel = uiCurr + 1;
        LeafType::InsertSplit(pNewPage, apLeaf, arEntry, auiLeafPos, keySplit);
        do {
            unsigned int uiPos = arCursor.uiPosA[uiCurr];
            PagePtr pNode = arCursor.PageA[uiCurr].pPage;
            if (PB::TryInsertAt(pNode, keySplit, uiInsertPage, uiPos)) {
                uiInsert = 0;
            } else {
                if (uiCurr > 0) {
                    InteriorNode *pParent = arCursor.PageA[uiCurr - 1].pPage;
                    unsigned int uiParentPos = arCursor.uiPosA[uiCurr - 1];
                    PagePtr pSibling;
                    if (GetRightSibling(pSibling, pParent, uiParentPos) &&
                        PB::TryOverflowRight(pSibling, pNode, keySplit, uiInsertPage, uiPos, pParent, uiParentPos))
                        uiInsert = 0;
                    if (uiInsert && GetLeftSibling(pSibling, pParent, uiParentPos) &&
                        PB::TryOverflowLeft(pSibling, pNode, keySplit, uiInsertPage, uiPos, pParent, uiParentPos))
                        uiInsert = 0;
                }
                if (uiInsert) {
                    PagePtr pNewNode;
                    if (NewPage(pNewNode, uiNewPage)) {
                        PB::InsertSplit(pNewNode, pNode, keySplit, uiInsertPage, uiPos);
                        uiInsertPage = uiNewPage;
                        uiLevel = uiCurr--;
                    }
                }
            }
        } while (uiLevel && uiInsert);
        if (uiInsert) {
            BSASSERT(1414, PB::QInteriorNode(static_cast<const void *>(pRoot)), "Shouldn't be a leaf here.");
            NewRoot(keySplit, uiInsertPage);
        }
        return true;
    }
    return false;
}

// For a leaf that is less than half full after a removal. Pages that get empty are returned, and the nodes above lose them.
template <class Pager, class LeafType, int MaxDepth>
bool BPTree<Pager, LeafType, MaxDepth>::CursorUnderflow(Cursor &arCursor, LeafNode *apLeaf, unsigned int auiParentIndex) {
    unsigned int uiPos = arCursor.uiPosA[auiParentIndex];
    InteriorNode *pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr pLeft;
    PagePtr pRight;
    if (GetSiblings(pLeft, pRight, pParent, uiPos)) {
        BSASSERT(1436, !pLeft || LeafType::QLeafNode(static_cast<void *>(pLeft)), "Node not a leaf node");
        BSASSERT(1437, !pRight || LeafType::QLeafNode(static_cast<void *>(pRight)), "Node not a leaf node");
        unsigned int uiDirtyMask;
        bool bNewRoot = false;
        PagePtr pNode = apLeaf;
        PagePtr pEmpty = LeafType::Underflow(pLeft, pRight, apLeaf, pParent, uiPos, uiDirtyMask);
        unsigned int uiLevel = auiParentIndex + 1;
        while (pEmpty && !bNewRoot) {
            unsigned int uiDelPos = uiPos;
            BSASSERT(1460, pEmpty != pLeft, "Merged rightwards, illegal");
            if (pEmpty == pNode) {
                arCursor.PageA[uiLevel].pPage = static_cast<void *>(nullptr);
                arCursor.PageA[uiLevel].uiPageIndex = 0;
                arCursor.uiPosA[uiLevel] = ~0u;
            } else if (pEmpty == pRight) {
                uiDelPos = uiPos + 1;
            }
            pFPol->DeallocatePage(pEmpty);
            pLeft = static_cast<void *>(nullptr);
            pRight = static_cast<void *>(nullptr);
            BSASSERT(1485, !uiLevel || uiDelPos, "Invalid deletion position");
            pNode = pParent;
            if (auiParentIndex > 0) {
                if (PB::QActiveCount(pParent) > PB::MaxKeys / 2) {
                    PB::RemoveAt(pParent, uiDelPos);
                    break;
                }
                --auiParentIndex;
                uiPos = arCursor.uiPosA[auiParentIndex];
                pParent = arCursor.PageA[auiParentIndex].pPage;
                if (GetSiblings(pLeft, pRight, pParent, uiPos) != 0) {
                    BSASSERT(1502, !pLeft || PB::QInteriorNode(static_cast<void *>(pLeft)), "Node not an interior node");
                    BSASSERT(1503, !pRight || PB::QInteriorNode(static_cast<void *>(pRight)), "Node not an interior node");
                    pEmpty = PB::Underflow(pLeft, pRight, pNode, uiDelPos, pParent, uiPos, uiDirtyMask);
                }
                --uiLevel;
            } else {
                BSASSERT(1512, pParent == pRoot, "Should be modifying root");
                if (PB::QActiveCount(pParent) > 1) {
                    PB::RemoveAt(pParent, uiDelPos);
                } else {
                    // The root has only one page left, which becomes the root.
                    PagePtr pChild;
                    GetPage(pChild, pParent->uiPageIndexA[0]);
                    BSASSERT(1526, uiDelPos == 1, "invalid deletion position");
                    BSmemcpy(static_cast<void *>(pRoot), PB::PageBytes, static_cast<const void *>(pChild), PB::PageBytes);
                    pFPol->DeallocatePage(pChild);
                    bNewRoot = true;
                    for (unsigned int i = uiDepth - 1; i > 1; --i) {
                        arCursor.uiPosA[i - 1] = arCursor.uiPosA[i];
                        arCursor.PageA[i - 1] = arCursor.PageA[i];
                    }
                    --uiDepth;
                    arCursor.PageA[uiDepth].pPage = static_cast<void *>(nullptr);
                    arCursor.PageA[uiDepth].uiPageIndex = 0;
                    arCursor.uiPosA[uiDepth] = ~0u;
                }
                pEmpty = static_cast<void *>(nullptr);
            }
        }
        return true;
    }
    return false;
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
    unsigned int uiRightPos = auiPos + 1;
    return uiRightPos <= PB::QActiveCount(apParent) ? GetPage(arpSibling, apParent->uiPageIndexA[uiRightPos]) : false;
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
    BSASSERT(1622, bAllocated, "Should have acquired page.");
    arResult = pPage;
    return bAllocated;
}

// The root stays where it is: what was in it goes to a new page, on the left.
template <class Pager, class LeafType, int MaxDepth>
void BPTree<Pager, LeafType, MaxDepth>::NewRoot(const KeyType &arKey, unsigned __int64 auiRight) {
    BSASSERT(1634, uiDepth < MaxDepth, "Depth overflow, tree corrupt.");
    PagePtr pLeft;
    unsigned __int64 uiLeft = 0;
    if (NewPage(pLeft, uiLeft)) {
        BSmemcpy(static_cast<void *>(pLeft), PB::PageBytes, static_cast<const void *>(pRoot), PB::PageBytes);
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
    PageFile(const char *apPath, unsigned int auiPageSize, unsigned int auiInitialSize, BSSystemFile::AccessMode aeAccessMode,
             BSSystemFile::OpenMode aeOpenMode);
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
#ifdef BETAVERSION
    unsigned int uiSeeks;
    unsigned int uiReads;
    unsigned int uiWrites;
#endif
    bool bValid;
#ifdef BETAVERSION
public:
    unsigned int QSeeks() const;
    unsigned int QReads() const;
    unsigned int QWrites() const;
#endif
};

class PageInfoTable {
public:
    static unsigned int QRequiredTableSize(unsigned int auiPageCount);
    PageInfoTable(PageInfo **appTable, unsigned int auiTableSize, PageInfo *apInfoA, unsigned int auiPageCount);
    ~PageInfoTable();
    static void MarkInfoDirty(PageInfo *apInfo);
    static void IncInfoAcquireCount(PageInfo *apInfo);
    bool AcquireInfo(PageInfo *&arpPage, unsigned __int64 auiPageIndex, unsigned __int64 &aruiDirtyIndex);
    bool AcquireInfo(PageInfo *&arpPage, unsigned __int64 auiPageIndex, unsigned __int64 &aruiDirtyIndex, unsigned __int64 &aruiCached,
                     unsigned __int64 auiToAcquireIfCached);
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
#ifdef BETAVERSION
    unsigned int uiCacheHits;
    unsigned int uiCacheMisses;
    unsigned __int64 uiTotalSearchTime;
#endif
#ifdef BETAVERSION
public:
    unsigned __int64 QTotalSearchTime() const;
#endif
};

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bssystem\\BSTBTreeFile.h"

// Pages of PageShift bits in memory, with what PageInfoTable knows of them.
template <int PageShift>
class PageCache : public PageInfoTable {
public:
    PageCache(PageInfo **appTable, unsigned int auiTableSize, PageInfo *apInfoA, char *apMemory, unsigned int auiPageCount)
        : PageInfoTable(appTable, auiTableSize, apInfoA, auiPageCount), pMemory(apMemory), uiPageCount(auiPageCount) {}
    ~PageCache() {}

    void Release(void *&arpPage) {
        BSASSERT(2336, arpPage >= pMemory && arpPage < pMemory + (uiPageCount << PageShift), "Invalid address");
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

    void *QInfoToPage(const PageInfo *apInfo) const {
        unsigned __int64 uiPageOffset = static_cast<unsigned __int64>(apInfo - QInfoA()) << PageShift;
        BSASSERT(2420, uiPageOffset < static_cast<unsigned __int64>(uiPageCount) << PageShift, "invalid page");
        return pMemory + uiPageOffset;
    }
    PageInfo *QPageToInfo(const void *apPage) const {
        BSASSERT(2429, apPage, "Null page");
        BSASSERT(2430, apPage >= pMemory && apPage < pMemory + (uiPageCount << PageShift), "Invalid address");
        unsigned __int64 uiPageIndex = static_cast<unsigned __int64>(static_cast<const char *>(apPage) - pMemory) >> PageShift;
        BSASSERT(2432, uiPageIndex < uiPageCount, "invalid page index.");
        return QInfoA() + uiPageIndex;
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
#ifdef BETAVERSION
    unsigned int uiActivePages;
#endif
#ifdef BETAVERSION
public:
    unsigned int QActivePages() const;
#endif
};

}
