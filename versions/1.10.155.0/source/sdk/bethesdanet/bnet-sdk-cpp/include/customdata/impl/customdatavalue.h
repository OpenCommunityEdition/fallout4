#pragma once
#include "sdk/sdkenums.h"

namespace bnet {

namespace CustomData {

namespace _impl {

template <int T>
struct TypeFromValueType {
    // TODO typedef DEPENDENT type
};

template <class T>
struct ValueTypeEnumFromType {
    static const bnet::CustomData::ValueType VALUE_TYPE;
};

}  // namespace _impl

}  // namespace CustomData

}  // namespace bnet
