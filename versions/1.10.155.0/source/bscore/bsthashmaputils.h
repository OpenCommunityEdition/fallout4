#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsthashmap.h"

namespace BSContainer {

template <class Key, class Value>
class HashMapDeleter {
public:
    ForEachResult operator()(const Key &, Value apValue) {
        delete apValue;
        return Continue;
    }
};

// Clears a map that owns the objects its values point to.
template <class Traits>
void ClearHashMap(BSTHashMapBase<Traits> &arMap, bool abFreeMemory = true) {
    HashMapDeleter<typename Traits::KeyType, typename Traits::ValueType> Deleter;
    arMap.ClearEach(Deleter, abFreeMemory);
}

template <class Key, class Value, class Functor>
class ForEachValueFunctor {
public:
    ForEachValueFunctor(Functor &arFunctor) : rFunctor(arFunctor) {}
    ForEachValueFunctor(const ForEachValueFunctor &arFunctor) : rFunctor(arFunctor.rFunctor) {}
    ~ForEachValueFunctor() {}

    ForEachResult operator()(const Key &, const Value &aValue) { return rFunctor(aValue); }

private:
    ForEachValueFunctor();
    const ForEachValueFunctor &operator=(const ForEachValueFunctor &);

    Functor &rFunctor;
};

template <class Key, class Value, template <class, class> class Map, class Functor>
void ForEachValue(const BSTHashMap<Key, Value, Map> &arMap, Functor &arFunctor) {
    ForEachValueFunctor<Key, Value, Functor> ValueFunctor(arFunctor);
    arMap.ForEach(ValueFunctor);
}

template <class Key, class Value, class Functor>
class ForEachKeyFunctor {
public:
    ForEachKeyFunctor(Functor &arFunctor) : rFunctor(arFunctor) {}
    ForEachKeyFunctor(const ForEachKeyFunctor &arFunctor) : rFunctor(arFunctor.rFunctor) {}
    ~ForEachKeyFunctor() {}

    ForEachResult operator()(const Key &aKey, const Value &) { return rFunctor(aKey); }

private:
    ForEachKeyFunctor();
    const ForEachKeyFunctor &operator=(const ForEachKeyFunctor &);

    Functor &rFunctor;
};

template <class Key, class Value, template <class, class> class Map, class Functor>
void ForEachKey(const BSTHashMap<Key, Value, Map> &arMap, Functor &arFunctor) {
    ForEachKeyFunctor<Key, Value, Functor> KeyFunctor(arFunctor);
    arMap.ForEach(KeyFunctor);
}

template <class Key, class Value, template <class, class> class Map>
bool CompareMaps(const BSTHashMap<Key, Value, Map> &arLhs, const BSTHashMap<Key, Value, Map> &arRhs) {
    bool bEqual = arLhs.QSize() == arRhs.QSize();
    if (bEqual) {
        arLhs.ForEach([&arRhs, &bEqual](const Key &aKey, const Value &aValue) -> ForEachResult {
            Value OtherValue;
            if (!arRhs.GetAt(aKey, OtherValue) || OtherValue != aValue)
                bEqual = false;
            return bEqual ? Continue : Stop;
        });
    }
    return bEqual;
}

}  // namespace BSContainer
