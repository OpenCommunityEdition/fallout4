#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstscattertable.h"

template <class Key, class Value, class Map>
struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef Map MapType;
};

// The interface of the maps. How they keep their entries is the business of MapType: a scatter table or a b-tree.
template <class MapTraits>
class BSTHashMapBase : public MapTraits, private MapTraits::MapType {
public:
    typedef typename MapTraits::KeyType KT;
    typedef typename MapTraits::ValueType VT;
    typedef typename MapTraits::MapType MapType;
    typedef typename MapTraits::MapType::Iterator Iterator;
    typedef typename MapTraits::MapType::ConstIterator ConstIterator;

    BSTHashMapBase() {}
    BSTHashMapBase(unsigned int auiBaseSize) : MapType(auiBaseSize) {}
    BSTHashMapBase(const BSTHashMapBase &arSource) : MapType(arSource.QSize()) { arSource.ForEach(CopyKV<MapTraits>(this)); }
    ~BSTHashMapBase() {}

    void Reserve(unsigned int auiExpectedTotalEntries) { MapType::ReserveImpl(auiExpectedTotalEntries); }

private:
    const BSTHashMapBase &operator=(const BSTHashMapBase &);

public:
    bool SetAt(const KT &aKey, const VT &aValue) { return MapType::SetAtImpl(aKey, aValue); }
    bool SetAt(const KT &aKey, const VT &aValue, VT &arPreviousValue) { return MapType::SetAtImpl(aKey, aValue, arPreviousValue); }
    bool SetAtIfNotPresent(const KT &aKey, const VT &aValue) { return MapType::SetAtIfNotPresentImpl(aKey, aValue); }
    bool SetAtIfNotPresent(const KT &aKey, const VT &aValue, VT &arPreviousValue) {
        return MapType::SetAtIfNotPresentImpl(aKey, aValue, arPreviousValue);
    }

    bool GetAt(const KT &aKey, VT &aValue) const { return MapType::GetAtImpl(aKey, aValue); }
    bool QContainsKey(const KT &aKey) const { return MapType::QContainsKeyImpl(aKey); }
    bool RemoveAt(const KT &aKey, VT &aValue) { return MapType::RemoveAtImpl(aKey, aValue); }
    bool Remove(const KT &aKey) { return MapType::RemoveImpl(aKey); }

    template <class Functor>
    bool ConditionalRemoveAt(const KT &aKey, Functor &arFunctor) {
        return MapType::ConditionalRemoveAtImpl(aKey, arFunctor);
    }

    // The functor tells in its last argument, or returns, whether an entry goes.
    template <class Functor>
    void ConditionalRemove(const Functor &aFunctor) {
        MapType::ConditionalRemoveImpl(aFunctor);
    }

    template <class Functor>
    void ConditionalRemove(Functor &aFunctor) {
        MapType::ConditionalRemoveImpl(aFunctor);
    }

    void Clear(bool abFreeMemory = MapType::bFreeMemoryOnClearC) { MapType::ClearImpl(abFreeMemory); }

    template <class Functor>
    void ClearEach(const Functor &aFunctor, bool abFreeMemory = MapType::bFreeMemoryOnClearC) {
        MapType::ClearEachImpl(aFunctor, abFreeMemory);
    }

    template <class Functor>
    void ClearEach(Functor &aFunctor, bool abFreeMemory = MapType::bFreeMemoryOnClearC) {
        MapType::ClearEachImpl(aFunctor, abFreeMemory);
    }

    template <class TargetTraits>
    void CopyTo(BSTHashMapBase<TargetTraits> &arTarget) const {
        if (static_cast<const void *>(this) != &arTarget) {
            arTarget.Clear(false);
            ForEach(CopyKV<TargetTraits>(&arTarget));
        }
    }

    unsigned int QSize() const { return MapType::QSizeImpl(); }
    unsigned int QAllocSize() const { return MapType::QAllocSizeImpl(); }

    template <class Functor>
    void ForEach(const Functor &aFunctor) const {
        MapType::ForEachImpl(aFunctor);
    }

    template <class Functor>
    void ForEach(Functor &aFunctor) const {
        MapType::ForEachImpl(aFunctor);
    }

    Iterator Begin() { return MapType::BeginImpl(); }
    Iterator begin() { return MapType::BeginImpl(); }
    ConstIterator Begin() const { return MapType::BeginImpl(); }
    ConstIterator begin() const { return MapType::BeginImpl(); }
    Iterator End() { return MapType::EndImpl(); }
    Iterator end() { return MapType::EndImpl(); }
    ConstIterator End() const { return MapType::EndImpl(); }
    ConstIterator end() const { return MapType::EndImpl(); }
    Iterator Find(const KT &aKey) { return MapType::FindImpl(aKey); }
    ConstIterator Find(const KT &aKey) const { return MapType::FindImpl(aKey); }

    void GetAt(const ConstIterator &aWhere, KT &aKey, VT &aValue) const { MapType::GetAtImpl(aWhere, aKey, aValue); }
    void GetValue(const ConstIterator &aWhere, VT &aValue) const { MapType::GetValueImpl(aWhere, aValue); }
    void GetKey(const ConstIterator &aWhere, KT &aKey) const { MapType::GetKeyImpl(aWhere, aKey); }
    void SetValue(const Iterator &aWhere, const VT &aValue) { MapType::SetValueImpl(aWhere, aValue); }
    Iterator RemoveAt(const Iterator &aWhere) { return MapType::RemoveAtImpl(aWhere); }

    void Swap(BSTHashMapBase &arOther) { MapType::SwapImpl(*static_cast<MapType *>(&arOther)); }

    template <class TargetTraits>
    struct CopyKV {
        typedef BSTHashMapBase<TargetTraits> TargetType;

        CopyKV(TargetType *apTarget) : pTarget(apTarget) {}

        BSContainer::ForEachResult operator()(const KT &aKey, const VT &aValue) const {
            pTarget->SetAt(aKey, aValue);
            return BSContainer::Continue;
        }

    private:
        CopyKV();
        const CopyKV &operator=(const CopyKV &);

        TargetType *pTarget;
    };
};

template <class Key, class Value, template <class, class> class Map = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Map<Key, Value> > > {
public:
    typedef BSTHashMapBase<BSTHashMapTraits<Key, Value, Map<Key, Value> > > BaseType;

    BSTHashMap() {}
    BSTHashMap(unsigned int auiBaseSize) : BaseType(auiBaseSize) {}
    BSTHashMap(const BSTHashMap &arSource) : BaseType(arSource) {}
    ~BSTHashMap() {}

private:
    const BSTHashMap &operator=(const BSTHashMap &);
};
