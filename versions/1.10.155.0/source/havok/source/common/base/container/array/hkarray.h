#pragma once

class hkBool;
class hkFinishLoadedObjectFlag;
class hkMemoryAllocator;
struct hkContainerDebugAllocator;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkResult;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;
namespace hkTrait { template <int T> struct TraitBool; }

template <class T>
class hkArrayBase {
public:
    typedef hkArrayBase<T> ThisType;
    typedef T * iterator;
    typedef const T * const_iterator;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkArrayBase(hkFinishLoadedObjectFlag f);
protected:
    hkArrayBase(const hkArrayBase<T> & f);
public:
    hkArrayBase(T * ptr, int size, int capacity);
    hkArrayBase();
protected:
    hkArrayBase<T> & operator=(const hkArrayBase<T> &);
public:
    ~hkArrayBase();
    const T & operator[](int i) const;
    T & operator[](int i);
    const T & back() const;
    T & back();
    int getSize() const;
    int getCapacity() const;
    hkBool isEmpty() const;
    void clear();
    void _clearAndDeallocate(hkMemoryAllocator & alloc);
    void _optimizeCapacity(hkMemoryAllocator & alloc, int numFreeElemsLeft, unsigned int shrinkExact);
    void removeAt(int index);
    void removeAtAndCopy(int, int);
    void removeAtAndCopy(int);
    int indexOf(const T & t, int startIdx, int endIdx) const;
    int lastIndexOf(const T &) const;
    void popBack(int numToRemove);
    void _pushBack(hkMemoryAllocator & alloc, const T & t);
    void pushBackUnchecked(const T & t);
    hkResult _reserve(hkMemoryAllocator & alloc, int n);
    hkResult _reserveExactly(hkMemoryAllocator & alloc, int n);
    void _setSize(hkMemoryAllocator & alloc, int n, const T & fill);
    void _setSize(hkMemoryAllocator & alloc, int n);
    hkResult _trySetSize(hkMemoryAllocator & alloc, int n);
    void setSizeUnchecked(int);
    T & _expandOne(hkMemoryAllocator & alloc);
    T * _expandBy(hkMemoryAllocator & alloc, int n);
    T * expandByUnchecked(int n);
    T * _expandAt(hkMemoryAllocator &, int, int);
    void _insertAt(hkMemoryAllocator &, int, const T &);
    void _insertAt(hkMemoryAllocator &, int, const T *, int);
    void _append(hkMemoryAllocator & alloc, const T * a, int numtoinsert);
    void _spliceInto(hkMemoryAllocator &, int, int, const T *, int);
    void removeAllAndCopy(const T &);
    hkBool tryPushBack(const T &);
    const T * begin() const;
    T * begin();
    const T * end() const;
    T * end();
    static void copy(T * dst, const T * src, int n);
    void setDataAutoFree(T *, int, int);
    void setDataUserFree(T *, int, int);
    void _setDataUnchecked(T * ptr, int size, int capacityAndFlags);
    int getCapacityAndFlags() const;
protected:
    void _setData(T *, int, int, hkTrait::TraitBool<1>);
    hkArrayBase<T> & copyFromArray(hkMemoryAllocator &, const hkArrayBase<T> &, hkTrait::TraitBool<0>);
    hkArrayBase<T> & copyFromArray(hkMemoryAllocator &, const hkArrayBase<T> &, hkTrait::TraitBool<1>);
    T * m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class U>
class hkArray : public hkArrayBase<T> {
public:
    typedef hkContainerHeapAllocator AllocatorType;
    typedef hkArray<T, hkContainerTempAllocator> Temp;
    typedef hkArray<T, hkContainerDebugAllocator> Debug;
    typedef hkArray<T, hkContainerHeapAllocator> Heap;
protected:
    hkArray(const hkArray<T, hkContainerHeapAllocator> & f);
public:
    hkArray(hkFinishLoadedObjectFlag f);
    hkArray(T * buffer, int size, int capacity);
    hkArray(int n, const T & t);
    hkArray(int f);
    hkArray();
    ~hkArray();
    hkArray<T, hkContainerHeapAllocator> & operator=(const hkArray<T, hkContainerHeapAllocator> & a);
    hkArray<T, hkContainerHeapAllocator> & operator=(const hkArrayBase<T> & a);
    void swap(hkArray<T, hkContainerHeapAllocator> & a);
    void clearAndDeallocate();
    void optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact);
    void pushBack(const T & e);
    hkResult reserve(int size);
    hkResult reserveExactly(int size);
    void setSize(int size, const T & fill);
    void setSize(int size);
    hkResult trySetSize(int size);
    T & expandOne();
    T * expandBy(int n);
    T * expandAt(int, int);
    void insertAt(int, const T *, int);
    void insertAt(int, const T &);
    void append(const T * a, int numElems);
    void spliceInto(int, int, const T *, int);
};
