#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, int V, class W> struct hkFreeListArray;
template <class T> struct hkFreeListArrayElement;
namespace hkTrait { template <int T> struct TraitBool; }

template <class T>
struct hkFreeListArrayElement {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkInternalClassMember Members[0];
    T m_pod;
};

template <class T, class U, int V, class W>
struct hkFreeListArray {
    class Iterator {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Iterator(const hkFreeListArray<T, U, 8, W> & fla);
        void next();
        bool isValid() const;
        U getIndex() const;
        const T & getValue() const;
    protected:
        const hkFreeListArray<T, U, 8, W> & m_freeListArray;
        int m_index;
    };
    class OperationsImplementIsEmpty {
    public:
        typedef char Yes;
        typedef long No;
        typedef unsigned int (*IsEmptyPtr)(const T &);
    };
    typedef hkFreeListArray<T, U, V, W> ThisType;
    typedef hkFreeListArrayElement<T> ElementAsPod;
    typedef hkTrait::TraitBool<1> CanCheckForEmpty;
    typedef hkTrait::TraitBool<0> CanNotCheckForEmpty;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkFreeListArray();
    hkFreeListArray(hkFinishLoadedObjectFlag);
    ~hkFreeListArray();
    void clear();
    void copy(const hkFreeListArray<T, U, V, W> &);
    U allocate(const T &);
    U allocate();
    void release(U);
    void grow(int);
    void compact();
    void swapStorage(hkArray<T, hkContainerHeapAllocator> &);
    const T & operator[](U index) const;
    T & operator[](U index);
    unsigned int isAllocated(U index) const;
    unsigned int isFull() const;
    int getCapacity() const;
    const T * getBuffer() const;
    U getMaxIndex() const;
    const T & getAtWithCache(U index) const;
    const hkArray<T, hkContainerHeapAllocator> & getStorage() const;
private:
    void _clear(hkTrait::TraitBool<0>);
    void _clear(hkTrait::TraitBool<1>);
    unsigned int _isAllocated(U index, hkTrait::TraitBool<0> notUsed) const;
    unsigned int _isAllocated(U index, hkTrait::TraitBool<1> notUsed) const;
public:
    static const hkInternalClassMember Members[0];
protected:
    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};
