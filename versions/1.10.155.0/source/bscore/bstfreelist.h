#pragma once

template <class T, int U> class BSTStaticFreeList;
template <class T> class BSTFreeList;
template <class T> struct BSTFreeListElem;

template <class T>
struct BSTFreeListElem {
    // TODO typedef DEPENDENT RawT
private:
    BSTFreeListElem(const BSTFreeListElem<T> &);
public:
    BSTFreeListElem();
    ~BSTFreeListElem();
    const T & Elem() const;
    T & Elem();
    void ConstructElem();
    void DestructElem();
private:
    const BSTFreeListElem<T> & operator=(const BSTFreeListElem<T> &);
    // TODO RawElem: its type differs between instantiations, such as unsigned char[8]
public:
    BSTFreeListElem<T> * pNext;
};

template <class T>
class BSTFreeList {
public:
    typedef BSTFreeListElem<T> ElemType;
    virtual ~BSTFreeList();
private:
    BSTFreeList(const BSTFreeList<T> &);
public:
    BSTFreeList(unsigned int, BSTFreeListElem<T> *);
    BSTFreeList();
    bool Allocate(BSTFreeListElem<T> *& apResult);
    void Deallocate(BSTFreeListElem<T> *& apElem);
protected:
    void Init(unsigned int auiNumElem, BSTFreeListElem<T> * apElem);
private:
    bool DoAllocate(BSTFreeListElem<T> *& apResult);
    void DoDeallocate(BSTFreeListElem<T> *& apElem);
    const BSTFreeList<T> & operator=(const BSTFreeList<T> &);
    unsigned int uiLock;
    BSTFreeListElem<T> * pFree;
};

template <class T, int U>
class BSTStaticFreeList : public BSTFreeList<T> {
    BSTStaticFreeList(const BSTStaticFreeList<T, U> &);
public:
    BSTStaticFreeList();
    virtual ~BSTStaticFreeList();
private:
    const BSTStaticFreeList<T, U> & operator=(const BSTStaticFreeList<T, U> &);
    BSTFreeListElem<T> Elems[U];
};
