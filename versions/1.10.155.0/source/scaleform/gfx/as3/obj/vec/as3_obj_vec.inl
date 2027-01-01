#pragma once
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h"

// What the combined source of the package fl_vec has inline: the default arguments of its methods and the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Impl {

template <>
inline ASString GetMethodDefArg<Instances::fl_vec::Vector_String, 6, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString(",", 1);
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_String, 7, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_String, 8, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_String, 9, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_String, 11, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_String, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline long GetMethodDefArg<Instances::fl_vec::Vector_String, 22, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

template <>
inline ASString GetMethodDefArg<Instances::fl_vec::Vector_double, 6, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString(",", 1);
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 7, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 9, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 11, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline long GetMethodDefArg<Instances::fl_vec::Vector_double, 22, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

template <>
inline ASString GetMethodDefArg<Instances::fl_vec::Vector_int, 6, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString(",", 1);
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_int, 7, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_int, 8, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_int, 9, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_int, 11, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_int, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline long GetMethodDefArg<Instances::fl_vec::Vector_int, 22, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

template <>
inline ASString GetMethodDefArg<Instances::fl_vec::Vector_object, 6, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString(",", 1);
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_object, 7, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_object, 8, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_object, 9, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_object, 11, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_object, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline long GetMethodDefArg<Instances::fl_vec::Vector_object, 22, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

template <>
inline ASString GetMethodDefArg<Instances::fl_vec::Vector_uint, 6, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString(",", 1);
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 7, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 8, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 9, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 11, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
inline long GetMethodDefArg<Instances::fl_vec::Vector_uint, 22, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

}  // namespace Impl

inline ArrayBase::ArrayBase(VM &vm) : Fixed(false), VMRef(vm) { }

inline CheckResult ArrayBase::CheckFixed() const {
    if (Fixed)
        GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
    return !Fixed;
}

inline CheckResult ArrayBase::CheckCallable(const Value &v) const {
    if (v.IsCallable())
        return true;
    GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
    return false;
}

inline AbsoluteIndex ArrayBase::GetNextArrayIndex(AbsoluteIndex ind) const {
    const unsigned long size = GetArraySize();
    if (!ind.IsValid()) {
        if (size > 0)
            return AbsoluteIndex(0);
    } else if (static_cast<UPInt>(ind.GetRaw()) < size - 1)
        return AbsoluteIndex(ind.GetRaw() + 1);
    return AbsoluteIndex(-1);
}

inline Instances::fl_vec::Vector_double::Vector_double(InstanceTraits::Traits &t) : Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) { }

inline Instances::fl_vec::Vector_int::Vector_int(InstanceTraits::Traits &t) : Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) { }

inline Instances::fl_vec::Vector_object::Vector_object(InstanceTraits::Traits &t) : Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) { }

inline Instances::fl_vec::Vector_String::Vector_String(InstanceTraits::Traits &t) : Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) { }

inline Instances::fl_vec::Vector_uint::Vector_uint(InstanceTraits::Traits &t) : Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
