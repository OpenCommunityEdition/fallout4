#pragma once

template <class T>
class NiTListItem {
public:
    NiTListItem<T> *m_pkNext;
    NiTListItem<T> *m_pkPrev;
    T m_element;
};

// A doubly linked list. Positions are nodes as void *; 0 is the end.
template <class TAlloc, class T>
class NiTListBase {
public:
    // Derived from the allocator, which mostly has no members, so that it takes no space.
    struct AntiBloatAllocator : public TAlloc {
        unsigned int m_uiCount;
    };

    unsigned int GetSize() const;
    bool IsEmpty() const;

    void *GetHeadPos() const;
    void *GetTailPos() const;
    void *GetNextPos(void *kPos) const;
    void *GetPrevPos(void *kPos) const;

    void MoveToBefore(void *kObjectToMove, void *kDestination);
    void MoveToAfter(void *kObjectToMove, void *kDestination);

protected:
    NiTListBase();
    ~NiTListBase();

    void AddNodeHead(NiTListItem<T> *pkNode);
    void AddNodeTail(NiTListItem<T> *pkNode);
    void *AddNodeAfter(void *kPos, NiTListItem<T> *pkNode);
    void *AddNodeBefore(void *kPos, NiTListItem<T> *pkNode);

    NiTListItem<T> *m_pkHead;
    NiTListItem<T> *m_pkTail;
    AntiBloatAllocator m_kAllocator;

private:
    NiTListBase(const NiTListBase<TAlloc, T> &);
    NiTListBase<TAlloc, T> &operator=(const NiTListBase<TAlloc, T> &);
};

#include "gamebryo/corelibs/nimain/nitlistbase.inl"
