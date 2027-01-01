#pragma once
#include "sdk/sdkenums.h"

namespace bnet {

namespace CustomData {

namespace _impl {

template <int Type> struct TypeFromValueType;
template <> struct TypeFromValueType<Boolean> { typedef bool type; };
template <> struct TypeFromValueType<Int32> { typedef int type; };
template <> struct TypeFromValueType<UInt32> { typedef unsigned int type; };
template <> struct TypeFromValueType<Int64> { typedef __int64 type; };
template <> struct TypeFromValueType<UInt64> { typedef unsigned __int64 type; };
template <> struct TypeFromValueType<Double> { typedef double type; };

template <class T> struct ValueTypeEnumFromType;
template <> struct ValueTypeEnumFromType<bool> { static const ValueType VALUE_TYPE = Boolean; };
template <> struct ValueTypeEnumFromType<int> { static const ValueType VALUE_TYPE = Int32; };
template <> struct ValueTypeEnumFromType<unsigned int> { static const ValueType VALUE_TYPE = UInt32; };
template <> struct ValueTypeEnumFromType<__int64> { static const ValueType VALUE_TYPE = Int64; };
template <> struct ValueTypeEnumFromType<unsigned __int64> { static const ValueType VALUE_TYPE = UInt64; };
template <> struct ValueTypeEnumFromType<double> { static const ValueType VALUE_TYPE = Double; };

}  // namespace _impl

}  // namespace CustomData

}  // namespace bnet
