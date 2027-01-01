#pragma once
#include <new>
#include <utility>
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/memorymanager.h"

#undef BS_FILE
#ifdef BS_ALT_BSTBTREE   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSTBTree.h"
#else
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSTBTree.h"
#endif

// A b-tree with the interface of a map. Each node takes about uiNodeSize bytes.
template <class Key, class Value, class EntryType, class Allocator, int uiNodeSize, int uiAllocatorArg>
class BSTBTreePolicy : protected Allocator {
public:
    struct Iterator;
    struct ConstIterator;
    struct Node;

    enum {
        Order = (uiNodeSize - sizeof(Node *) - sizeof(unsigned int)) / (2 * (sizeof(EntryType) + sizeof(Node *))),
        EntryPerNode = 2 * Order,
    };

    struct ExtractValueFunctor {
        ExtractValueFunctor(Value &arValueStore) : rValueStore(arValueStore) {}

        void operator()(const Value &arValue) { rValueStore = arValue; }

    private:
        ExtractValueFunctor(const ExtractValueFunctor &arRhs);
        const ExtractValueFunctor &operator=(const ExtractValueFunctor &);

        Value &rValueStore;
    };

    struct NoOpFunctor {
        BSContainer::ForEachResult operator()(const Key &, const Value &) { return BSContainer::Continue; }
        void operator()(const Value &) {}
        void operator=(const Value &) {}
    };

    // An entry on its way up, with the node that goes to its right.
    struct EntryAccum {
        EntryAccum() : pNode(nullptr) {}
        EntryAccum(const Key &arKey, const Value &arValue) : Entry(arKey, arValue), pNode(nullptr) {}
        EntryAccum(const EntryAccum &arRhs) : Entry(arRhs.Entry), pNode(arRhs.pNode) {}
        ~EntryAccum() {}

        const EntryAccum &operator=(const EntryAccum &arRhs) {
            Entry = arRhs.Entry;
            pNode = arRhs.pNode;
            return *this;
        }

        void AdoptNodeEntry(Node *apNode, unsigned int auiIndex) {
            Entry.~EntryType();
            BSmemcpy(&Entry, sizeof(EntryType), apNode->Entries + auiIndex, sizeof(EntryType));
            pNode = apNode->QRightEntryNode(auiIndex);
        }

        EntryType Entry;
        Node *pNode;
    };

    // The nodes are raw memory: only the used entries are constructed. A free node has the next one in its first child.
    struct Node {
        Node() {}
        ~Node() {}

        Node *QLeftEntryNode(unsigned int auiEntryIndex) const {
            BSASSERT(180, auiEntryIndex < EntryPerNode + 1, "Index out of range");
            return pNodes[auiEntryIndex];
        }
        void SetLeftEntryNode(unsigned int auiEntryIndex, Node *apNode) {
            BSASSERT(182, auiEntryIndex < EntryPerNode + 1, "Index out of range");
            pNodes[auiEntryIndex] = apNode;
        }
        Node *QRightEntryNode(unsigned int auiIndex) const {
            BSASSERT(184, auiIndex < EntryPerNode, "Index out of range");
            return pNodes[auiIndex + 1];
        }
        void SetRightEntryNode(unsigned int auiEntryIndex, Node *apNode) {
            BSASSERT(186, auiEntryIndex < EntryPerNode, "Index out of renage");
            pNodes[auiEntryIndex + 1] = apNode;
        }

        void SetFromAccum(unsigned int auiIndex, const EntryAccum &arAccum) {
            new (Entries + auiIndex) EntryType(arAccum.Entry);
            SetRightEntryNode(auiIndex, arAccum.pNode);
        }

        EntryType Entries[EntryPerNode];
        Node *pNodes[EntryPerNode + 1];
        unsigned int uiUsedEntries;

    private:
        Node(const Node &);
        const Node &operator=(const Node &);
    };

    BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(EntryPerNode), pRoot(nullptr), pAvailNodes(nullptr) {
        Node *pNode = static_cast<Node *>(Allocator::Allocate(uiNodeSize));
        BSASSERT(215, pNode, "Failed on node allocation");
        pNode->uiUsedEntries = 0;
        pNode->SetLeftEntryNode(0, nullptr);
        pRoot = pNode;
    }

