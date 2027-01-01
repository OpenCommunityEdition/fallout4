#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/traits/hktraitispod.h"
#include "havok/common/base/container/array/hkarrayutil.h"

struct hkContainerDebugAllocator;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

// The array without its allocator, which the functions that need one are given. It does not free its memory itself.
template <class T>
class hkArrayBase {
public:
    typedef hkArrayBase<T> ThisType;
    typedef T *iterator;
    typedef const T *const_iterator;
    enum {
        CAPACITY_MASK = 0x3fffffff,
        LOCKED_FLAG = 0x40000000,
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkArrayBase);
    hkArrayBase(hkFinishLoadedObjectFlag) {}
protected:
    hkArrayBase(const hkArrayBase<T> &);
public:
    hkArrayBase(T *ptr, int size, int capacity);
    hkArrayBase();
protected:
    hkArrayBase<T> &operator=(const hkArrayBase<T> &);
public:
    ~hkArrayBase();
    const T &operator[](int i) const;
    T &operator[](int i);
    const T &back() const;
    T &back();
    int getSize() const;
    int getCapacity() const;
    hkBool isEmpty() const;
    void clear();
    void _clearAndDeallocate(hkMemoryAllocator &alloc);
    void _optimizeCapacity(hkMemoryAllocator &alloc, int numFreeElemsLeft, unsigned int shrinkExact);
    void removeAt(int index);
    void removeAtAndCopy(int index, int numToRemove);
    void removeAtAndCopy(int index);
    int indexOf(const T &t, int startIdx = 0, int endIdx = -1) const;
    int lastIndexOf(const T &t) const;
    void popBack(int numToRemove = 1);
    void _pushBack(hkMemoryAllocator &alloc, const T &t);
    void pushBackUnchecked(const T &t);
    hkResult _reserve(hkMemoryAllocator &alloc, int n);
    hkResult _reserveExactly(hkMemoryAllocator &alloc, int n);
    void _setSize(hkMemoryAllocator &alloc, int n, const T &fill);
    void _setSize(hkMemoryAllocator &alloc, int n);
    hkResult _trySetSize(hkMemoryAllocator &alloc, int n);
    void setSizeUnchecked(int n);
    T &_expandOne(hkMemoryAllocator &alloc);
    T *_expandBy(hkMemoryAllocator &alloc, int n);
    T *expandByUnchecked(int n);
    T *_expandAt(hkMemoryAllocator &alloc, int index, int n);
    void _insertAt(hkMemoryAllocator &alloc, int index, const T &t);
    void _insertAt(hkMemoryAllocator &alloc, int index, const T *a, int numtoinsert);
    void _append(hkMemoryAllocator &alloc, const T *a, int numtoinsert);
    void _spliceInto(hkMemoryAllocator &alloc, int index, int numtodel, const T *a, int numtoinsert);
    void removeAllAndCopy(const T &t);
    hkBool tryPushBack(const T &t);
    const T *begin() const;
    T *begin();
    const T *end() const;
    T *end();
    static void copy(T *dst, const T *src, int n);
    void setDataAutoFree(T *ptr, int size, int capacity);
    void setDataUserFree(T *ptr, int size, int capacity);
    void _setDataUnchecked(T *ptr, int size, int capacityAndFlags);
    int getCapacityAndFlags() const;
protected:
    void _setData(T *ptr, int size, int capacityAndFlags, hkTrait::TraitBool<true>);
    hkArrayBase<T> &copyFromArray(hkMemoryAllocator &alloc, const hkArrayBase<T> &a, hkTrait::TraitBool<false>);
    hkArrayBase<T> &copyFromArray(hkMemoryAllocator &alloc, const hkArrayBase<T> &a, hkTrait::TraitBool<true>);
    T *m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    typedef Allocator AllocatorType;
    typedef hkArray<T, hkContainerTempAllocator> Temp;
    typedef hkArray<T, hkContainerDebugAllocator> Debug;
    typedef hkArray<T, hkContainerHeapAllocator> Heap;
protected:
    hkArray(const hkArray<T, Allocator> &a);
public:
    hkArray(hkFinishLoadedObjectFlag f) : hkArrayBase<T>(f) {}
    hkArray(T *buffer, int size, int capacity) : hkArrayBase<T>(buffer, size, capacity) {}
    hkArray(int n, const T &t);
    hkArray(int n);
    hkArray() {}
    ~hkArray();
    hkArray<T, Allocator> &operator=(const hkArray<T, Allocator> &a);
    hkArray<T, Allocator> &operator=(const hkArrayBase<T> &a);
    void swap(hkArray<T, Allocator> &a);
    __forceinline void clearAndDeallocate() { this->_clearAndDeallocate(Allocator().get(this)); }
    __forceinline void optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact = 0) {
        this->_optimizeCapacity(Allocator().get(this), numFreeElemsLeft, shrinkExact);
    }
    __forceinline void pushBack(const T &e) { this->_pushBack(Allocator().get(this), e); }
    __forceinline hkResult reserve(int size) { return this->_reserve(Allocator().get(this), size); }
    __forceinline hkResult reserveExactly(int size) { return this->_reserveExactly(Allocator().get(this), size); }
    __forceinline void setSize(int size) { this->_setSize(Allocator().get(this), size); }
    __forceinline void setSize(int size, const T &fill) { this->_setSize(Allocator().get(this), size, fill); }
    __forceinline hkResult trySetSize(int size) { return this->_trySetSize(Allocator().get(this), size); }
    __forceinline T &expandOne() { return this->_expandOne(Allocator().get(this)); }
    __forceinline T *expandBy(int n) { return this->_expandBy(Allocator().get(this), n); }
    __forceinline T *expandAt(int index, int n) { return this->_expandAt(Allocator().get(this), index, n); }
    void insertAt(int index, const T &t) { this->_insertAt(Allocator().get(this), index, t); }
    void insertAt(int index, const T *a, int numElems) { this->_insertAt(Allocator().get(this), index, a, numElems); }
    void append(const T *a, int numElems) { this->_append(Allocator().get(this), a, numElems); }

    template <class U>
    void append(const hkArrayBase<U> &a) {
        append(a.begin(), a.getSize());
    }

    void spliceInto(int index, int numToDelete, const T *a, int numToInsert) {
        this->_spliceInto(Allocator().get(this), index, numToDelete, a, numToInsert);
    }
};

