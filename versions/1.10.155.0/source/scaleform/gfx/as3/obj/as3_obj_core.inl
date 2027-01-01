#pragma once
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/obj/as3_obj_array.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.h"

// The default arguments of Array and XML.

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Impl {

template <>
inline long GetMethodDefArg<Instances::fl::Array, 8, 1, long>(StringManager &) {
    return 0xFFFFFF;
}

template <>
inline Value GetMethodDefArg<Instances::fl::Array, 12, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline long GetMethodDefArg<Instances::fl::Array, 14, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

template <>
inline Value GetMethodDefArg<Instances::fl::Array, 15, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl::Array, 16, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl::Array, 17, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl::Array, 18, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl::Array, 19, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Classes::fl::XML, 2, 0, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Classes::fl::XML, 3, 0, const Value &>(StringManager &) {
    return Value::GetNull();
}

}  // namespace Impl

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
