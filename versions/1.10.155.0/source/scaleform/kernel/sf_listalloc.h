#pragma once
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_allocator.h"

namespace Scaleform {

// Allocates single elements from pages of ElementsInPage. Free elements are in a list, and memory is released only all at once.
template <class T, int ElementsInPage, class Allocator>
class ListAllocBase {
public:
    struct PageType {
        T Data[ElementsInPage];
        PageType *pNext;
    };

    struct NodeType {
        NodeType *pNext;
    };

    typedef T ValueType;
    typedef Allocator AllocatorType;
    typedef ListAllocBase<T, ElementsInPage, Allocator> SelfType;

protected:
    ListAllocBase(void *pheap) : FirstPage(0), LastPage(0), NumElementsInPage(ElementsInPage), FirstEmptySlot(0), pHeapOrPtr(pheap) { }

public:
    ListAllocBase() : FirstPage(0), LastPage(0), NumElementsInPage(ElementsInPage), FirstEmptySlot(0), pHeapOrPtr(this) { }
    ~ListAllocBase() { freeMem(); }

    void ClearAndRelease() {
        freeMem();
        FirstPage = LastPage = 0;
        NumElementsInPage = ElementsInPage;
        FirstEmptySlot = 0;
    }

    UPInt GetNumBytes() const {
        UPInt bytes = 0;
        for (const PageType *page = FirstPage; page; page = page->pNext)
            bytes += sizeof(PageType);
        return bytes;
    }

    T *Alloc() {
        T *ptr = allocate();
        Allocator::Construct(ptr);
        return ptr;
    }

    T *Alloc(const T &v) {
        T *ptr = allocate();
        Allocator::Construct(ptr, v);
        return ptr;
    }

    // The element must come from this allocator.
    void Free(T *ptr) {
        Allocator::Destruct(ptr);
        ((NodeType *)ptr)->pNext = FirstEmptySlot;
        FirstEmptySlot = (NodeType *)ptr;
    }

private:
    ListAllocBase(const SelfType &);
    const SelfType &operator=(SelfType &);

    T *allocate() {
        T *ret;
        if (FirstEmptySlot) {
            ret = (T *)FirstEmptySlot;
            FirstEmptySlot = FirstEmptySlot->pNext;
            return ret;
        }
        if (NumElementsInPage < ElementsInPage) {
            ret = &LastPage->Data[NumElementsInPage];
            ++NumElementsInPage;
            return ret;
        }
        PageType *newPage = (PageType *)Allocator::Alloc(pHeapOrPtr, sizeof(PageType), __FILE__, __LINE__);
        newPage->pNext = 0;
        if (LastPage) {
            LastPage->pNext = newPage;
            LastPage = newPage;
        } else {
            FirstPage = LastPage = newPage;
        }
        NumElementsInPage = 1;
        return LastPage->Data;
    }

    void freeMem() {
        PageType *page = FirstPage;
        while (page) {
            PageType *next = page->pNext;
            Allocator::Free(page);
            page = next;
        }
    }

    PageType *FirstPage;
    PageType *LastPage;
    unsigned NumElementsInPage;
    NodeType *FirstEmptySlot;
    void *pHeapOrPtr;
};

template <class T, int ElementsInPage = 127, int SID = 2>
class ListAllocLH_POD : public ListAllocBase<T, ElementsInPage, AllocatorLH_POD<T, SID> > {
public:
    typedef ListAllocLH_POD<T, ElementsInPage, SID> SelfType;
    typedef T ValueType;
    typedef AllocatorLH_POD<T, SID> AllocatorType;
};

template <class T, int ElementsInPage = 127, int SID = 2>
class ListAllocLH : public ListAllocBase<T, ElementsInPage, AllocatorLH<T, SID> > {
public:
    typedef ListAllocLH<T, ElementsInPage, SID> SelfType;
    typedef T ValueType;
    typedef AllocatorLH<T, SID> AllocatorType;
};

template <class T, int ElementsInPage = 127, int SID = 2>
class ListAllocDH : public ListAllocBase<T, ElementsInPage, AllocatorDH<T, SID> > {
public:
    typedef ListAllocDH<T, ElementsInPage, SID> SelfType;
    typedef T ValueType;
    typedef AllocatorDH<T, SID> AllocatorType;

    ListAllocDH(void *pheap) : ListAllocBase<T, ElementsInPage, AllocatorDH<T, SID> >(pheap) { }
};

}  // namespace Scaleform
