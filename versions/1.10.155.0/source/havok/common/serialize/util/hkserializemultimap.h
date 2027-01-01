#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

struct hkContainerHeapAllocator;

template <class T, class U, class V>
class hkSerializeMultiMap {
public:
    struct Value {
        // TODO operator==: char operator==(const hkTrait::TraitBool<DEPENDENT> &)
        Value(const U &, int);
        Value();
    private:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    public:
        U value;
        int next;
    };
protected:
    int getFreeIndex();
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSerializeMultiMap();
    int getFirstIndex(T) const;
    const U & getValue(int) const;
    int getNextIndex(int) const;
    unsigned int insert(T, const U &);
    int addPendingValue(const U &, int);
    void realizePendingKey(T, int);
    int getNumKeys() const;
    void clear();
    int removeByIndex(T, int);
    void removeByValue(T, const U &);
    void removeKey(T);
    void changeKey(T, T);
    hkArray<typename hkSerializeMultiMap<T, U, V>::Value, hkContainerHeapAllocator> m_valueChain;
    V m_indexMap;
    int m_freeChainStart;
};
