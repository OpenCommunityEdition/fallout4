#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hktrait.h"

// A map with several values for a key: they are a list in one array, whose unused elements are a list as well.
template <class KEY, class VAL, class MAP = hkPointerMap<KEY, int> >
class hkSerializeMultiMap {
public:
    struct Value {
        HK_DECLARE_POD_TYPE();
        Value() : next(-1) {}
        Value(const VAL &v, int n) : value(v), next(n) {}
    private:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Value);
    public:
        VAL value;
        int next;
    };
protected:
    int getFreeIndex();
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSerializeMultiMap);
    hkSerializeMultiMap() : m_freeChainStart(-1) {}
    int getFirstIndex(KEY key) const;
    const VAL &getValue(int index) const { return m_valueChain[index].value; }
    int getNextIndex(int index) const { return m_valueChain[index].next; }
    unsigned int insert(KEY key, const VAL &value);
    int addPendingValue(const VAL &value, int oldIndex);
    void realizePendingKey(KEY key, int index);
    int getNumKeys() const { return m_indexMap.getSize(); }
    void clear();
    int removeByIndex(KEY key, int index);
    void removeByValue(KEY key, const VAL &value);
    void removeKey(KEY key);
    void changeKey(KEY oldKey, KEY newKey);
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    MAP m_indexMap;
    int m_freeChainStart;
};

#include "havok/common/serialize/util/hkserializemultimap.inl"
