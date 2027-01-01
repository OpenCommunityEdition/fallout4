#pragma once

class Dummy;
class hkBool;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U, class V, class W> class hkMultiMap;

struct hkMultiMapIntegralOperations {
    static unsigned int hash(unsigned __int64, unsigned int);
    static void invalidate(unsigned __int64 &);
    static unsigned int isValid(unsigned __int64);
    static unsigned int equal(unsigned __int64, unsigned __int64);
};

template <class T, class U, class V, class W>
class hkMultiMap {
public:
    class MustEndWithSemiColon {
    };
    struct Pair {
        T key;
        T val;
    };
    typedef hkMultiMap<T, T, V, hkContainerHeapAllocator> ThisType;
    typedef Dummy * Iterator;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMultiMap(void *, int);
    hkMultiMap(int);
    hkMultiMap();
    ~hkMultiMap();
    int findNumEntries(T, T) const;
    int findNumEntries(T) const;
    int removeAll(T);
    Dummy * getIterator() const;
    T getKey(Dummy *) const;
    T getValue(Dummy * it) const;
    void setValue(Dummy *, T);
    Dummy * getNext(Dummy * it, T key) const;
    Dummy * getNext(Dummy *) const;
    hkBool isValid(Dummy * it) const;
    void insert(T key, T val);
    hkResult tryInsert(T, T);
    Dummy * findKey(T key) const;
    Dummy * findKeyWithValue(T key, T val) const;
    Dummy * findOrInsertKey(T, T);
    hkBool hasKey(T) const;
    T getWithDefault(T, T) const;
    hkResult get(T, T *) const;
    hkResult remove(T key, T val);
    hkResult remove(T it);
    void remove(Dummy * it);
    int getSize() const;
    int getCapacity() const;
    int getMemSize() const;
    void * getMemStart() const;
    hkBool isOk() const;
    void clear();
    void swap(hkMultiMap<T, T, V, hkContainerHeapAllocator> &);
    void reserve(int);
    hkBool wasReallocated() const;
    static int getSizeInBytesFor(int);
protected:
    hkResult resizeTable(int newcap);
    static bool isPower2(unsigned int);
    typename hkMultiMap<T, T, V, hkContainerHeapAllocator>::Pair * m_elem;
    int m_numElems;
    int m_hashMod;
};