    BSTBTreePolicy(unsigned int) : uiActiveEntry(0), uiAllocatedSize(EntryPerNode), pRoot(nullptr), pAvailNodes(nullptr) {
        Node *pNode = static_cast<Node *>(Allocator::Allocate(uiNodeSize));
        BSASSERT(230, pNode, "Out of memory");
        pNode->uiUsedEntries = 0;
        pNode->SetLeftEntryNode(0, nullptr);
        pRoot = pNode;
    }

    ~BSTBTreePolicy() { ClearImpl(true); }

    template <class PreviousValue>
    bool SetAtImpl(const Key &arKey, const Value &arValue, PreviousValue &arPreviousValue) {
        return InsertEntryAtRoot(arKey, arValue, arPreviousValue, false);
    }

    bool SetAtImpl(const Key &arKey, const Value &arValue) {
        NoOpFunctor Functor;
        return SetAtImpl(arKey, arValue, Functor);
    }

    template <class PreviousValue>
    bool SetAtIfNotPresentImpl(const Key &arKey, const Value &arValue, PreviousValue &arPreviousValue) {
        return InsertEntryAtRoot(arKey, arValue, arPreviousValue, true);
    }

    bool SetAtIfNotPresentImpl(const Key &arKey, const Value &arValue) {
        NoOpFunctor Functor;
        return SetAtIfNotPresentImpl(arKey, arValue, Functor);
    }

    template <class Functor>
    bool ConditionalRemoveAtImpl(const Key &arKey, Functor &arFunctor) {
        return pRoot ? RemoveEntry(pRoot, arKey, arFunctor) : false;
    }

    bool RemoveAtImpl(const Key &arKey, Value &arValue) {
        ExtractValueFunctor Extractor(arValue);
        return ConditionalRemoveAtImpl(arKey, Extractor);
    }

    bool RemoveImpl(const Key &arKey) {
        NoOpFunctor Functor;
        return ConditionalRemoveAtImpl(arKey, Functor);
    }

    bool GetAtImpl(const Key &arKey, Value &arValue) const {
        ExtractValueFunctor Extractor(arValue);
        return SearchAtRoot(arKey, Extractor);
    }

    bool QContainsKeyImpl(const Key &arKey) const {
        NoOpFunctor Functor;
        return SearchAtRoot(arKey, Functor);
    }

    template <class Functor>
    void ClearEachImpl(Functor &arFunctor, bool abFreeMemory) {
        ClearNode(&pRoot, arFunctor, abFreeMemory);
        if (abFreeMemory) {
            Node *pAvail = pAvailNodes;
            while (pAvail) {
                Node *pCurr = pAvail;
                pAvail = pAvail->QLeftEntryNode(0);
                Allocator::Deallocate(pCurr);
            }
        }
        uiActiveEntry = 0;
    }

    template <class Functor>
    void ForEachImpl(const Functor &arFunctor) const {
        if (pRoot)
            IterateNode(pRoot, arFunctor);
    }

    void ClearImpl(bool abFreeMemory) {
        NoOpFunctor Functor;
        ClearEachImpl(Functor, abFreeMemory);
    }

    unsigned int QSizeImpl() const { return uiActiveEntry; }
    unsigned int QAllocSizeImpl() const { return uiAllocatedSize; }

    void SwapImpl(BSTBTreePolicy &arOther) {
        std::swap(uiActiveEntry, arOther.uiActiveEntry);
        std::swap(uiAllocatedSize, arOther.uiAllocatedSize);
        std::swap(pRoot, arOther.pRoot);
        std::swap(pAvailNodes, arOther.pAvailNodes);
    }

    // Takes the value that an entry had before, and with that knows that its key is not new.
    template <class Handler>
    struct PreviousValueInvokedDetect {
        PreviousValueInvokedDetect(Handler &arHandler) : rHandler(arHandler), uiUniqueKey(1) {}
        PreviousValueInvokedDetect(const PreviousValueInvokedDetect &arHandler)
            : rHandler(arHandler.rHandler), uiUniqueKey(arHandler.uiUniqueKey) {}

