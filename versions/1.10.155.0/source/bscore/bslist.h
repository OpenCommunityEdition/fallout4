#pragma once
#include "bscore/bscoretypes.h"

template <class T> class BSListBase;
template <class T> class BSListItem;

template <class T>
class BSListItem {
public:
    BSListItem<T> * m_pkNext;
    BSListItem<T> * m_pkPrev;
    T m_element;
};

template <class T>
class BSListBase {
    // TODO ~BSListBase: DEPENDENT ~BSListBase()
protected:
    virtual BSListItem<T> * NewItem() = 0;
    // TODO DeleteItem: DEPENDENT DeleteItem(BSListItem<T> *)
    // TODO BSListBase: DEPENDENT BSListBase(const BSListBase<T> &)
    // TODO BSListBase: DEPENDENT BSListBase()
    // TODO GetSize: DEPENDENT GetSize()
    // TODO IsEmpty: DEPENDENT IsEmpty()
    // TODO RemoveAll: DEPENDENT RemoveAll()
    // TODO GetHeadPos: DEPENDENT * GetHeadPos()
    // TODO GetTailPos: DEPENDENT * GetTailPos()
    // TODO GetNextPos: DEPENDENT * GetNextPos(DEPENDENT *)
    // TODO GetPrevPos: DEPENDENT * GetPrevPos(DEPENDENT *)
    // TODO MoveToBefore: DEPENDENT MoveToBefore(DEPENDENT *, DEPENDENT *)
    // TODO MoveToAfter: DEPENDENT MoveToAfter(DEPENDENT *, DEPENDENT *)
    // TODO AddNodeHead: DEPENDENT AddNodeHead(BSListItem<T> *)
    // TODO AddNodeTail: DEPENDENT AddNodeTail(BSListItem<T> *)
    // TODO AddNodeAfter: DEPENDENT * AddNodeAfter(DEPENDENT *, BSListItem<T> *)
    // TODO AddNodeBefore: DEPENDENT * AddNodeBefore(DEPENDENT *, BSListItem<T> *)
private:
    BSListBase<T> & operator=(const BSListBase<T> &);
    // TODO m_uiCount: its type differs between instantiations, such as unsigned int
protected:
    BSListItem<T> * m_pkHead;
    BSListItem<T> * m_pkTail;
};

template <class T>
class BSPointerListBase : public BSListBase<T> {
    // TODO ~BSPointerListBase: DEPENDENT ~BSPointerListBase()
    // TODO AddHead: DEPENDENT AddHead(const T &)
    // TODO AddTail: DEPENDENT AddTail(const T &)
    // TODO InsertBefore: DEPENDENT * InsertBefore(DEPENDENT *, const T &)
    // TODO InsertAfter: DEPENDENT * InsertAfter(DEPENDENT *, const T &)
public:
    const T & GetHead() const;
    const T & GetTail() const;
    // TODO Get: const T & Get(DEPENDENT *)
    // TODO GetNext: const T & GetNext(DEPENDENT *&)
    // TODO GetPrev: const T & GetPrev(DEPENDENT *&)
    T RemoveHead();
    T RemoveTail();
    T Remove(const T &);
    // TODO RemovePos: T RemovePos(DEPENDENT *&)
    // TODO FindPos: DEPENDENT * FindPos(const T &, DEPENDENT *)
    // TODO Sort: DEPENDENT Sort(DEPENDENT (*)(DEPENDENT *, DEPENDENT *))
protected:
    virtual BSListItem<T> * NewItem();
    // TODO DeleteItem: DEPENDENT DeleteItem(BSListItem<T> *)
};

template <class T>
class BSList : public BSPointerListBase<T> {
};
