#pragma once
#include "scaleform/kernel/sf_types.h"

namespace Scaleform {

// The links of an element of an intrusive list. The element derives from ListNode of its own class.
template <class T>
struct ListNode {
    union {
        T *pPrev;
        void *pVoidPrev;
    };
    union {
        T *pNext;
        void *pVoidNext;
    };

    void RemoveNode() {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (T *)~(UPInt)0;
        pNext = (T *)~(UPInt)0;
    }

    void ReplaceNodeWith(T *pnew) {
        pPrev->pNext = pnew;
        pNext->pPrev = pnew;
        pnew->pPrev = pPrev;
        pnew->pNext = pNext;
    }

    void InsertNodeAfter(T *p) {
        p->pPrev = pNext->pPrev;
        p->pNext = pNext;
        pNext->pPrev = p;
        pNext = p;
    }

    void InsertNodeBefore(T *p) {
        p->pNext = pNext->pPrev;
        p->pPrev = pPrev;
        pPrev->pNext = p;
        pPrev = p;
    }

    void Alloc_MoveTo(ListNode<T> *pdest) {
        pdest->pNext = pNext;
        pdest->pPrev = pPrev;
        pPrev->pNext = (T *)pdest;
        pNext->pPrev = (T *)pdest;
    }
};

// Doubly linked intrusive list. Root closes the ring, so that no operation has to test for the ends.
template <class T, class B = T>
class List {
public:
    typedef T ValueType;

    List() { Root.pNext = Root.pPrev = (T *)(B *)&Root; }

    void Clear() { Root.pNext = Root.pPrev = (T *)(B *)&Root; }

    const T *GetFirst() const { return (const T *)Root.pNext; }
    const T *GetLast() const { return (const T *)Root.pPrev; }
    T *GetFirst() { return (T *)Root.pNext; }
    T *GetLast() { return (T *)Root.pPrev; }

    bool IsEmpty() const { return Root.pNext == (const T *)(const B *)&Root; }
    bool IsFirst(const T *p) const { return p == Root.pNext; }
    bool IsLast(const T *p) const { return p == Root.pPrev; }
    bool IsNull(const T *p) const { return p == (const T *)(const B *)&Root; }

    static const T *GetPrev(const T *p) { return (const T *)p->pPrev; }
    static const T *GetNext(const T *p) { return (const T *)p->pNext; }
    static T *GetPrev(T *p) { return (T *)p->pPrev; }
    static T *GetNext(T *p) { return (T *)p->pNext; }

    void PushFront(T *p) {
        p->pNext = Root.pNext;
        p->pPrev = (T *)(B *)&Root;
        Root.pNext->pPrev = p;
        Root.pNext = p;
    }

    void PushBack(T *p) {
        p->pPrev = Root.pPrev;
        p->pNext = (T *)(B *)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }

    static void Remove(T *p) {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }

    void BringToFront(T *p) {
        Remove(p);
        PushFront(p);
    }

    void SendToBack(T *p) {
        Remove(p);
        PushBack(p);
    }

    // Moves all elements of src to the front, in their order.
    void PushListToFront(List<T, B> &src) {
        if (!src.IsEmpty()) {
            T *pfirst = src.GetFirst();
            T *plast = src.GetLast();
            src.Clear();
            plast->pNext = Root.pNext;
            pfirst->pPrev = (T *)(B *)&Root;
            Root.pNext->pPrev = plast;
            Root.pNext = pfirst;
        }
    }

    void PushListToBack(List<T, B> &src) {
        if (!src.IsEmpty()) {
            T *pfirst = src.GetFirst();
            T *plast = src.GetLast();
            src.Clear();
            plast->pNext = (T *)(B *)&Root;
            pfirst->pPrev = Root.pPrev;
            Root.pPrev->pNext = pfirst;
            Root.pPrev = plast;
        }
    }

    // Moves the elements of src from pfirst to the end.
    void PushFollowingListItemsToFront(List<T, B> &src, T *pfirst) {
        if (pfirst != &src.Root) {
            T *plast = src.Root.pPrev;
            src.Root.pPrev = pfirst->pPrev;
            pfirst->pPrev->pNext = (T *)(B *)&src.Root;
            PushListItemsToFront(pfirst, plast);
        }
    }