        const PreviousValueInvokedDetect &operator=(const Value &arValue) {
            rHandler = arValue;
            uiUniqueKey = 0;
            return *this;
        }

        Handler &rHandler;
        unsigned int uiUniqueKey;
    };

    static const bool bFreeMemoryOnClearC = true;

private:
    template <class PreviousValue>
    bool InsertEntry(Node *&arpNode, const Key &arKey, const Value &arValue, PreviousValue &arPreviousValue, bool abRequireUnique) {
        EntryAccum Accum;
        Node *pNode = arpNode;
        unsigned int uiHeightModified = 0;
        PreviousValueInvokedDetect<PreviousValue> PVHid(arPreviousValue);
        bool bResult = InsertEntry(pNode, uiHeightModified, Accum, arKey, arValue, PVHid, abRequireUnique);
        if (uiHeightModified) {
            Node *pNewRoot = NewNode();
            pNewRoot->uiUsedEntries = 1;
            pNewRoot->SetLeftEntryNode(0, pNode);
            pNewRoot->SetFromAccum(0, Accum);
            arpNode = pNewRoot;
        }
        BSASSERT(478, abRequireUnique || bResult, "BSTBTree invalid insertion failure");
        uiActiveEntry += PVHid.uiUniqueKey;
        BSASSERT(481, uiActiveEntry <= uiAllocatedSize, "BSTBTree is corrupt");
        return bResult;
    }

