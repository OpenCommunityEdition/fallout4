#pragma once

template <class T, class U> class NiTListBase;
template <class T> class NiTListItem;

template <class T>
class NiTListItem {
public:
    NiTListItem<T> * m_pkNext;
    NiTListItem<T> * m_pkPrev;
    T m_element;
};

template <class T, class U>
class NiTListBase {
public:
    struct AntiBloatAllocator : public T {
        unsigned int m_uiCount;
    };
    unsigned int GetSize() const;
    bool IsEmpty() const;
    void * GetHeadPos() const;
    void * GetTailPos() const;
    void * GetNextPos(void * kPos) const;
    void * GetPrevPos(void *) const;
    void MoveToBefore(void * kObjectToMove, void * kDestination);
    void MoveToAfter(void *, void *);
private:
    NiTListBase(const NiTListBase<T, U> &);
protected:
    NiTListBase();
    ~NiTListBase();
    void AddNodeHead(NiTListItem<U> * pkNode);
    void AddNodeTail(NiTListItem<U> * pkNode);
    void * AddNodeAfter(void *, NiTListItem<U> *);
    void * AddNodeBefore(void * kPos, NiTListItem<U> * pkNode);
private:
    NiTListBase<T, U> & operator=(const NiTListBase<T, U> &);
protected:
    NiTListItem<U> * m_pkHead;
    NiTListItem<U> * m_pkTail;
    typename NiTListBase<T, U>::AntiBloatAllocator m_kAllocator;
};