    // Moves the elements of src from the beginning to ptail.
    void PushPrecedingListItemsToFront(List<T, B> &src, T *ptail) {
        if (ptail != &src.Root) {
            T *pfirst = src.Root.pNext;
            src.Root.pNext = ptail->pNext;
            ptail->pNext->pPrev = (T *)(B *)&src.Root;
            PushListItemsToFront(pfirst, ptail);
        }
    }

    // Inserts a chain that is in no list.
    void PushListItemsToFront(T *pfirst, T *plast) {
        plast->pNext = Root.pNext;
        pfirst->pPrev = (T *)(B *)&Root;
        Root.pNext->pPrev = plast;
        Root.pNext = pfirst;
    }

    void Alloc_MoveTo(List<T, B> *pdest) {
        if (IsEmpty())
            pdest->Clear();
        else
            Root.Alloc_MoveTo(&pdest->Root);
    }

private:
    List(const List<T, B> &);
    const List<T, B> &operator=(const List<T, B> &);

    ListNode<B> Root;
};

// The same with links that Accessor finds in the element, so that one object can be in several lists.
template <class T, class Accessor>
class List2 {
public:
    typedef T ValueType;

    static void SetPrev(T *self, T *what) { Accessor::SetPrev(self, what); }
    static void SetNext(T *self, T *what) { Accessor::SetNext(self, what); }
    static const T *GetPrev(const T *self) { return Accessor::GetPrev(self); }
    static const T *GetNext(const T *self) { return Accessor::GetNext(self); }
    static T *GetPrev(T *self) { return Accessor::GetPrev(self); }
    static T *GetNext(T *self) { return Accessor::GetNext(self); }

    List2() {
        SetPrev(&Root, &Root);
        SetNext(&Root, &Root);
    }

    void Clear() {
        SetPrev(&Root, &Root);
        SetNext(&Root, &Root);
    }

    const T *GetFirst() const { return GetNext(&Root); }
    const T *GetLast() const { return GetPrev(&Root); }
    T *GetFirst() { return GetNext(&Root); }
    T *GetLast() { return GetPrev(&Root); }

    bool IsEmpty() const { return GetNext(&Root) == &Root; }
    bool IsFirst(const T *p) const { return p == GetNext(&Root); }
    bool IsLast(const T *p) const { return p == GetPrev(&Root); }
    bool IsNull(const T *p) const { return p == &Root; }

    void PushFront(T *p) {
        SetPrev(p, &Root);
        SetNext(p, GetNext(&Root));
        SetPrev(GetNext(&Root), p);
        SetNext(&Root, p);
    }

    void PushBack(T *p) {
        SetPrev(p, GetPrev(&Root));
        SetNext(p, &Root);
        SetNext(GetPrev(&Root), p);
        SetPrev(&Root, p);
    }

    static void InsertBefore(T *what, T *p) {
        SetPrev(p, GetPrev(what));
        SetNext(p, what);
        SetNext(GetPrev(what), p);
        SetPrev(what, p);
    }

    static void InsertAfter(T *what, T *p) {
        SetPrev(p, what);
        SetNext(p, GetNext(what));
        SetPrev(GetNext(what), p);
        SetNext(what, p);
    }

    static void Remove(T *p) {
        SetNext(GetPrev(p), GetNext(p));
        SetPrev(GetNext(p), GetPrev(p));
    }

    void BringToFront(T *p) {
        Remove(p);
        PushFront(p);
    }

    void SendToBack(T *p) {
        Remove(p);
        PushBack(p);
    }

    void PushListToFront(List2<T, Accessor> &lst) {
        if (!lst.IsEmpty()) {
            T *first = lst.GetFirst();
            T *last = lst.GetLast();
            lst.Clear();
            SetNext(last, GetNext(&Root));
            SetPrev(first, &Root);
            SetPrev(GetNext(&Root), last);
            SetNext(&Root, first);
        }
    }

private:
    List2(const List2<T, Accessor> &);
    const List2<T, Accessor> &operator=(const List2<T, Accessor> &);

    T Root;
};

// Gives all elements of a list back to their allocator.
template <class List, class Allocator>
void FreeListElements(List &list, Allocator &allocator) {
    typename List::ValueType *self = list.GetFirst();
    while (!list.IsNull(self)) {
        typename List::ValueType *next = list.GetNext(self);
        allocator.Free(self);
        self = next;
    }
    list.Clear();
}

}  // namespace Scaleform