    template <class PreviousValue>
    bool InsertEntryAtRoot(const Key &arKey, const Value &arValue, PreviousValue &arPreviousValue, bool abRequireUnique) {
        if (!pRoot) {
            pRoot = NewNode();
            pRoot->SetLeftEntryNode(0, nullptr);
        }
        bool bResult;
        do {  // the loop makes the compiler inline InsertEntry here, and so keeps SetAtImpl a call in its callers
            bResult = InsertEntry(pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
        } while (0);
        return bResult;
    }

    template <class PreviousValue>
    bool InsertEntry(Node *apNode, unsigned int &aruiHeightModified, EntryAccum &arAccum, const Key &arKey, const Value &arValue,
                     PreviousValue &arPreviousValue, bool abRequireUnique) {
        bool bResult = false;
        unsigned int uiUsed = apNode->uiUsedEntries;
        unsigned int uiLeft = 0;
        unsigned int uiRight = uiUsed;
        while (uiLeft < uiRight) {
            unsigned int uiIndex = (uiLeft + uiRight) >> 1;
            if (arKey <= apNode->Entries[uiIndex].QKey())
                uiRight = uiIndex;
            else
                uiLeft = uiIndex + 1;
        }
        if (uiRight < uiUsed && apNode->Entries[uiRight].QKey() == arKey) {
            arPreviousValue = apNode->Entries[uiRight].QValue();
            if (!abRequireUnique) {
                apNode->Entries[uiRight].SetValue(arValue);
                bResult = true;
            }
        } else {
            Node *pNextNode = apNode->QLeftEntryNode(uiRight);
            EntryAccum Accum;
            if (pNextNode) {
                bResult = InsertEntry(pNextNode, aruiHeightModified, Accum, arKey, arValue, arPreviousValue, abRequireUnique);
            } else {
                Accum.Entry.Set(arKey, arValue);
                aruiHeightModified = 1;
            }

            if (aruiHeightModified) {
                if (uiUsed < EntryPerNode) {
                    ShiftRight(apNode, uiRight, uiUsed);
                    apNode->SetFromAccum(uiRight, Accum);
                    apNode->uiUsedEntries = uiUsed + 1;
                    aruiHeightModified = 0;
                } else {
                    // The node is full: its upper half goes to a new one, and the entry in the middle to the parent.
                    Node *pNewNode = NewNode();
                    if (uiRight < Order) {
                        arAccum.AdoptNodeEntry(apNode, Order - 1);
                        ShiftRight(apNode, uiRight, Order - 1);
                        apNode->SetFromAccum(uiRight, Accum);
                        MoveToNode(pNewNode, 0, apNode, Order, Order);
                    } else {
                        unsigned int uiIndex = uiRight - Order;
                        if (uiIndex) {
                            arAccum.AdoptNodeEntry(apNode, Order);
                            MoveToNode(pNewNode, 0, apNode, Order + 1, uiIndex - 1);
                            pNewNode->SetFromAccum(uiIndex - 1, Accum);
                        } else {
                            arAccum = Accum;
                        }
                        if (uiIndex < Order)
                            MoveToNode(pNewNode, uiIndex, apNode, uiIndex + Order, Order - uiIndex);
                    }
                    apNode->uiUsedEntries = Order;
                    pNewNode->uiUsedEntries = Order;
                    pNewNode->SetLeftEntryNode(0, arAccum.pNode);
                    arAccum.pNode = pNewNode;
                }
                bResult = true;
            }
        }
        return bResult;
    }

    template <class Functor>
    bool RemoveEntry(Node *&arpNode, const Key &arKey, Functor &arFunctor) {
        unsigned int uiHeightModified = 0;
        Node *pNode = arpNode;
        bool bResult = RemoveEntry(pNode, uiHeightModified, arKey, arFunctor);
        if (uiHeightModified && !pNode->uiUsedEntries && pNode->QLeftEntryNode(0)) {
            arpNode = pNode->QLeftEntryNode(0);
            DeleteNode(pNode, false);
        }
        uiActiveEntry -= bResult;
        return bResult;
    }

    template <class Functor>
    bool RemoveEntry(Node *apNode, unsigned int &aruiHeightModified, const Key &arKey, Functor &arFunctor) {
        bool bResult = false;
        unsigned int uiUsed = apNode->uiUsedEntries;
        unsigned int uiLeft = 0;
        unsigned int uiRight = uiUsed;
        while (uiLeft < uiRight) {
            unsigned int uiIndex = (uiLeft + uiRight) >> 1;
            if (arKey <= apNode->Entries[uiIndex].QKey())
                uiRight = uiIndex;
            else
                uiLeft = uiIndex + 1;
        }
        Node *pNextNode = apNode->QLeftEntryNode(uiRight);
        if (uiRight < uiUsed && apNode->Entries[uiRight].QKey() == arKey) {
            arFunctor(apNode->Entries[uiRight].QValue());
            apNode->Entries[uiRight].~EntryType();
            if (!pNextNode) {
                --uiUsed;
                ShiftLeft(apNode, uiRight, uiUsed);
                apNode->uiUsedEntries = uiUsed;
                aruiHeightModified = uiUsed < Order;
            } else {
                RemoveEntryFromNonLeaf(apNode, pNextNode, aruiHeightModified, uiRight);
                if (aruiHeightModified)
                    HandleUnderflow(apNode, pNextNode, aruiHeightModified, uiRight);
            }
            bResult = true;
        } else if (pNextNode) {
            bResult = RemoveEntry(pNextNode, aruiHeightModified, arKey, arFunctor);
            if (aruiHeightModified)
                HandleUnderflow(apNode, pNextNode, aruiHeightModified, uiRight);
        }
        return bResult;
    }

    // Fills the gap of a removed entry with the last entry below its left node.
    void RemoveEntryFromNonLeaf(Node *apNode, Node *apNextNode, unsigned int &aruiHeightModified, unsigned int auiRight) {
        unsigned int uiEntry = apNextNode->uiUsedEntries - 1;
        Node *pNextNode = apNextNode->QRightEntryNode(uiEntry);
        if (pNextNode) {
            RemoveEntryFromNonLeaf(apNode, pNextNode, aruiHeightModified, auiRight);
            if (aruiHeightModified)
                HandleUnderflow(apNextNode, pNextNode, aruiHeightModified, apNextNode->uiUsedEntries);
        } else {
            apNextNode->SetRightEntryNode(uiEntry, apNode->QRightEntryNode(auiRight));
            MoveToNode(apNode, auiRight, apNextNode, uiEntry, 1);
            apNextNode->uiUsedEntries = uiEntry;
            aruiHeightModified = uiEntry < Order;
        }
    }

    // A node has one entry too few: takes some from a sibling, or merges with it.
    void HandleUnderflow(Node *apParent, Node *apUnderflow, unsigned int &aruiHeightModified, unsigned int auiIndex) {
        BSASSERT(802, aruiHeightModified && apUnderflow->uiUsedEntries == Order - 1 && apParent->QLeftEntryNode(auiIndex) == apUnderflow,
                 "ivalid precondition for HandleUnderflow");
        if (auiIndex < apParent->uiUsedEntries) {
            Node *pSibling = apParent->QRightEntryNode(auiIndex);
            unsigned int uiAvail = (pSibling->uiUsedEntries - (Order - 1)) / 2;
            MoveToNode(apUnderflow, Order - 1, apParent, auiIndex, 1);
            apUnderflow->SetRightEntryNode(Order - 1, pSibling->QLeftEntryNode(0));
            if (uiAvail) {
                unsigned int uiRemain = pSibling->uiUsedEntries - uiAvail;
                BSASSERT(816, uiRemain < EntryPerNode, "entry count underflow");
                MoveToNode(apUnderflow, Order, pSibling, 0, uiAvail - 1);
                MoveToNode(apParent, auiIndex, pSibling, uiAvail - 1, 1);
                pSibling->SetLeftEntryNode(0, apParent->QRightEntryNode(auiIndex));
                apParent->SetRightEntryNode(auiIndex, pSibling);
                MoveLeft(pSibling, 0, uiAvail, uiRemain);
                apUnderflow->uiUsedEntries = Order - 1 + uiAvail;
                pSibling->uiUsedEntries = uiRemain;
                aruiHeightModified = 0;
            } else {
                unsigned int uiUsed = apParent->uiUsedEntries - 1;
                BSASSERT(830, uiUsed < EntryPerNode, "entry count underflow");
                MoveToNode(apUnderflow, Order, pSibling, 0, Order);
                DeleteNode(pSibling, false);
                ShiftLeft(apParent, auiIndex, uiUsed);
                apParent->uiUsedEntries = uiUsed;
                apUnderflow->uiUsedEntries = EntryPerNode;
                aruiHeightModified = uiUsed < Order;
            }
        } else {
            --auiIndex;
            Node *pSibling = apParent->QLeftEntryNode(auiIndex);
            unsigned int uiAvail = (pSibling->uiUsedEntries - (Order - 1)) / 2;
            if (uiAvail) {
                unsigned int uiRemain = pSibling->uiUsedEntries - uiAvail;
                MoveRight(apUnderflow, 0, uiAvail, Order - 1);
                MoveToNode(apUnderflow, uiAvail - 1, apParent, auiIndex, 1);
                apUnderflow->SetRightEntryNode(uiAvail - 1, apUnderflow->QLeftEntryNode(0));
                MoveToNode(apUnderflow, 0, pSibling, uiRemain + 1, uiAvail - 1);
                MoveToNode(apParent, auiIndex, pSibling, uiRemain, 1);
                apUnderflow->SetLeftEntryNode(0, apParent->QRightEntryNode(auiIndex));
                apParent->SetRightEntryNode(auiIndex, apUnderflow);
                apUnderflow->uiUsedEntries = Order - 1 + uiAvail;
                pSibling->uiUsedEntries = uiRemain;
                aruiHeightModified = 0;
            } else {
                apParent->SetRightEntryNode(auiIndex, apUnderflow->QLeftEntryNode(0));
                MoveToNode(pSibling, Order, apParent, auiIndex, 1);
                MoveToNode(pSibling, Order + 1, apUnderflow, 0, Order - 1);
                DeleteNode(apUnderflow, false);
                pSibling->uiUsedEntries = EntryPerNode;
                unsigned int uiParentUsed = apParent->uiUsedEntries - 1;
                apParent->uiUsedEntries = uiParentUsed;
                aruiHeightModified = uiParentUsed < Order;
            }
        }
    }

    // The entries move with the nodes to their right.
    static void ShiftRight(Node *apNode, unsigned int auiStart, unsigned int auiEnd) {
        BSASSERT(884, auiEnd >= auiStart, "Invalid shift right");
        unsigned int uiToMove = auiEnd - auiStart;
        BSASSERT(886, uiToMove < EntryPerNode, "Invalid shift right");
        if (uiToMove) {
            BSmemmove(apNode->Entries + auiStart + 1, sizeof(EntryType) * uiToMove, apNode->Entries + auiStart,
                      sizeof(EntryType) * uiToMove);
            BSmemmove(apNode->pNodes + 2 + auiStart, sizeof(Node *) * uiToMove, apNode->pNodes + 1 + auiStart, sizeof(Node *) * uiToMove);
        }
    }

    static void ShiftLeft(Node *apNode, unsigned int auiEnd, unsigned int auiStart) {
        BSASSERT(899, auiEnd <= auiStart, "Invalid shift left");
        unsigned int uiToMove = auiStart - auiEnd;
        BSASSERT(901, uiToMove < EntryPerNode, "Invalid shift left");
        if (uiToMove) {
            BSmemmove(apNode->Entries + auiEnd, sizeof(EntryType) * uiToMove, apNode->Entries + auiEnd + 1, sizeof(EntryType) * uiToMove);
            BSmemmove(apNode->pNodes + 1 + auiEnd, sizeof(Node *) * uiToMove, apNode->pNodes + 2 + auiEnd, sizeof(Node *) * uiToMove);
        }
    }

    static void MoveRight(Node *apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount) {
        BSASSERT(917, auiDest >= auiStart, "Invalid move right");
        BSASSERT(918, auiDest + auiCount <= EntryPerNode, "Invalid move right");
        if (auiDest != auiStart && auiCount) {
            BSmemmove(apNode->Entries + auiDest, sizeof(EntryType) * auiCount, apNode->Entries + auiStart, sizeof(EntryType) * auiCount);
            BSmemmove(apNode->pNodes + 1 + auiDest, sizeof(Node *) * auiCount, apNode->pNodes + 1 + auiStart, sizeof(Node *) * auiCount);
        }
    }

    static void MoveLeft(Node *apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount) {
        BSASSERT(935, auiDest <= auiStart, "Invalid move left");
        BSASSERT(936, auiDest + auiCount <= EntryPerNode, "Invalid move left");
        if (auiStart != auiDest && auiCount) {
            BSmemmove(apNode->Entries + auiDest, sizeof(EntryType) * auiCount, apNode->Entries + auiStart, sizeof(EntryType) * auiCount);
            BSmemmove(apNode->pNodes + 1 + auiDest, sizeof(Node *) * auiCount, apNode->pNodes + 1 + auiStart, sizeof(Node *) * auiCount);
        }
    }

    static void MoveToNode(Node *apDestNode, unsigned int auiDestIndex, Node *apSourceNode, unsigned int auiSourceIndex,
                           unsigned int auiCount) {
        BSASSERT(953, auiDestIndex + auiCount <= EntryPerNode, "Invalid destination offset or count.");
        BSASSERT(954, auiSourceIndex + auiCount <= EntryPerNode, "Invalid source offset or count.");
        if (auiCount) {
            BSmemcpy(apDestNode->Entries + auiDestIndex, sizeof(EntryType) * auiCount, apSourceNode->Entries + auiSourceIndex,
                     sizeof(EntryType) * auiCount);
            BSmemcpy(apDestNode->pNodes + 1 + auiDestIndex, sizeof(Node *) * auiCount, apSourceNode->pNodes + 1 + auiSourceIndex,
                     sizeof(Node *) * auiCount);
        }
    }

    template <class Functor>
    static bool Search(const Node *apNode, const Key &arKey, Functor &arFunctor) {
        bool bResult = false;
        const Node *pNode = apNode;
        do {
            unsigned int uiUsed = pNode->uiUsedEntries;
            unsigned int uiLeft = 0;
            unsigned int uiRight = uiUsed;
            while (uiLeft < uiRight) {
                unsigned int uiIndex = (uiLeft + uiRight) >> 1;
                if (arKey <= pNode->Entries[uiIndex].QKey())
                    uiRight = uiIndex;
                else
                    uiLeft = uiIndex + 1;
            }
            if (uiRight < uiUsed && pNode->Entries[uiRight].QKey() == arKey) {
                arFunctor(pNode->Entries[uiRight].QValue());
                bResult = true;
                break;
            }
            pNode = pNode->QLeftEntryNode(uiRight);
        } while (pNode);
        return bResult;
    }

    template <class Functor>
    bool SearchAtRoot(const Key &arKey, Functor &arFunctor) const {
        return pRoot ? Search(pRoot, arKey, arFunctor) : false;
    }

    template <class Functor>
    static BSContainer::ForEachResult IterateNode(const Node *apNode, const Functor &arFunctor) {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        unsigned int uiEntry = apNode->uiUsedEntries;
        if (uiEntry) {
            const EntryType *pEntry = apNode->Entries;
            Node *const *ppCurr = apNode->pNodes;
            do {
                if (*ppCurr)
                    eResult = IterateNode(*ppCurr, arFunctor);
                if (eResult == BSContainer::Continue)
                    eResult = arFunctor(pEntry->QKey(), pEntry->QValue());
                if (eResult != BSContainer::Continue)
                    break;
                ++pEntry;
                ++ppCurr;
                --uiEntry;
            } while (uiEntry);
            if (eResult == BSContainer::Continue && *ppCurr)
                eResult = IterateNode(*ppCurr, arFunctor);
        }
        return eResult;
    }

    Node *NewNode() {
        Node *pResult = pAvailNodes;
        if (pResult) {
            pAvailNodes = pResult->QLeftEntryNode(0);
        } else {
            pResult = static_cast<Node *>(Allocator::Allocate(uiNodeSize));
            uiAllocatedSize += EntryPerNode;
        }
        pResult->SetLeftEntryNode(0, nullptr);
        pResult->uiUsedEntries = 0;
        return pResult;
    }

    void DeleteNode(Node *apNode, bool abFreeMemory) {
        if (abFreeMemory) {
            Allocator::Deallocate(apNode);
            uiAllocatedSize -= EntryPerNode;
        } else {
            apNode->SetLeftEntryNode(0, pAvailNodes);
            apNode->uiUsedEntries = 0;
            pAvailNodes = apNode;
        }
    }

    template <class Functor>
    void ClearNode(Node **appNode, Functor &arFunctor, bool abFreeMemory) {
        Node *pNode = *appNode;
        if (pNode) {
            unsigned int uiEntry = pNode->uiUsedEntries;
            if (uiEntry) {
                EntryType *pEntry = pNode->Entries;
                Node **ppCurr = pNode->pNodes;
                do {
                    ClearNode(ppCurr, arFunctor, abFreeMemory);
                    arFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                    ++pEntry;
                    ++ppCurr;
                } while (--uiEntry);
                ClearNode(ppCurr, arFunctor, abFreeMemory);
            }
            DeleteNode(pNode, abFreeMemory);
        }
        *appNode = nullptr;
    }

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node *pRoot;
    Node *pAvailNodes;
};

template <class Key, class Value, class EntryType, class Allocator, int uiNodeSize, int uiAllocatorArg>
class BSTBTree : public BSTHashMapBase<
                     BSTHashMapTraits<Key, Value, BSTBTreePolicy<Key, Value, EntryType, Allocator, uiNodeSize, uiAllocatorArg> > > {
public:
    typedef BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTBTreePolicy<Key, Value, EntryType, Allocator, uiNodeSize, uiAllocatorArg> > >
        BaseType;

    BSTBTree() {}
    BSTBTree(unsigned int auiBaseSize) : BaseType(auiBaseSize) {}
    BSTBTree(const BSTBTree &arSource) : BaseType(arSource) {}
    ~BSTBTree() {}

private:
    const BSTBTree &operator=(const BSTBTree &);
};
