#pragma once
#include "bscore/bscoretypes.h"

template <class T, template <class> class U> class BSTList;
template <class T> class BSTListConstIterator;
template <class T> class BSTListIterator;
template <class T> class BSTListNode;

template <class T, template <class> class U>
class BSTList : protected U<T> {
public:
    typedef BSTListIterator<T> Iterator;
    typedef BSTListConstIterator<T> ConstIterator;
    typedef U<T> AllocatorType;
    BSTList(const BSTList<T, U> &);
    BSTList();
    const BSTList<T, U> & operator=(const BSTList<T, U> &);
    ~BSTList();
private:
    void AddFront(BSTListNode<T> * apNode);
public:
    bool AddFront();
    bool AddFront(const T & apNode);
private:
    void AddBack(BSTListNode<T> * apNode);
public:
    bool AddBack();
    bool AddBack(const T & apNode);
    BSTListIterator<T> Begin();
    BSTListConstIterator<T> Begin() const;
    BSTListIterator<T> End();
    BSTListConstIterator<T> End() const;
    BSTListConstIterator<T> begin() const;
    BSTListConstIterator<T> end() const;
    BSTListIterator<T> RBegin();
    BSTListConstIterator<T> RBegin() const;
    BSTListIterator<T> REnd();
    BSTListConstIterator<T> REnd() const;
    const T & GetAt(BSTListConstIterator<T> aWhere) const;
    void SetAt(BSTListIterator<T>, const T &);
    const T & GetFirst() const;
    const T & GetLast() const;
    void SetFirst(const T &);
    void SetLast(const T &);
private:
    void Insert(BSTListNode<T> * apNode, BSTListNode<T> * apBeforeNode);
public:
    BSTListIterator<T> Insert(BSTListIterator<T>);
    BSTListIterator<T> Insert(BSTListIterator<T> apNode, const T & apBeforeNode);
    BSTListIterator<T> RemoveAt(BSTListIterator<T> aWhere);
    void RemoveFirst();
    void RemoveLast();
    void Clear();
    bool QEmpty() const;
    unsigned int ComputeSize() const;
    void Swap(BSTListIterator<T>, BSTListIterator<T>);
private:
    bool CreateList();
    void DestroyList();
    BSTListNode<T> * CreateNode();
    BSTListNode<T> * CreateNode(const T & aP0);
    void DeleteNode(BSTListNode<T> *);
    void Remove(BSTListNode<T> * apNode);
    BSTListNode<T> * pList;
};

template <class T>
class BSTListHeapAllocator {
public:
    BSTListHeapAllocator();
    BSTListNode<T> * Allocate();
    void Deallocate(BSTListNode<T> * apNode);
};

template <class T>
class BSTListConstIterator {
protected:
    BSTListConstIterator(BSTListNode<T> * apCurrent);
public:
    BSTListConstIterator(const BSTListConstIterator<T> & apCurrent);
    BSTListConstIterator();
    ~BSTListConstIterator();
    const BSTListConstIterator<T> & operator=(const BSTListConstIterator<T> & aCIt);
    bool operator==(const BSTListConstIterator<T> & aCIt) const;
    bool operator!=(const BSTListConstIterator<T> & aCIt) const;
    const T & operator*() const;
    const T * operator->() const;
    BSTListConstIterator<T> & operator++();
    BSTListConstIterator<T> & operator--();
protected:
    BSTListNode<T> * pCurrent;
};

template <class T>
class BSTListIterator : public BSTListConstIterator<T> {
    BSTListIterator(BSTListNode<T> * apCurrent);
public:
    BSTListIterator(const BSTListIterator<T> & apCurrent);
    BSTListIterator();
    ~BSTListIterator();
    const BSTListIterator<T> & operator=(const BSTListIterator<T> & aIt);
    T & operator*() const;
    T * operator->() const;
    BSTListIterator<T> & operator++();
    BSTListIterator<T> & operator--();
};

template <class T>
class BSTListNode {
    // TODO BSTListNode: its parameters differ between instantiations
    ~BSTListNode();
public:
    void ConstructT();
    void ConstructT(const T & aP0);
    void DestroyT();
    BSTListNode<T> * pNext;
    BSTListNode<T> * pPrev;
    T Data;
};
