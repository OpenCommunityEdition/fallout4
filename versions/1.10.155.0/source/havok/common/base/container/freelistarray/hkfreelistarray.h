#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hktrait.h"

class hkClass;
struct hkInternalClassMember;

// The index of the next free element takes the place of the first member of an element that is not used.
template <class T>
struct hkDefaultFreeListArrayOperations {
    static void setEmpty(T &t, unsigned int next) { reinterpret_cast<unsigned int &>(t) = next; }
    static unsigned int getNext(const T &t) { return reinterpret_cast<const unsigned int &>(t); }
};

// An element whose constructor and destructor the array does not call by itself.
template <class T>
struct hkFreeListArrayElement {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkFreeListArrayElement);
    static const hkClass &staticClass();
    HK_DECLARE_POD_TYPE();
    static const hkInternalClassMember Members[];
    T m_pod;
};

// An array whose elements keep their index, with a list of the free ones. OPS has setEmpty(), getNext() and, if it can tell
// an unused element from its contents, isEmpty().
template <class T, class INDEX, int GROWTH = 8, class OPS = hkDefaultFreeListArrayOperations<T> >
struct hkFreeListArray {
    class Iterator {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Iterator);
        Iterator(const hkFreeListArray<T, INDEX, GROWTH, OPS> &fla);
        void next();
        bool isValid() const;
        INDEX getIndex() const;
        const T &getValue() const;
    protected:
        const hkFreeListArray<T, INDEX, GROWTH, OPS> &m_freeListArray;
        int m_index;
    };
    class OperationsImplementIsEmpty {
    public:
        typedef char Yes;
        typedef long No;
        typedef unsigned int (*IsEmptyPtr)(const T &);
        template <IsEmptyPtr FUNCTION> struct Check;
        template <class U> static Yes test(Check<&U::isEmpty> *);
        template <class U> static No test(...);
        enum {
            val = sizeof(test<OPS>(0)) == sizeof(Yes),
        };
    };
    typedef hkFreeListArray<T, INDEX, GROWTH, OPS> ThisType;
    typedef hkFreeListArrayElement<T> ElementAsPod;
    typedef hkTrait::TraitBool<true> CanCheckForEmpty;
    typedef hkTrait::TraitBool<false> CanNotCheckForEmpty;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkFreeListArray);
    static const hkClass &staticClass();
    hkFreeListArray();
    hkFreeListArray(hkFinishLoadedObjectFlag f) : m_elements(f) {}
    ~hkFreeListArray();
    void copy(const hkFreeListArray<T, INDEX, GROWTH, OPS> &other);
    void clear();
    void grow(int growth);
    INDEX allocate();
    INDEX allocate(const T &t);
    void release(INDEX index);
    void compact();
    void swapStorage(hkArray<T, hkContainerHeapAllocator> &storage);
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
    void _clear(CanNotCheckForEmpty);
    void _clear(CanCheckForEmpty);
    unsigned int _isAllocated(INDEX index, CanNotCheckForEmpty notUsed) const;
    unsigned int _isAllocated(INDEX index, CanCheckForEmpty notUsed) const;
public:
    static const hkInternalClassMember Members[];
protected:
    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

#include "havok/common/base/container/freelistarray/hkfreelistarray.inl"
