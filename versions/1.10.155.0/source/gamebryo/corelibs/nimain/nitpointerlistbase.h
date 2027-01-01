#pragma once
#include "gamebryo/corelibs/nimain/nitlistbase.h"

template <class T> class NiTListItem;

template <class T, class U>
class NiTPointerListBase : public NiTListBase<T, U> {
public:
    ~NiTPointerListBase();
    void AddHead(const U & element);
    void AddTail(const U & element);
    void * InsertBefore(void * kPos, const U & element);
    void * InsertAfter(void *, const U &);
    const U & GetHead() const;
    const U & GetTail() const;
    const U & Get(void * kPos) const;
    const U & GetNext(void *& kPos) const;
    const U & GetPrev(void *&) const;
    U RemoveHead();
    U RemoveTail();
    U Remove(const U & element);
    U RemovePos(void *& kPos);
    void * FindPos(const U & element, void * kStart) const;
    void RemoveAll();
    void Sort(int (*)(void *, void *));
protected:
    NiTListItem<U> * NewItem();
    void DeleteItem(NiTListItem<U> * pkItem);
};
