#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkDataClassDict;
class hkDataObjectDict;
struct hkContainerHeapAllocator;
template <class KEY, class VAL, class Allocator> class hkPointerMap;

template <class T, class U, class V>
class hkSerializeMultiMap {
public:
    struct Value {
        HK_DECLARE_POD_TYPE();
        Value(const U &, int);
        Value();
    private:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Value);
    public:
        U value;
        int next;
    };
protected:
    int getFreeIndex();
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSerializeMultiMap);
    hkSerializeMultiMap();
    int getFirstIndex(T) const;
    const U &getValue(int) const;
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
    hkArray<hkSerializeMultiMap<hkDataClassDict *, hkDataObjectDict *, hkPointerMap<hkDataClassDict *, int, hkContainerHeapAllocator> >::Value, hkContainerHeapAllocator> m_valueChain;
    V m_indexMap;
    int m_freeChainStart;
};
