#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class INDEX, int GROWTH, class OPS> struct hkFreeListArray;
template <class T> struct hkFreeListArrayElement;

template <class T>
struct hkDefaultFreeListArrayOperations {
    static void setEmpty(T &, unsigned int);
    static unsigned int getNext(const T &);
};

template <class T>
struct hkFreeListArrayElement {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkFreeListArrayElement);
    static const hkClass &staticClass();
    HK_DECLARE_POD_TYPE();
    static const hkInternalClassMember Members[];
    T m_pod;
};

template <class T, class INDEX, int GROWTH, class OPS>
struct hkFreeListArray {
    class Iterator {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Iterator);
        Iterator(const hkFreeListArray<T, INDEX, 8, OPS> &fla);
        void next();
        bool isValid() const;
        INDEX getIndex() const;
        const T &getValue() const;
    protected:
        const hkFreeListArray<T, INDEX, 8, OPS> &m_freeListArray;
        int m_index;
    };
    class OperationsImplementIsEmpty {
    public:
        typedef char Yes;
        typedef long No;
        typedef unsigned int (*IsEmptyPtr)(const T &);
    };
    typedef hkFreeListArray<T, INDEX, GROWTH, OPS> ThisType;
    typedef hkFreeListArrayElement<T> ElementAsPod;
    typedef hkTrait::TraitBool<true> CanCheckForEmpty;
    typedef hkTrait::TraitBool<false> CanNotCheckForEmpty;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkFreeListArray);
    static const hkClass &staticClass();
    hkFreeListArray();
    hkFreeListArray(hkFinishLoadedObjectFlag);
    ~hkFreeListArray();
    void clear();
    void copy(const hkFreeListArray<T, INDEX, GROWTH, OPS> &);
    INDEX allocate(const T &);
    INDEX allocate();
    void release(INDEX);
    void grow(int);
    void compact();
    void swapStorage(hkArray<T, hkContainerHeapAllocator> &);
    const T &operator[](INDEX index) const;
    T &operator[](INDEX index);
    unsigned int isAllocated(INDEX index) const;
    unsigned int isFull() const;
    int getCapacity() const;
    const T *getBuffer() const;
    INDEX getMaxIndex() const;
    const T &getAtWithCache(INDEX index) const;
    const hkArray<T, hkContainerHeapAllocator> &getStorage() const;
private:
    void _clear(hkTrait::TraitBool<false>);
    void _clear(hkTrait::TraitBool<true>);
    unsigned int _isAllocated(INDEX index, hkTrait::TraitBool<false> notUsed) const;
    unsigned int _isAllocated(INDEX index, hkTrait::TraitBool<true> notUsed) const;
public:
    static const hkInternalClassMember Members[];
protected:
    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};
