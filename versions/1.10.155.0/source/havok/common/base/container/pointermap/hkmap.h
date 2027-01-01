#pragma once

class Dummy;
class hkBool;
class hkMemoryAllocator;
struct hkContainerDebugAllocator;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkResult;
template <class T, class U, class V, class W> class hkMap;

template <class T>
struct hkMapOperations {
    // TODO hash: unsigned int hash(DEPENDENT, unsigned int)
    static void invalidate(T &);
    // TODO isValid: unsigned int isValid(DEPENDENT)
    // TODO equal: unsigned int equal(DEPENDENT, DEPENDENT)
};

template <class T, class U, class V>
class hkMapBase {
public:
    class MustEndWithSemiColon {
    };
    enum InternalInitializer {
        UNINITIALIZED,
    };
    struct Pair {
        T key;
        U val;
    };
    typedef Dummy * Iterator;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
protected:
    hkMapBase(typename hkMapBase<T, U, V>::InternalInitializer);
public:
    hkMapBase(void *, int);
    hkMapBase();
    ~hkMapBase();
    Dummy * getIterator() const;
    T getKey(Dummy * it) const;
    U getValue(Dummy * it) const;
    void setValue(Dummy *, U);
    Dummy * getNext(Dummy * it) const;
    hkBool isValid(Dummy * it) const;
    unsigned int insert(hkMemoryAllocator &, T, U);
    unsigned int tryInsert(hkMemoryAllocator &, T, U, hkResult &);
    Dummy * findKey(T) const;
    Dummy * findOrInsertKey(hkMemoryAllocator &, T, U);
    hkBool hasKey(T key) const;
    U getWithDefault(T, U) const;
    hkResult get(T, U *) const;
    hkResult remove(T);
    void remove(Dummy *);
    int getSize() const;
    int getCapacity() const;
    int getMemSize() const;
    void * getMemStart() const;
    hkBool isOk() const;
    void clear();
    void clearAndDeallocate(hkMemoryAllocator &);
    void reserve(hkMemoryAllocator &, int);
    hkBool wasReallocated() const;
    void setOwnedData(void *, int, int);
    static int getSizeInBytesFor(int);
    void init(void *, int);
protected:
    hkResult resizeTable(hkMemoryAllocator &, int);
    static unsigned int isPower2(unsigned int);
    typename hkMapBase<T, U, V>::Pair * m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class T, class U, class V, class W>
class hkMap : public hkMapBase<T, U, V> {
public:
    enum InternalInitializer {
        UNINITIALIZED,
    };
    class MustEndWithSemiColon {
    };
    typedef hkMap<T, U, V, hkContainerTempAllocator> Temp;
    typedef hkMap<T, U, V, hkContainerDebugAllocator> Debug;
    typedef hkMap<T, U, V, hkContainerHeapAllocator> Heap;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMap(typename hkMap<T, U, V, W>::InternalInitializer nelem);
    hkMap(void *, int);
    hkMap(int nelem);
    ~hkMap();
    unsigned int insert(T key, U val);
    unsigned int tryInsert(T, U, hkResult &);
    Dummy * findOrInsertKey(T, U);
    void swap(hkMap<T, U, V, W> &);
    void reserve(int numElements);
};
