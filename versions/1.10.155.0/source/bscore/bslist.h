#pragma once
#include "bscore/bscoretypes.h"

template <class T>
class BSListItem {
public:
    BSListItem<T> *m_pkNext;
    BSListItem<T> *m_pkPrev;
    T m_element;
};

// A list in both directions, after NiTListBase. A position is a pointer to an item, which its user does not look into.
template <class T>
class BSListBase {
public:
    virtual ~BSListBase();

protected:
    virtual BSListItem<T> *NewItem() = 0;
    virtual void DeleteItem(BSListItem<T> *apkItem) = 0;

    BSListBase();
    BSListBase(const BSListBase<T> &);

public:
    unsigned int GetSize() const;
    bool IsEmpty() const;
    void RemoveAll();
    void *GetHeadPos() const;
    void *GetTailPos() const;
    void *GetNextPos(void *apPos) const;
    void *GetPrevPos(void *apPos) const;

protected:
    void AddNodeHead(BSListItem<T> *apkItem);
    void AddNodeTail(BSListItem<T> *apkItem);

private:
    BSListBase<T> &operator=(const BSListBase<T> &);

protected:
    BSListItem<T> *m_pkHead;
    BSListItem<T> *m_pkTail;
    unsigned int m_uiCount;
};

template <class T>
class BSPointerListBase : public BSListBase<T> {
public:
    virtual ~BSPointerListBase();

    void AddHead(const T &element);
    void AddTail(const T &element);
    const T &GetHead() const { return this->m_pkHead->m_element; }
    const T &GetTail() const { return this->m_pkTail->m_element; }
    const T &Get(void *apPos) const;

    // These go on to the next position in that direction.
    const T &GetNext(void *&arpPos) const;
    const T &GetPrev(void *&arpPos) const;

    T RemoveHead();
    T RemoveTail();
    T RemovePos(void *&arpPos);

protected:
    virtual BSListItem<T> *NewItem();
    virtual void DeleteItem(BSListItem<T> *apkItem);
};

template <class T>
class BSList : public BSPointerListBase<T> {
};

#include "bscore/bslist.inl"
