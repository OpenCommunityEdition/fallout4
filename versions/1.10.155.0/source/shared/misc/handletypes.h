#pragma once
#include "bscore/bstscattertable.h"
#include "bsmain/bspointerhandle.h"

class Actor;
class TESObjectREFR;

namespace HandleDetail {

// The entry of a hash table whose key is a handle: handles go by value.
template <class HandleType, class ValueType>
struct AsKeyStorage {
    typedef HandleType KeyArgType;
    typedef HandleType KeyRetType;
    typedef const ValueType &ValueArgType;
    typedef const ValueType &ValueRetType;

    AsKeyStorage(HandleType aKey, const ValueType &aValue) : Key(aKey), Value(aValue) {}

    HandleType QKey() const { return Key; }
    const ValueType &QValue() const { return Value; }
    void SetValue(const ValueType &aValue) { Value = aValue; }

    void Set(const AsKeyStorage<HandleType, ValueType> &aRhs) {
        Key = aRhs.Key;
        Value = aRhs.Value;
    }

    void Set(HandleType aKey, const ValueType &aValue) {
        Key = aKey;
        Value = aValue;
    }

protected:
    ~AsKeyStorage() {}

private:
    HandleType Key;

protected:
    ValueType Value;
};

}  // namespace HandleDetail

template <class ValueType>
struct BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, ValueType>
    : public HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, ValueType> {
    BSTScatterTableDefaultKVStorage(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aKey, const ValueType &aValue)
        : HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, ValueType>(aKey, aValue) {}
    ~BSTScatterTableDefaultKVStorage() {}
};

template <class ValueType>
struct BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, ValueType>
    : public HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, ValueType> {
    BSTScatterTableDefaultKVStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aKey, const ValueType &aValue)
        : HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, ValueType>(aKey, aValue) {}
    ~BSTScatterTableDefaultKVStorage() {}
};
