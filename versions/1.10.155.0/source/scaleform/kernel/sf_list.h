#pragma once

namespace Scaleform { template <class T, class U> class List2; template <class T, class U> class List; template <class T> struct ListNode; }

namespace Scaleform {

template <class T>
struct ListNode {
    void RemoveNode();
    void ReplaceNodeWith(T *);
    void InsertNodeAfter(T *);
    void InsertNodeBefore(T *);
    void Alloc_MoveTo(Scaleform::ListNode<T> *);
    union {
        T * pPrev;
        void * pVoidPrev;
    };
    union {
        T * pNext;
        void * pVoidNext;
    };
};

template <class T, class U>
class List {
public:
    typedef T ValueType;
private:
    List(const Scaleform::List<T, T> &);
public:
    List();
    void Clear();
    T * GetFirst();
    const T * GetFirst() const;
    T * GetLast();
    const T * GetLast() const;
    bool IsEmpty() const;
    bool IsFirst(const T *) const;
    bool IsLast(const T *) const;
    bool IsNull(const T *) const;
    static T * GetPrev(T *);
    static const T * GetPrev(const T *);
    static T * GetNext(T *);
    static const T * GetNext(const T *);
    void PushFront(T *);
    void PushBack(T *);
    static void Remove(T *);
    void BringToFront(T *);
    void SendToBack(T *);
    void PushListToFront(Scaleform::List<T, T> &);
    void PushListToBack(Scaleform::List<T, T> &);
    void PushFollowingListItemsToFront(Scaleform::List<T, T> &, T *);
    void PushPrecedingListItemsToFront(Scaleform::List<T, T> &, T *);
    void PushListItemsToFront(T *, T *);
    void Alloc_MoveTo(Scaleform::List<T, T> *);
    // TODO operator=: its parameters differ between instantiations
private:
    Scaleform::ListNode<U> Root;
};

template <class T, class U>
class List2 {
public:
    typedef T ValueType;
    static void SetPrev(T *, T *);
    static void SetNext(T *, T *);
    static T * GetPrev(T *);
    static const T * GetPrev(const T *);
    static T * GetNext(T *);
    static const T * GetNext(const T *);
private:
    List2(const Scaleform::List2<T, U> &);
public:
    List2();
    void Clear();
    T * GetFirst();
    const T * GetFirst() const;
    T * GetLast();
    const T * GetLast() const;
    bool IsEmpty() const;
    bool IsFirst(const T *) const;
    bool IsLast(const T *) const;
    bool IsNull(const T *) const;
    void PushFront(T *);
    void PushBack(T *);
    void InsertBefore(T *, T *);
    void InsertAfter(T *, T *);
    static void Remove(T *);
    void BringToFront(T *);
    void SendToBack(T *);
    void PushListToFront(Scaleform::List2<T, U> &);
private:
    const Scaleform::List2<T, U> & operator=(const Scaleform::List2<T, U> &);
    T Root;
};

}  // namespace Scaleform
