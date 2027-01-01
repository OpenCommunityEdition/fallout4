#pragma once
#include "gamebryo/corelibs/nimain/nitlistbase.h"

// A list of pointers, or of other elements that 0 can be assigned to.
template <class TAlloc, class T>
class NiTPointerListBase : public NiTListBase<TAlloc, T> {
public:
    ~NiTPointerListBase();

    void AddHead(const T &element);
    void AddTail(const T &element);
    void *InsertBefore(void *kPos, const T &element);
    void *InsertAfter(void *kPos, const T &element);

    const T &GetHead() const;
    const T &GetTail() const;
    const T &Get(void *kPos) const;

    // These two move the position on.
    const T &GetNext(void *&kPos) const;
    const T &GetPrev(void *&kPos) const;

    T RemoveHead();
    T RemoveTail();
    T Remove(const T &element);
    T RemovePos(void *&kPos);
    void RemoveAll();

    void *FindPos(const T &element, void *kStart = 0) const;

    void Sort(int (*pfnCompare)(void *, void *));

protected:
    NiTListItem<T> *NewItem();
    void DeleteItem(NiTListItem<T> *pkItem);
};

#include "gamebryo/corelibs/nimain/nitpointerlistbase.inl"
