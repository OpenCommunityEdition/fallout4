#pragma once
#include "bscore/bscoretypes.h"
#include <new>

template <class T>
class BSTListHeapAllocator;
template <class T>
class BSTListConstIterator;
template <class T>
class BSTListIterator;
template <class T, template <class> class Allocator>
class BSTList;

// A node has memory for an item, which is constructed on its own: the node at the end of a list has none.
template <class T>
class BSTListNode {
    BSTListNode();
    BSTListNode(const BSTListNode<T> &);
    ~BSTListNode();

public:
    void ConstructT();
    void ConstructT(const T &aP0);
    void DestroyT();

    BSTListNode<T> *pNext;
    BSTListNode<T> *pPrev;
    T Data;
};

// A list in both directions. Its nodes form a ring with pList, which is allocated with the first item.
template <class T, template <class> class Allocator = BSTListHeapAllocator>
class BSTList : protected Allocator<T> {
public:
    typedef BSTListIterator<T> Iterator;
    typedef BSTListConstIterator<T> ConstIterator;
    typedef Allocator<T> AllocatorType;

    BSTList(const BSTList<T, Allocator> &arOther);
    BSTList();
    const BSTList<T, Allocator> &operator=(const BSTList<T, Allocator> &arOther);
    ~BSTList();

private:
    void AddFront(BSTListNode<T> *apNode);

public:
    bool AddFront();
    bool AddFront(const T &aItem);

private:
    void AddBack(BSTListNode<T> *apNode);

public:
    bool AddBack();
    bool AddBack(const T &aItem);

    Iterator Begin();
    ConstIterator Begin() const;
    Iterator End();
    ConstIterator End() const;
    ConstIterator begin() const { return Begin(); }
    ConstIterator end() const { return End(); }
    Iterator RBegin();
    ConstIterator RBegin() const;
    Iterator REnd();
    ConstIterator REnd() const;

    const T &GetAt(ConstIterator aWhere) const;
    void SetAt(Iterator aWhere, const T &aItem);
    const T &GetFirst() const;
    const T &GetLast() const;
    void SetFirst(const T &aItem);
    void SetLast(const T &aItem);

private:
    void Insert(BSTListNode<T> *apNode, BSTListNode<T> *apBeforeNode);

public:
    Iterator Insert(Iterator aBefore);
    Iterator Insert(Iterator aBefore, const T &aItem);

    // Returns the place after the item that was removed.
    Iterator RemoveAt(Iterator aWhere);
    void RemoveFirst();
    void RemoveLast();
    void Clear();
    bool QEmpty() const;
    unsigned int ComputeSize() const;
    void Swap(Iterator aWhere1, Iterator aWhere2);

private:
    bool CreateList();
    void DestroyList();
    BSTListNode<T> *CreateNode();
    BSTListNode<T> *CreateNode(const T &aP0);
    void DeleteNode(BSTListNode<T> *apNode);
    void Remove(BSTListNode<T> *apNode);

    BSTListNode<T> *pList;
};

template <class T>
class BSTListHeapAllocator {
public:
    BSTListHeapAllocator() {}
    BSTListNode<T> *Allocate();
    void Deallocate(BSTListNode<T> *apNode);
};

template <class T>
class BSTListConstIterator {
    template <class U, template <class> class Allocator>
    friend class BSTList;

protected:
    BSTListConstIterator(BSTListNode<T> *apCurrent);

public:
    BSTListConstIterator(const BSTListConstIterator<T> &aCIt);
    BSTListConstIterator();
    ~BSTListConstIterator();
    const BSTListConstIterator<T> &operator=(const BSTListConstIterator<T> &aCIt);
    bool operator==(const BSTListConstIterator<T> &aCIt) const;
    bool operator!=(const BSTListConstIterator<T> &aCIt) const;
    const T &operator*() const;
    const T *operator->() const;
    BSTListConstIterator<T> &operator++();
    BSTListConstIterator<T> &operator--();

protected:
    BSTListNode<T> *pCurrent;
};

template <class T>
class BSTListIterator : public BSTListConstIterator<T> {
    template <class U, template <class> class Allocator>
    friend class BSTList;

    BSTListIterator(BSTListNode<T> *apCurrent);

public:
    BSTListIterator(const BSTListIterator<T> &aIt);
    BSTListIterator();
    ~BSTListIterator();
    const BSTListIterator<T> &operator=(const BSTListIterator<T> &aIt);
    T &operator*() const;
    T *operator->() const;
    BSTListIterator<T> &operator++();
    BSTListIterator<T> &operator--();
};

#include "bscore/bstlist.inl"
