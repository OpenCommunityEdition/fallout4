#pragma once
#include "bscore/bsthashmap.h"

template <class T, class U, class V, class W, int X, int Y> class BSTBTree;
template <class T, class U, class V, class W, int X, int Y> class BSTBTreePolicy;
template <class T, class U, class V> struct BSTHashMapTraits;

template <class T, class U, class V, class W, int X, int Y>
class BSTBTreePolicy : protected W {
public:
    struct ExtractValueFunctor {
    private:
        ExtractValueFunctor(const typename BSTBTreePolicy<T, U, V, W, X, Y>::ExtractValueFunctor & arValueStore);
        // TODO ExtractValueFunctor: void ExtractValueFunctor(DEPENDENT &)
        // TODO operator(): void operator()(const DEPENDENT &)
        const typename BSTBTreePolicy<T, U, V, W, X, Y>::ExtractValueFunctor & operator=(const typename BSTBTreePolicy<T, U, V, W, X, Y>::ExtractValueFunctor &);
        // TODO rValueStore: its type differs between instantiations, such as ?
    };
    struct NoOpFunctor {
        // TODO operator(): void operator()(const DEPENDENT &)
        // TODO operator(): BSContainer::ForEachResult operator()(const T &, const DEPENDENT &)
    };
    struct EntryAccum {
        EntryAccum(const typename BSTBTreePolicy<T, U, V, W, X, Y>::EntryAccum &);
        // TODO EntryAccum: void EntryAccum(const T &, const DEPENDENT &)
        EntryAccum();
        ~EntryAccum();
        const typename BSTBTreePolicy<T, U, V, W, X, Y>::EntryAccum & operator=(const typename BSTBTreePolicy<T, U, V, W, X, Y>::EntryAccum & arRhs);
        void AdoptNodeEntry(typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apNode, unsigned int auiIndex);
        // TODO Entry: its type differs between instantiations, such as BSTScrapSet<TESObjectREFR *>::Entry
        typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * pNode;
    };
    struct Node {
    private:
        Node(const typename BSTBTreePolicy<T, U, V, W, X, Y>::Node &);
    public:
        Node();
        ~Node();
        typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * QLeftEntryNode(unsigned int auiEntryIndex) const;
        void SetLeftEntryNode(unsigned int auiEntryIndex, typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apNode);
        typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * QRightEntryNode(unsigned int auiIndex) const;
        void SetRightEntryNode(unsigned int auiEntryIndex, typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apNode);
        void SetFromAccum(unsigned int auiIndex, const typename BSTBTreePolicy<T, U, V, W, X, Y>::EntryAccum & arAccum);
    private:
        const typename BSTBTreePolicy<T, U, V, W, X, Y>::Node & operator=(const typename BSTBTreePolicy<T, U, V, W, X, Y>::Node &);
        // TODO Entries: its type differs between instantiations, such as BSStaticTriShapeDB::Builder::BTEntry[20]
        // TODO pNodes: its type differs between instantiations, such as BSTBTreePolicy<BSSHA1::Value, BSStaticTriShapeDB::Builder::DataList, BSStaticTriShapeDB::Builder::BTEntry, BSTObjectArenaHeapAlloc, 1024, 0>::Node * [21]
    public:
        unsigned int uiUsedEntries;
    };
    template <class Z>
    struct PreviousValueInvokedDetect {
        PreviousValueInvokedDetect(const typename BSTBTreePolicy<T, U, V, W, X, Y>::PreviousValueInvokedDetect<Z> & arHandler);
        PreviousValueInvokedDetect(Z & arHandler);
        // TODO operator=: const typename BSTBTreePolicy<T, U, V, W, X, Y>::PreviousValueInvokedDetect<Z> & operator=(const DEPENDENT &)
        const typename BSTBTreePolicy<T, U, V, W, X, Y>::PreviousValueInvokedDetect<Z> & operator=(const typename BSTBTreePolicy<T, U, V, W, X, Y>::PreviousValueInvokedDetect<Z> & arValue);
        Z & rHandler;
        unsigned int uiUniqueKey;
    };
    // TODO BSTBTreePolicy: its parameters differ between instantiations
    // TODO BSTBTreePolicy: its parameters differ between instantiations
    ~BSTBTreePolicy();
    // TODO SetAtImpl: bool SetAtImpl(const T &, const DEPENDENT &)
    // TODO SetAtIfNotPresentImpl: bool SetAtIfNotPresentImpl(const T &, const DEPENDENT &)
    // TODO RemoveAtImpl: bool RemoveAtImpl(const T &, DEPENDENT &)
    bool RemoveImpl(const T & arKey);
    // TODO GetAtImpl: bool GetAtImpl(const T &, DEPENDENT &)
    bool QContainsKeyImpl(const T & arKey) const;
    void ClearImpl(bool abFreeMemory);
    unsigned int QSizeImpl() const;
    unsigned int QAllocSizeImpl() const;
    void SwapImpl(BSTBTreePolicy<T, U, V, W, X, Y> &);
private:
    void RemoveEntryFromNonLeaf(typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apNode, typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apNextNode, unsigned int & aruiHeightModified, unsigned int auiRight);
    void HandleUnderflow(typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apParent, typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apUnderflow, unsigned int & aruiHeightModified, unsigned int auiIndex);
    static void ShiftRight(typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apNode, unsigned int auiStart, unsigned int auiEnd);
    static void ShiftLeft(typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apNode, unsigned int auiEnd, unsigned int auiStart);
    static void MoveRight(typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
    static void MoveLeft(typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount);
    static void MoveToNode(typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apDestNode, unsigned int auiDestIndex, typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apSourceNode, unsigned int auiSourceIndex, unsigned int auiCount);
    typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * NewNode();
    void DeleteNode(typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * apNode, bool abFreeMemory);
public:
    static const bool bFreeMemoryOnClearC;
private:
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * pRoot;
    typename BSTBTreePolicy<T, U, V, W, X, Y>::Node * pAvailNodes;
};

template <class T, class U, class V, class W, int X, int Y>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<T, U, BSTBTreePolicy<T, U, V, W, X, Y> > > {
public:
    typedef BSTHashMapBase<BSTHashMapTraits<T, U, BSTBTreePolicy<T, U, V, W, X, Y> > > BaseType;
    BSTBTree(const BSTBTree<T, U, V, W, X, Y> & auiBaseSize);
    BSTBTree(unsigned int auiBaseSize);
    BSTBTree();
    ~BSTBTree();
private:
    const BSTBTree<T, U, V, W, X, Y> & operator=(const BSTBTree<T, U, V, W, X, Y> &);
};