// An array with room for N elements in itself: it allocates when it grows beyond them.
template <class T, int N, class Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    typedef hkInplaceArray<T, N, Allocator> mytype;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkInplaceArray);
    hkInplaceArray(hkFinishLoadedObjectFlag flag);
    hkInplaceArray(const hkInplaceArray<T, N, Allocator> &a);
    hkInplaceArray(int size = 0);
    ~hkInplaceArray() {}
    hkArray<T, Allocator> &operator=(const hkInplaceArray<T, N, Allocator> &a);
    hkArray<T, Allocator> &operator=(const hkArrayBase<T> &a);
    void optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact = 0);
    hkBool wasReallocated() const;
    int stillInplaceUsingMask() const;
    T m_storage[N];
};

template <class T, int N, class Allocator = hkContainerHeapAllocator>
class hkInplaceArrayAligned16 : public hkArray<T, Allocator> {
public:
    typedef hkInplaceArray<T, N, Allocator> mytype;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkInplaceArrayAligned16);
    hkInplaceArrayAligned16(hkFinishLoadedObjectFlag flag);
    hkInplaceArrayAligned16(int size = 0);
    ~hkInplaceArrayAligned16() {}
    hkArray<T, Allocator> &operator=(const hkInplaceArrayAligned16<T, N, Allocator> &a);
    hkArray<T, Allocator> &operator=(const hkArrayBase<T> &a);
    hkBool wasReallocated() const;
    int stillInplaceUsingMask() const;
    const T &getStorage(int i) const;
    T &getStorage(int i);
    int m_padding;
    __declspec(align(16)) unsigned char m_storage[N * sizeof(T)];
};

#include "havok/common/base/container/array/hkarray.inl"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
