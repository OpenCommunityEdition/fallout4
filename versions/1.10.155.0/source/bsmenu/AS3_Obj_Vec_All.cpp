#include <stddef.h>
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_function.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec {

Vector::Vector(ClassTraits::Traits &t) : Class(t) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec {

Vector::Vector(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Vector::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Vector(vm, AS3::fl_vec::VectorCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_vec::VectorCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_vec {

const TypeInfo VectorTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final,
    sizeof(ClassTraits::fl_vec::Vector::InstanceType),
    0, 0, 0, 0,
    "Vector", "__AS3__.vec", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo VectorCI = {
    &VectorTI,
    ClassTraits::fl_vec::Vector::MakeClassTraits,
    NULL,
    NULL,
    NULL,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
ASString GetMethodDefArg<Instances::fl_vec::Vector_object, 6, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString(",", 1);
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_object, 7, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_object, 8, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_object, 9, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_object, 11, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_object, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
long GetMethodDefArg<Instances::fl_vec::Vector_object, 22, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_lengthGet, unsigned long>
    TFunc_Instances_Vector_object_lengthGet;
typedef ThunkFunc1<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_lengthSet, const Value, unsigned long>
    TFunc_Instances_Vector_object_lengthSet;
typedef ThunkFunc1<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_fixedSet, const Value, bool>
    TFunc_Instances_Vector_object_fixedSet;
typedef ThunkFunc0<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_fixedGet, bool>
    TFunc_Instances_Vector_object_fixedGet;
typedef ThunkFunc0<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3toString, ASString>
    TFunc_Instances_Vector_object_AS3toString;
typedef ThunkFunc0<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3toLocaleString, ASString>
    TFunc_Instances_Vector_object_AS3toLocaleString;
typedef ThunkFunc1<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3join, ASString, const ASString &>
    TFunc_Instances_Vector_object_AS3join;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3every, bool, const Value &, const Value &>
    TFunc_Instances_Vector_object_AS3every;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3forEach, const Value, const Value &,
                    const Value &> TFunc_Instances_Vector_object_AS3forEach;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3map,
                    SPtr<Instances::fl_vec::Vector_object>, const Value &, const Value &> TFunc_Instances_Vector_object_AS3map;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3push, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_object_AS3push;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3some, bool, const Value &, const Value &>
    TFunc_Instances_Vector_object_AS3some;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3unshift, Value, unsigned int,
                    const Value *> TFunc_Instances_Vector_object_AS3unshift;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3concat, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_object_AS3concat;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3filter,
                    SPtr<Instances::fl_vec::Vector_object>, const Value &, const Value &> TFunc_Instances_Vector_object_AS3filter;
typedef ThunkFunc0<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3pop, Value>
    TFunc_Instances_Vector_object_AS3pop;
typedef ThunkFunc0<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3reverse,
                    SPtr<Instances::fl_vec::Vector_object>> TFunc_Instances_Vector_object_AS3reverse;
typedef ThunkFunc0<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3shift, Value>
    TFunc_Instances_Vector_object_AS3shift;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3slice, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_object_AS3slice;
typedef ThunkFunc1<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3sort,
                    SPtr<Instances::fl_vec::Vector_object>, const Value &> TFunc_Instances_Vector_object_AS3sort;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3splice, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_object_AS3splice;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3indexOf, long, const Value &, long>
    TFunc_Instances_Vector_object_AS3indexOf;
typedef ThunkFunc2<Instances::fl_vec::Vector_object, Instances::fl_vec::Vector_object::mid_AS3lastIndexOf, long, const Value &, long>
    TFunc_Instances_Vector_object_AS3lastIndexOf;

template <> const TFunc_Instances_Vector_object_lengthGet::TMethod TFunc_Instances_Vector_object_lengthGet::Method
    = &Instances::fl_vec::Vector_object::lengthGet;
template <> const TFunc_Instances_Vector_object_lengthSet::TMethod TFunc_Instances_Vector_object_lengthSet::Method
    = &Instances::fl_vec::Vector_object::lengthSet;
template <> const TFunc_Instances_Vector_object_fixedSet::TMethod TFunc_Instances_Vector_object_fixedSet::Method
    = &Instances::fl_vec::Vector_object::fixedSet;
template <> const TFunc_Instances_Vector_object_fixedGet::TMethod TFunc_Instances_Vector_object_fixedGet::Method
    = &Instances::fl_vec::Vector_object::fixedGet;
template <> const TFunc_Instances_Vector_object_AS3toString::TMethod TFunc_Instances_Vector_object_AS3toString::Method
    = &Instances::fl_vec::Vector_object::AS3toString;
template <> const TFunc_Instances_Vector_object_AS3toLocaleString::TMethod TFunc_Instances_Vector_object_AS3toLocaleString::Method
    = &Instances::fl_vec::Vector_object::AS3toLocaleString;
template <> const TFunc_Instances_Vector_object_AS3join::TMethod TFunc_Instances_Vector_object_AS3join::Method
    = &Instances::fl_vec::Vector_object::AS3join;
template <> const TFunc_Instances_Vector_object_AS3every::TMethod TFunc_Instances_Vector_object_AS3every::Method
    = &Instances::fl_vec::Vector_object::AS3every;
template <> const TFunc_Instances_Vector_object_AS3forEach::TMethod TFunc_Instances_Vector_object_AS3forEach::Method
    = &Instances::fl_vec::Vector_object::AS3forEach;
template <> const TFunc_Instances_Vector_object_AS3map::TMethod TFunc_Instances_Vector_object_AS3map::Method
    = &Instances::fl_vec::Vector_object::AS3map;
template <> const TFunc_Instances_Vector_object_AS3push::TMethod TFunc_Instances_Vector_object_AS3push::Method
    = &Instances::fl_vec::Vector_object::AS3push;
template <> const TFunc_Instances_Vector_object_AS3some::TMethod TFunc_Instances_Vector_object_AS3some::Method
    = &Instances::fl_vec::Vector_object::AS3some;
template <> const TFunc_Instances_Vector_object_AS3unshift::TMethod TFunc_Instances_Vector_object_AS3unshift::Method
    = &Instances::fl_vec::Vector_object::AS3unshift;
template <> const TFunc_Instances_Vector_object_AS3concat::TMethod TFunc_Instances_Vector_object_AS3concat::Method
    = &Instances::fl_vec::Vector_object::AS3concat;
template <> const TFunc_Instances_Vector_object_AS3filter::TMethod TFunc_Instances_Vector_object_AS3filter::Method
    = &Instances::fl_vec::Vector_object::AS3filter;
template <> const TFunc_Instances_Vector_object_AS3pop::TMethod TFunc_Instances_Vector_object_AS3pop::Method
    = &Instances::fl_vec::Vector_object::AS3pop;
template <> const TFunc_Instances_Vector_object_AS3reverse::TMethod TFunc_Instances_Vector_object_AS3reverse::Method
    = &Instances::fl_vec::Vector_object::AS3reverse;
template <> const TFunc_Instances_Vector_object_AS3shift::TMethod TFunc_Instances_Vector_object_AS3shift::Method
    = &Instances::fl_vec::Vector_object::AS3shift;
template <> const TFunc_Instances_Vector_object_AS3slice::TMethod TFunc_Instances_Vector_object_AS3slice::Method
    = &Instances::fl_vec::Vector_object::AS3slice;
template <> const TFunc_Instances_Vector_object_AS3sort::TMethod TFunc_Instances_Vector_object_AS3sort::Method
    = &Instances::fl_vec::Vector_object::AS3sort;
template <> const TFunc_Instances_Vector_object_AS3splice::TMethod TFunc_Instances_Vector_object_AS3splice::Method
    = &Instances::fl_vec::Vector_object::AS3splice;
template <> const TFunc_Instances_Vector_object_AS3indexOf::TMethod TFunc_Instances_Vector_object_AS3indexOf::Method
    = &Instances::fl_vec::Vector_object::AS3indexOf;
template <> const TFunc_Instances_Vector_object_AS3lastIndexOf::TMethod TFunc_Instances_Vector_object_AS3lastIndexOf::Method
    = &Instances::fl_vec::Vector_object::AS3lastIndexOf;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

Vector_object::Vector_object(InstanceTraits::Traits &t) : Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

void Vector_object::lengthGet(unsigned long &result) {
    result = V.GetSize();
}

void Vector_object::lengthSet(const Value &result, unsigned long value) {
    V.Resize(value);
}

void Vector_object::fixedSet(const Value &result, bool value) {
    V.SetFixed(value);
}

void Vector_object::fixedGet(bool &result) {
    result = V.GetFixed();
}

void Vector_object::AS3toString(ASString &result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Vector_object::AS3toLocaleString(ASString &result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Vector_object::AS3join(ASString &result, const ASString &sep) {
    result = V.ToString(sep);
}

void Vector_object::AS3every(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Every(arValue2, arValue3, *this);
}

void Vector_object::AS3forEach(const Value &result, const Value &arValue2, const Value &arValue3) {
    V.ArrayBase::ForEach(arValue2, arValue3, *this);
}

void Vector_object::AS3map(SPtr<Vector_object> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Map(arSPtr, arValue, arValue2, this);
}

void Vector_object::AS3push(Value &result, unsigned argc, const Value *const argv) {
    V.PushBack(argc, argv, GetEnclosedClassTraits());
    result.SetUInt32(V.GetSize());
}

void Vector_object::AS3some(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Some(arValue2, arValue3, *this);
}

void Vector_object::AS3unshift(Value &result, unsigned argc, const Value *const argv) {
    V.Unshift(argc, argv, GetEnclosedClassTraits());
    result.SetUInt32(V.GetSize());
}

void Vector_object::AS3concat(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Concat(arValue, auiValue, aValueconstconst, *this);
}

void Vector_object::AS3filter(SPtr<Vector_object> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Filter(arSPtr, arValue, arValue2, *this);
}

void Vector_object::AS3pop(Value &result) {
    V.Pop(result);
}

void Vector_object::AS3reverse(SPtr<Vector_object> &result) {
    V.Reverse();
    result = this;
}

void Vector_object::AS3shift(Value &result) {
    V.Shift(result);
}

void Vector_object::AS3slice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Slice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_object::AS3sort(SPtr<Vector_object> &arSPtr, const Value &arValue) {
    V.Sort(arSPtr, arValue, *this);
}

void Vector_object::AS3splice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Splice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_object::AS3indexOf(long &arValue, const Value &arValue2, long aiValue) {
    V.IndexOf(arValue, arValue2, aiValue);
}

void Vector_object::AS3lastIndexOf(long &arValue, const Value &arValue2, long aiValue) {
    V.LastIndexOf(arValue, arValue2, aiValue);
}

void Vector_object::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc > 0) {
        UInt32 length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }
    if (argc > 1)
        V.SetFixed(argv[1].Convert2Boolean());
}

void Vector_object::ForEachChild_GC(RefCountCollector<328> *apRefCountCollector,
                                    void (*apValue)(RefCountCollector<328> *, const RefCountBaseGC<328> **)) const {
    Object::ForEachChild_GC(apRefCountCollector, apValue);
    V.ForEachChild_GC(apRefCountCollector, apValue);
}

void Vector_object::GetNextPropertyName(Value &name, GlobalSlotIndex ind) const {
    if (ind.Get() == 0)
        name.SetUndefined();
    else
        name.SetUInt32(AbsoluteIndex(ind).Get());
}

GlobalSlotIndex Vector_object::GetNextDynPropIndex(GlobalSlotIndex ind) const {
    GlobalSlotIndex result(0);
    const AbsoluteIndex next = V.GetNextArrayIndex(AbsoluteIndex(ind));
    if (next.IsValid())
        result = GlobalSlotIndex(next);
    return result;
}

CheckResult Vector_object::SetProperty(const Multiname &prop_name, const Value &value) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return V.Set(ind, value, GetEnclosedClassTraits());

    GetVM().ThrowReferenceError(VM::Error(VM::eWriteSealedError, GetVM()));
    return false;
}

CheckResult Vector_object::GetProperty(const Multiname &prop_name, Value &value) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < V.GetSize()) {
            Get(ind, value);
            return true;
        }
        GetVM().ThrowRangeError(VM::Error(VM::eOutOfRangeError, GetVM()));
        return false;
    }
    return fl::Object::GetProperty(prop_name, value);
}

void Vector_object::GetDynamicProperty(AbsoluteIndex ind, Value &value) {
    V.GetValue(static_cast<UInt32>(ind.Get()), value);
}

CheckResult Vector_object::DeleteProperty(const Multiname &prop_name) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return V.RemoveAt(ind);
    return fl::Object::DeleteProperty(prop_name);
}

bool Vector_object::HasProperty(const Multiname &prop_name, bool check_prototype) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return ind < V.GetSize();
    return fl::Object::HasProperty(prop_name, check_prototype);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_vec {

const TypeInfo *Vector_object::tit[43] = {
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    &AS3::fl::BooleanTI, NULL, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    NULL,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL, NULL,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::int_TI, &AS3::fl::ObjectTI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::ObjectTI, &AS3::fl::int_TI,
};

const Abc::ConstValue Vector_object::dva[2] = {
    {Abc::CONSTANT_Utf8, 1}, {Abc::CONSTANT_Int, 1},
};

const ThunkInfo Vector_object::ti[23] = {
    {TFunc_Instances_Vector_object_lengthGet::Func, &Vector_object::tit[0], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_object_lengthSet::Func, &Vector_object::tit[1], "length", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_object_fixedSet::Func, &Vector_object::tit[3], "fixed", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_object_fixedGet::Func, &Vector_object::tit[5], "fixed", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_object_AS3toString::Func, &Vector_object::tit[6], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Vector_object_AS3toLocaleString::Func, &Vector_object::tit[7], "toLocaleString", NS_AS3, Abc::NS_Public, CT_Method,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_object_AS3join::Func, &Vector_object::tit[8], "join", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 1,
     &Vector_object::dva[0]},
    {TFunc_Instances_Vector_object_AS3every::Func, &Vector_object::tit[10], "every", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_object_AS3forEach::Func, &Vector_object::tit[13], "forEach", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0,
     NULL},
    {TFunc_Instances_Vector_object_AS3map::Func, &Vector_object::tit[16], "map", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_object_AS3push::Func, &Vector_object::tit[19], "push", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_object_AS3some::Func, &Vector_object::tit[20], "some", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_object_AS3unshift::Func, &Vector_object::tit[23], "unshift", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_object_AS3concat::Func, &Vector_object::tit[24], "concat", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_object_AS3filter::Func, &Vector_object::tit[25], "filter", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_object_AS3pop::Func, &Vector_object::tit[28], "pop", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_object_AS3reverse::Func, &Vector_object::tit[29], "reverse", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Vector_object_AS3shift::Func, &Vector_object::tit[30], "shift", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_object_AS3slice::Func, &Vector_object::tit[31], "slice", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {TFunc_Instances_Vector_object_AS3sort::Func, &Vector_object::tit[32], "sort", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_object_AS3splice::Func, &Vector_object::tit[34], "splice", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_object_AS3indexOf::Func, &Vector_object::tit[37], "indexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0,
     NULL},
    {TFunc_Instances_Vector_object_AS3lastIndexOf::Func, &Vector_object::tit[40], "lastIndexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2,
     0, 1, &Vector_object::dva[1]},
};

void Vector_object::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Vector_object &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec {

Vector_object::Vector_object(ClassTraits::Traits &t) : Class(t) {}

void Vector_object::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    if (argc == 1) {
        const Value &arg = argv[0];
        if (arg.IsNullOrUndefined()) {
            result.Assign(arg);
            return;
        }

        const ClassTraits::Traits &tr = GetClassTraits();
        InstanceTraits::Traits &itr = tr.GetInstanceTraits();
        if (&GetVM().GetValueTraits(arg) == &itr) {
            result.Assign(arg);
            return;
        }

        SPtr<Instances::fl_vec::Vector_object> vector = InstanceTraits::fl_vec::Vector_object::MakeInstance(static_cast<InstanceTraits::fl_vec::Vector_object &>(itr));
        if (vector->AppendCoerce(arg))
            result.Assign(vector);
        else
            GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        return;
    }
    GetVM().ThrowRangeError(VM::Error(VM::eCoerceArgumentCountError, GetVM()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_vec {

const TypeInfo Vector_objectTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final,
    sizeof(ClassTraits::fl_vec::Vector_object::InstanceType),
    0, 0, 23, 0,
    "Vector$object", "__AS3__.vec", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo Vector_objectCI = {
    &Vector_objectTI,
    ClassTraits::fl_vec::Vector_object::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_vec::Vector_object::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec {

VMAbcFile *Vector_object::GetFilePtr() const {
    if (EnclosedClassTraits)
        return EnclosedClassTraits->GetFilePtr();
    return 0;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
ASString GetMethodDefArg<Instances::fl_vec::Vector_int, 6, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString(",", 1);
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_int, 7, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_int, 8, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_int, 9, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_int, 11, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_int, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
long GetMethodDefArg<Instances::fl_vec::Vector_int, 22, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_lengthGet, unsigned long>
    TFunc_Instances_Vector_int_lengthGet;
typedef ThunkFunc1<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_lengthSet, const Value, unsigned long>
    TFunc_Instances_Vector_int_lengthSet;
typedef ThunkFunc1<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_fixedSet, const Value, bool>
    TFunc_Instances_Vector_int_fixedSet;
typedef ThunkFunc0<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_fixedGet, bool> TFunc_Instances_Vector_int_fixedGet;
typedef ThunkFunc0<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3toString, ASString>
    TFunc_Instances_Vector_int_AS3toString;
typedef ThunkFunc0<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3toLocaleString, ASString>
    TFunc_Instances_Vector_int_AS3toLocaleString;
typedef ThunkFunc1<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3join, ASString, const ASString &>
    TFunc_Instances_Vector_int_AS3join;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3every, bool, const Value &, const Value &>
    TFunc_Instances_Vector_int_AS3every;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3forEach, const Value, const Value &,
                    const Value &> TFunc_Instances_Vector_int_AS3forEach;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3map, SPtr<Instances::fl_vec::Vector_int>,
                    const Value &, const Value &> TFunc_Instances_Vector_int_AS3map;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3push, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_int_AS3push;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3some, bool, const Value &, const Value &>
    TFunc_Instances_Vector_int_AS3some;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3unshift, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_int_AS3unshift;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3concat, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_int_AS3concat;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3filter, SPtr<Instances::fl_vec::Vector_int>,
                    const Value &, const Value &> TFunc_Instances_Vector_int_AS3filter;
typedef ThunkFunc0<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3pop, long> TFunc_Instances_Vector_int_AS3pop;
typedef ThunkFunc0<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3reverse, SPtr<Instances::fl_vec::Vector_int>>
    TFunc_Instances_Vector_int_AS3reverse;
typedef ThunkFunc0<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3shift, long> TFunc_Instances_Vector_int_AS3shift;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3slice, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_int_AS3slice;
typedef ThunkFunc1<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3sort, SPtr<Instances::fl_vec::Vector_int>,
                    const Value &> TFunc_Instances_Vector_int_AS3sort;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3splice, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_int_AS3splice;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3indexOf, long, long, long>
    TFunc_Instances_Vector_int_AS3indexOf;
typedef ThunkFunc2<Instances::fl_vec::Vector_int, Instances::fl_vec::Vector_int::mid_AS3lastIndexOf, long, long, long>
    TFunc_Instances_Vector_int_AS3lastIndexOf;

template <> const TFunc_Instances_Vector_int_lengthGet::TMethod TFunc_Instances_Vector_int_lengthGet::Method
    = &Instances::fl_vec::Vector_int::lengthGet;
template <> const TFunc_Instances_Vector_int_lengthSet::TMethod TFunc_Instances_Vector_int_lengthSet::Method
    = &Instances::fl_vec::Vector_int::lengthSet;
template <> const TFunc_Instances_Vector_int_fixedSet::TMethod TFunc_Instances_Vector_int_fixedSet::Method
    = &Instances::fl_vec::Vector_int::fixedSet;
template <> const TFunc_Instances_Vector_int_fixedGet::TMethod TFunc_Instances_Vector_int_fixedGet::Method
    = &Instances::fl_vec::Vector_int::fixedGet;
template <> const TFunc_Instances_Vector_int_AS3toString::TMethod TFunc_Instances_Vector_int_AS3toString::Method
    = &Instances::fl_vec::Vector_int::AS3toString;
template <> const TFunc_Instances_Vector_int_AS3toLocaleString::TMethod TFunc_Instances_Vector_int_AS3toLocaleString::Method
    = &Instances::fl_vec::Vector_int::AS3toLocaleString;
template <> const TFunc_Instances_Vector_int_AS3join::TMethod TFunc_Instances_Vector_int_AS3join::Method
    = &Instances::fl_vec::Vector_int::AS3join;
template <> const TFunc_Instances_Vector_int_AS3every::TMethod TFunc_Instances_Vector_int_AS3every::Method
    = &Instances::fl_vec::Vector_int::AS3every;
template <> const TFunc_Instances_Vector_int_AS3forEach::TMethod TFunc_Instances_Vector_int_AS3forEach::Method
    = &Instances::fl_vec::Vector_int::AS3forEach;
template <> const TFunc_Instances_Vector_int_AS3map::TMethod TFunc_Instances_Vector_int_AS3map::Method
    = &Instances::fl_vec::Vector_int::AS3map;
template <> const TFunc_Instances_Vector_int_AS3push::TMethod TFunc_Instances_Vector_int_AS3push::Method
    = &Instances::fl_vec::Vector_int::AS3push;
template <> const TFunc_Instances_Vector_int_AS3some::TMethod TFunc_Instances_Vector_int_AS3some::Method
    = &Instances::fl_vec::Vector_int::AS3some;
template <> const TFunc_Instances_Vector_int_AS3unshift::TMethod TFunc_Instances_Vector_int_AS3unshift::Method
    = &Instances::fl_vec::Vector_int::AS3unshift;
template <> const TFunc_Instances_Vector_int_AS3concat::TMethod TFunc_Instances_Vector_int_AS3concat::Method
    = &Instances::fl_vec::Vector_int::AS3concat;
template <> const TFunc_Instances_Vector_int_AS3filter::TMethod TFunc_Instances_Vector_int_AS3filter::Method
    = &Instances::fl_vec::Vector_int::AS3filter;
template <> const TFunc_Instances_Vector_int_AS3pop::TMethod TFunc_Instances_Vector_int_AS3pop::Method
    = &Instances::fl_vec::Vector_int::AS3pop;
template <> const TFunc_Instances_Vector_int_AS3reverse::TMethod TFunc_Instances_Vector_int_AS3reverse::Method
    = &Instances::fl_vec::Vector_int::AS3reverse;
template <> const TFunc_Instances_Vector_int_AS3shift::TMethod TFunc_Instances_Vector_int_AS3shift::Method
    = &Instances::fl_vec::Vector_int::AS3shift;
template <> const TFunc_Instances_Vector_int_AS3slice::TMethod TFunc_Instances_Vector_int_AS3slice::Method
    = &Instances::fl_vec::Vector_int::AS3slice;
template <> const TFunc_Instances_Vector_int_AS3sort::TMethod TFunc_Instances_Vector_int_AS3sort::Method
    = &Instances::fl_vec::Vector_int::AS3sort;
template <> const TFunc_Instances_Vector_int_AS3splice::TMethod TFunc_Instances_Vector_int_AS3splice::Method
    = &Instances::fl_vec::Vector_int::AS3splice;
template <> const TFunc_Instances_Vector_int_AS3indexOf::TMethod TFunc_Instances_Vector_int_AS3indexOf::Method
    = &Instances::fl_vec::Vector_int::AS3indexOf;
template <> const TFunc_Instances_Vector_int_AS3lastIndexOf::TMethod TFunc_Instances_Vector_int_AS3lastIndexOf::Method
    = &Instances::fl_vec::Vector_int::AS3lastIndexOf;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

Vector_int::Vector_int(InstanceTraits::Traits &t) : Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

void Vector_int::lengthGet(unsigned long &result) {
    result = V.GetSize();
}

void Vector_int::lengthSet(const Value &result, unsigned long value) {
    V.Resize(value);
}

void Vector_int::fixedSet(const Value &result, bool value) {
    V.SetFixed(value);
}

void Vector_int::fixedGet(bool &result) {
    result = V.GetFixed();
}

void Vector_int::AS3toString(ASString &result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Vector_int::AS3toLocaleString(ASString &result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Vector_int::AS3join(ASString &result, const ASString &sep) {
    result = V.ToString(sep);
}

void Vector_int::AS3every(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Every(arValue2, arValue3, *this);
}

void Vector_int::AS3forEach(const Value &result, const Value &arValue2, const Value &arValue3) {
    V.ArrayBase::ForEach(arValue2, arValue3, *this);
}

void Vector_int::AS3map(SPtr<Vector_int> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Map(arSPtr, arValue, arValue2, this);
}

void Vector_int::AS3push(Value &result, unsigned argc, const Value *const argv) {
    V.PushBack(argc, argv, GetEnclosedClassTraits());
    result.SetUInt32(V.GetSize());
}

void Vector_int::AS3some(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Some(arValue2, arValue3, *this);
}

void Vector_int::AS3unshift(Value &result, unsigned argc, const Value *const argv) {
    V.Unshift(argc, argv, GetEnclosedClassTraits());
    result.SetUInt32(V.GetSize());
}

void Vector_int::AS3concat(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Concat(arValue, auiValue, aValueconstconst, *this);
}

void Vector_int::AS3filter(SPtr<Vector_int> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Filter(arSPtr, arValue, arValue2, *this);
}

void Vector_int::AS3pop(long &result) {
    V.Pop(result);
}

void Vector_int::AS3reverse(SPtr<Vector_int> &result) {
    V.Reverse();
    result = this;
}

void Vector_int::AS3shift(long &result) {
    V.Shift(result);
}

void Vector_int::AS3slice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Slice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_int::AS3sort(SPtr<Vector_int> &arSPtr, const Value &arValue) {
    V.Sort(arSPtr, arValue, *this);
}

void Vector_int::AS3splice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Splice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_int::AS3indexOf(long &result, long value, long from) {
    V.IndexOf(result, value, from);
}

void Vector_int::AS3lastIndexOf(long &result, long value, long from) {
    V.LastIndexOf(result, value, from);
}

void Vector_int::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc > 0) {
        UInt32 length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }
    if (argc > 1)
        V.SetFixed(argv[1].Convert2Boolean());
}

void Vector_int::GetNextPropertyName(Value &name, GlobalSlotIndex ind) const {
    if (ind.Get() == 0)
        name.SetUndefined();
    else
        name.SetUInt32(AbsoluteIndex(ind).Get());
}

GlobalSlotIndex Vector_int::GetNextDynPropIndex(GlobalSlotIndex ind) const {
    GlobalSlotIndex result(0);
    const AbsoluteIndex next = V.GetNextArrayIndex(AbsoluteIndex(ind));
    if (next.IsValid())
        result = GlobalSlotIndex(next);
    return result;
}

CheckResult Vector_int::SetProperty(const Multiname &prop_name, const Value &value) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return V.Set(ind, value, GetEnclosedClassTraits());
    return fl::Object::SetProperty(prop_name, value);
}

CheckResult Vector_int::GetProperty(const Multiname &prop_name, Value &value) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < V.GetSize()) {
            Get(ind, value);
            return true;
        }
        GetVM().ThrowRangeError(VM::Error(VM::eOutOfRangeError, GetVM()));
        return false;
    }
    return fl::Object::GetProperty(prop_name, value);
}

void Vector_int::GetDynamicProperty(AbsoluteIndex ind, Value &value) {
    V.GetValue(static_cast<UInt32>(ind.Get()), value);
}

CheckResult Vector_int::DeleteProperty(const Multiname &prop_name) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return V.RemoveAt(ind);
    return fl::Object::DeleteProperty(prop_name);
}

bool Vector_int::HasProperty(const Multiname &prop_name, bool check_prototype) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return ind < V.GetSize();
    return fl::Object::HasProperty(prop_name, check_prototype);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_vec {

const TypeInfo *Vector_int::tit[43] = {
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    &AS3::fl::BooleanTI, NULL, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    NULL,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    &AS3::fl::int_TI,
    NULL,
    &AS3::fl::int_TI,
    NULL,
    NULL, NULL,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::int_TI, &AS3::fl::int_TI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::int_TI, &AS3::fl::int_TI,
};

const Abc::ConstValue Vector_int::dva[2] = {
    {Abc::CONSTANT_Utf8, 1}, {Abc::CONSTANT_Int, 1},
};

const ThunkInfo Vector_int::ti[23] = {
    {TFunc_Instances_Vector_int_lengthGet::Func, &Vector_int::tit[0], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_int_lengthSet::Func, &Vector_int::tit[1], "length", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_int_fixedSet::Func, &Vector_int::tit[3], "fixed", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_int_fixedGet::Func, &Vector_int::tit[5], "fixed", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3toString::Func, &Vector_int::tit[6], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3toLocaleString::Func, &Vector_int::tit[7], "toLocaleString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3join::Func, &Vector_int::tit[8], "join", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 1,
     &Vector_int::dva[0]},
    {TFunc_Instances_Vector_int_AS3every::Func, &Vector_int::tit[10], "every", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3forEach::Func, &Vector_int::tit[13], "forEach", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3map::Func, &Vector_int::tit[16], "map", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3push::Func, &Vector_int::tit[19], "push", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1,
     0, NULL},
    {TFunc_Instances_Vector_int_AS3some::Func, &Vector_int::tit[20], "some", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3unshift::Func, &Vector_int::tit[23], "unshift", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_int_AS3concat::Func, &Vector_int::tit[24], "concat", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM,
     1, 0, NULL},
    {TFunc_Instances_Vector_int_AS3filter::Func, &Vector_int::tit[25], "filter", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3pop::Func, &Vector_int::tit[28], "pop", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3reverse::Func, &Vector_int::tit[29], "reverse", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3shift::Func, &Vector_int::tit[30], "shift", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3slice::Func, &Vector_int::tit[31], "slice", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {TFunc_Instances_Vector_int_AS3sort::Func, &Vector_int::tit[32], "sort", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3splice::Func, &Vector_int::tit[34], "splice", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM,
     1, 0, NULL},
    {TFunc_Instances_Vector_int_AS3indexOf::Func, &Vector_int::tit[37], "indexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_int_AS3lastIndexOf::Func, &Vector_int::tit[40], "lastIndexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 1,
     &Vector_int::dva[1]},
};

Vector_int::Vector_int(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetArrayLike(true);
}

void Vector_int::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Vector_int &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec {

Vector_int::Vector_int(ClassTraits::Traits &t) : Class(t) {}

void Vector_int::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    if (argc == 1) {
        const Value &arg = argv[0];
        if (arg.IsNullOrUndefined()) {
            result.Assign(arg);
            return;
        }

        const ClassTraits::Traits &tr = GetClassTraits();
        InstanceTraits::Traits &itr = tr.GetInstanceTraits();
        if (&GetVM().GetValueTraits(arg) == &itr) {
            result.Assign(arg);
            return;
        }

        SPtr<Instances::fl_vec::Vector_int> vector = InstanceTraits::fl_vec::Vector_int::MakeInstance(static_cast<InstanceTraits::fl_vec::Vector_int &>(itr));
        if (vector->AppendCoerce(arg))
            result.Assign(vector);
        else
            GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        return;
    }
    GetVM().ThrowRangeError(VM::Error(VM::eCoerceArgumentCountError, GetVM()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec {

Vector_int::Vector_int(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Vector_int::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Vector_int(vm, AS3::fl_vec::Vector_intCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_vec::Vector_intCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_vec {

const TypeInfo Vector_intTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final,
    sizeof(ClassTraits::fl_vec::Vector_int::InstanceType),
    0, 0, 23, 0,
    "Vector$int", "__AS3__.vec", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo Vector_intCI = {
    &Vector_intTI,
    ClassTraits::fl_vec::Vector_int::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_vec::Vector_int::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
ASString GetMethodDefArg<Instances::fl_vec::Vector_uint, 6, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString(",", 1);
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 7, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 8, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 9, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 11, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
long GetMethodDefArg<Instances::fl_vec::Vector_uint, 22, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_lengthGet, unsigned long>
    TFunc_Instances_Vector_uint_lengthGet;
typedef ThunkFunc1<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_lengthSet, const Value, unsigned long>
    TFunc_Instances_Vector_uint_lengthSet;
typedef ThunkFunc1<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_fixedSet, const Value, bool>
    TFunc_Instances_Vector_uint_fixedSet;
typedef ThunkFunc0<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_fixedGet, bool> TFunc_Instances_Vector_uint_fixedGet;
typedef ThunkFunc0<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3toString, ASString>
    TFunc_Instances_Vector_uint_AS3toString;
typedef ThunkFunc0<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3toLocaleString, ASString>
    TFunc_Instances_Vector_uint_AS3toLocaleString;
typedef ThunkFunc1<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3join, ASString, const ASString &>
    TFunc_Instances_Vector_uint_AS3join;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3every, bool, const Value &, const Value &>
    TFunc_Instances_Vector_uint_AS3every;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3forEach, const Value, const Value &,
                    const Value &> TFunc_Instances_Vector_uint_AS3forEach;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3map, SPtr<Instances::fl_vec::Vector_uint>,
                    const Value &, const Value &> TFunc_Instances_Vector_uint_AS3map;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3push, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_uint_AS3push;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3some, bool, const Value &, const Value &>
    TFunc_Instances_Vector_uint_AS3some;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3unshift, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_uint_AS3unshift;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3concat, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_uint_AS3concat;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3filter, SPtr<Instances::fl_vec::Vector_uint>,
                    const Value &, const Value &> TFunc_Instances_Vector_uint_AS3filter;
typedef ThunkFunc0<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3pop, unsigned long>
    TFunc_Instances_Vector_uint_AS3pop;
typedef ThunkFunc0<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3reverse, SPtr<Instances::fl_vec::Vector_uint>>
    TFunc_Instances_Vector_uint_AS3reverse;
typedef ThunkFunc0<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3shift, unsigned long>
    TFunc_Instances_Vector_uint_AS3shift;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3slice, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_uint_AS3slice;
typedef ThunkFunc1<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3sort, SPtr<Instances::fl_vec::Vector_uint>,
                    const Value &> TFunc_Instances_Vector_uint_AS3sort;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3splice, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_uint_AS3splice;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3indexOf, long, unsigned long, long>
    TFunc_Instances_Vector_uint_AS3indexOf;
typedef ThunkFunc2<Instances::fl_vec::Vector_uint, Instances::fl_vec::Vector_uint::mid_AS3lastIndexOf, long, unsigned long, long>
    TFunc_Instances_Vector_uint_AS3lastIndexOf;

template <> const TFunc_Instances_Vector_uint_lengthGet::TMethod TFunc_Instances_Vector_uint_lengthGet::Method
    = &Instances::fl_vec::Vector_uint::lengthGet;
template <> const TFunc_Instances_Vector_uint_lengthSet::TMethod TFunc_Instances_Vector_uint_lengthSet::Method
    = &Instances::fl_vec::Vector_uint::lengthSet;
template <> const TFunc_Instances_Vector_uint_fixedSet::TMethod TFunc_Instances_Vector_uint_fixedSet::Method
    = &Instances::fl_vec::Vector_uint::fixedSet;
template <> const TFunc_Instances_Vector_uint_fixedGet::TMethod TFunc_Instances_Vector_uint_fixedGet::Method
    = &Instances::fl_vec::Vector_uint::fixedGet;
template <> const TFunc_Instances_Vector_uint_AS3toString::TMethod TFunc_Instances_Vector_uint_AS3toString::Method
    = &Instances::fl_vec::Vector_uint::AS3toString;
template <> const TFunc_Instances_Vector_uint_AS3toLocaleString::TMethod TFunc_Instances_Vector_uint_AS3toLocaleString::Method
    = &Instances::fl_vec::Vector_uint::AS3toLocaleString;
template <> const TFunc_Instances_Vector_uint_AS3join::TMethod TFunc_Instances_Vector_uint_AS3join::Method
    = &Instances::fl_vec::Vector_uint::AS3join;
template <> const TFunc_Instances_Vector_uint_AS3every::TMethod TFunc_Instances_Vector_uint_AS3every::Method
    = &Instances::fl_vec::Vector_uint::AS3every;
template <> const TFunc_Instances_Vector_uint_AS3forEach::TMethod TFunc_Instances_Vector_uint_AS3forEach::Method
    = &Instances::fl_vec::Vector_uint::AS3forEach;
template <> const TFunc_Instances_Vector_uint_AS3map::TMethod TFunc_Instances_Vector_uint_AS3map::Method
    = &Instances::fl_vec::Vector_uint::AS3map;
template <> const TFunc_Instances_Vector_uint_AS3push::TMethod TFunc_Instances_Vector_uint_AS3push::Method
    = &Instances::fl_vec::Vector_uint::AS3push;
template <> const TFunc_Instances_Vector_uint_AS3some::TMethod TFunc_Instances_Vector_uint_AS3some::Method
    = &Instances::fl_vec::Vector_uint::AS3some;
template <> const TFunc_Instances_Vector_uint_AS3unshift::TMethod TFunc_Instances_Vector_uint_AS3unshift::Method
    = &Instances::fl_vec::Vector_uint::AS3unshift;
template <> const TFunc_Instances_Vector_uint_AS3concat::TMethod TFunc_Instances_Vector_uint_AS3concat::Method
    = &Instances::fl_vec::Vector_uint::AS3concat;
template <> const TFunc_Instances_Vector_uint_AS3filter::TMethod TFunc_Instances_Vector_uint_AS3filter::Method
    = &Instances::fl_vec::Vector_uint::AS3filter;
template <> const TFunc_Instances_Vector_uint_AS3pop::TMethod TFunc_Instances_Vector_uint_AS3pop::Method
    = &Instances::fl_vec::Vector_uint::AS3pop;
template <> const TFunc_Instances_Vector_uint_AS3reverse::TMethod TFunc_Instances_Vector_uint_AS3reverse::Method
    = &Instances::fl_vec::Vector_uint::AS3reverse;
template <> const TFunc_Instances_Vector_uint_AS3shift::TMethod TFunc_Instances_Vector_uint_AS3shift::Method
    = &Instances::fl_vec::Vector_uint::AS3shift;
template <> const TFunc_Instances_Vector_uint_AS3slice::TMethod TFunc_Instances_Vector_uint_AS3slice::Method
    = &Instances::fl_vec::Vector_uint::AS3slice;
template <> const TFunc_Instances_Vector_uint_AS3sort::TMethod TFunc_Instances_Vector_uint_AS3sort::Method
    = &Instances::fl_vec::Vector_uint::AS3sort;
template <> const TFunc_Instances_Vector_uint_AS3splice::TMethod TFunc_Instances_Vector_uint_AS3splice::Method
    = &Instances::fl_vec::Vector_uint::AS3splice;
template <> const TFunc_Instances_Vector_uint_AS3indexOf::TMethod TFunc_Instances_Vector_uint_AS3indexOf::Method
    = &Instances::fl_vec::Vector_uint::AS3indexOf;
template <> const TFunc_Instances_Vector_uint_AS3lastIndexOf::TMethod TFunc_Instances_Vector_uint_AS3lastIndexOf::Method
    = &Instances::fl_vec::Vector_uint::AS3lastIndexOf;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

Vector_uint::Vector_uint(InstanceTraits::Traits &t) : Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

void Vector_uint::lengthGet(unsigned long &result) {
    result = V.GetSize();
}

void Vector_uint::lengthSet(const Value &result, unsigned long value) {
    V.Resize(value);
}

void Vector_uint::fixedSet(const Value &result, bool value) {
    V.SetFixed(value);
}

void Vector_uint::fixedGet(bool &result) {
    result = V.GetFixed();
}

void Vector_uint::AS3toString(ASString &result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Vector_uint::AS3toLocaleString(ASString &result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Vector_uint::AS3join(ASString &result, const ASString &sep) {
    result = V.ToString(sep);
}

void Vector_uint::AS3every(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Every(arValue2, arValue3, *this);
}

void Vector_uint::AS3forEach(const Value &result, const Value &arValue2, const Value &arValue3) {
    V.ArrayBase::ForEach(arValue2, arValue3, *this);
}

void Vector_uint::AS3map(SPtr<Vector_uint> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Map(arSPtr, arValue, arValue2, this);
}

void Vector_uint::AS3push(Value &result, unsigned argc, const Value *const argv) {
    V.PushBack(argc, argv, GetEnclosedClassTraits());
    result.SetUInt32(V.GetSize());
}

void Vector_uint::AS3some(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Some(arValue2, arValue3, *this);
}

void Vector_uint::AS3unshift(Value &result, unsigned argc, const Value *const argv) {
    V.Unshift(argc, argv, GetEnclosedClassTraits());
    result.SetUInt32(V.GetSize());
}

void Vector_uint::AS3concat(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Concat(arValue, auiValue, aValueconstconst, *this);
}

void Vector_uint::AS3filter(SPtr<Vector_uint> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Filter(arSPtr, arValue, arValue2, *this);
}

void Vector_uint::AS3pop(unsigned long &result) {
    V.Pop(result);
}

void Vector_uint::AS3reverse(SPtr<Vector_uint> &result) {
    V.Reverse();
    result = this;
}

void Vector_uint::AS3shift(unsigned long &result) {
    V.Shift(result);
}

void Vector_uint::AS3slice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Slice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_uint::AS3sort(SPtr<Vector_uint> &arSPtr, const Value &arValue) {
    V.Sort(arSPtr, arValue, *this);
}

void Vector_uint::AS3splice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Splice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_uint::AS3indexOf(long &result, unsigned long value, long from) {
    V.IndexOf(result, value, from);
}

void Vector_uint::AS3lastIndexOf(long &result, unsigned long value, long from) {
    V.LastIndexOf(result, value, from);
}

void Vector_uint::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc > 0) {
        UInt32 length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }
    if (argc > 1)
        V.SetFixed(argv[1].Convert2Boolean());
}

void Vector_uint::GetNextPropertyName(Value &name, GlobalSlotIndex ind) const {
    if (ind.Get() == 0)
        name.SetUndefined();
    else
        name.SetUInt32(AbsoluteIndex(ind).Get());
}

GlobalSlotIndex Vector_uint::GetNextDynPropIndex(GlobalSlotIndex ind) const {
    GlobalSlotIndex result(0);
    const AbsoluteIndex next = V.GetNextArrayIndex(AbsoluteIndex(ind));
    if (next.IsValid())
        result = GlobalSlotIndex(next);
    return result;
}

CheckResult Vector_uint::SetProperty(const Multiname &prop_name, const Value &value) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return V.Set(ind, value, GetEnclosedClassTraits());
    return fl::Object::SetProperty(prop_name, value);
}

CheckResult Vector_uint::GetProperty(const Multiname &prop_name, Value &value) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < V.GetSize()) {
            Get(ind, value);
            return true;
        }
        GetVM().ThrowRangeError(VM::Error(VM::eOutOfRangeError, GetVM()));
        return false;
    }
    return fl::Object::GetProperty(prop_name, value);
}

void Vector_uint::GetDynamicProperty(AbsoluteIndex ind, Value &value) {
    V.GetValue(static_cast<UInt32>(ind.Get()), value);
}

CheckResult Vector_uint::DeleteProperty(const Multiname &prop_name) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return V.RemoveAt(ind);
    return fl::Object::DeleteProperty(prop_name);
}

bool Vector_uint::HasProperty(const Multiname &prop_name, bool check_prototype) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return ind < V.GetSize();
    return fl::Object::HasProperty(prop_name, check_prototype);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_vec {

const TypeInfo *Vector_uint::tit[43] = {
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    &AS3::fl::BooleanTI, NULL, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    NULL,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    NULL,
    &AS3::fl::uintTI,
    NULL,
    NULL, NULL,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::int_TI, &AS3::fl::uintTI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::uintTI, &AS3::fl::int_TI,
};

const Abc::ConstValue Vector_uint::dva[2] = {
    {Abc::CONSTANT_Utf8, 1}, {Abc::CONSTANT_Int, 1},
};

const ThunkInfo Vector_uint::ti[23] = {
    {TFunc_Instances_Vector_uint_lengthGet::Func, &Vector_uint::tit[0], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_lengthSet::Func, &Vector_uint::tit[1], "length", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_fixedSet::Func, &Vector_uint::tit[3], "fixed", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_fixedGet::Func, &Vector_uint::tit[5], "fixed", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3toString::Func, &Vector_uint::tit[6], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3toLocaleString::Func, &Vector_uint::tit[7], "toLocaleString", NS_AS3, Abc::NS_Public, CT_Method, 0,
     0, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3join::Func, &Vector_uint::tit[8], "join", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 1,
     &Vector_uint::dva[0]},
    {TFunc_Instances_Vector_uint_AS3every::Func, &Vector_uint::tit[10], "every", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3forEach::Func, &Vector_uint::tit[13], "forEach", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3map::Func, &Vector_uint::tit[16], "map", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3push::Func, &Vector_uint::tit[19], "push", NS_AS3, Abc::NS_Public, CT_Method, 0, SF_AS3_VARARGNUM, 1,
     0, NULL},
    {TFunc_Instances_Vector_uint_AS3some::Func, &Vector_uint::tit[20], "some", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3unshift::Func, &Vector_uint::tit[23], "unshift", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3concat::Func, &Vector_uint::tit[24], "concat", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3filter::Func, &Vector_uint::tit[25], "filter", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3pop::Func, &Vector_uint::tit[28], "pop", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3reverse::Func, &Vector_uint::tit[29], "reverse", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3shift::Func, &Vector_uint::tit[30], "shift", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3slice::Func, &Vector_uint::tit[31], "slice", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3sort::Func, &Vector_uint::tit[32], "sort", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3splice::Func, &Vector_uint::tit[34], "splice", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3indexOf::Func, &Vector_uint::tit[37], "indexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_uint_AS3lastIndexOf::Func, &Vector_uint::tit[40], "lastIndexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0,
     1, &Vector_uint::dva[1]},
};

Vector_uint::Vector_uint(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetArrayLike(true);
}

void Vector_uint::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Vector_uint &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec {

Vector_uint::Vector_uint(ClassTraits::Traits &t) : Class(t) {}

void Vector_uint::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    if (argc == 1) {
        const Value &arg = argv[0];
        if (arg.IsNullOrUndefined()) {
            result.Assign(arg);
            return;
        }

        const ClassTraits::Traits &tr = GetClassTraits();
        InstanceTraits::Traits &itr = tr.GetInstanceTraits();
        if (&GetVM().GetValueTraits(arg) == &itr) {
            result.Assign(arg);
            return;
        }

        SPtr<Instances::fl_vec::Vector_uint> vector = InstanceTraits::fl_vec::Vector_uint::MakeInstance(static_cast<InstanceTraits::fl_vec::Vector_uint &>(itr));
        if (vector->AppendCoerce(arg))
            result.Assign(vector);
        else
            GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        return;
    }
    GetVM().ThrowRangeError(VM::Error(VM::eCoerceArgumentCountError, GetVM()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec {

Vector_uint::Vector_uint(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Vector_uint::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Vector_uint(vm, AS3::fl_vec::Vector_uintCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_vec::Vector_uintCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_vec {

const TypeInfo Vector_uintTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final,
    sizeof(ClassTraits::fl_vec::Vector_uint::InstanceType),
    0, 0, 23, 0,
    "Vector$uint", "__AS3__.vec", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo Vector_uintCI = {
    &Vector_uintTI,
    ClassTraits::fl_vec::Vector_uint::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_vec::Vector_uint::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
ASString GetMethodDefArg<Instances::fl_vec::Vector_double, 6, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString(",", 1);
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_double, 7, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_double, 9, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_double, 11, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_double, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
long GetMethodDefArg<Instances::fl_vec::Vector_double, 22, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_lengthGet, unsigned long>
    TFunc_Instances_Vector_double_lengthGet;
typedef ThunkFunc1<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_lengthSet, const Value, unsigned long>
    TFunc_Instances_Vector_double_lengthSet;
typedef ThunkFunc1<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_fixedSet, const Value, bool>
    TFunc_Instances_Vector_double_fixedSet;
typedef ThunkFunc0<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_fixedGet, bool>
    TFunc_Instances_Vector_double_fixedGet;
typedef ThunkFunc0<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3toString, ASString>
    TFunc_Instances_Vector_double_AS3toString;
typedef ThunkFunc0<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3toLocaleString, ASString>
    TFunc_Instances_Vector_double_AS3toLocaleString;
typedef ThunkFunc1<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3join, ASString, const ASString &>
    TFunc_Instances_Vector_double_AS3join;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3every, bool, const Value &, const Value &>
    TFunc_Instances_Vector_double_AS3every;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3forEach, const Value, const Value &,
                    const Value &> TFunc_Instances_Vector_double_AS3forEach;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3map,
                    SPtr<Instances::fl_vec::Vector_double>, const Value &, const Value &> TFunc_Instances_Vector_double_AS3map;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3push, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_double_AS3push;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3some, bool, const Value &, const Value &>
    TFunc_Instances_Vector_double_AS3some;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3unshift, Value, unsigned int,
                    const Value *> TFunc_Instances_Vector_double_AS3unshift;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3concat, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_double_AS3concat;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3filter,
                    SPtr<Instances::fl_vec::Vector_double>, const Value &, const Value &> TFunc_Instances_Vector_double_AS3filter;
typedef ThunkFunc0<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3pop, double>
    TFunc_Instances_Vector_double_AS3pop;
typedef ThunkFunc0<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3reverse,
                    SPtr<Instances::fl_vec::Vector_double>> TFunc_Instances_Vector_double_AS3reverse;
typedef ThunkFunc0<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3shift, double>
    TFunc_Instances_Vector_double_AS3shift;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3slice, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_double_AS3slice;
typedef ThunkFunc1<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3sort,
                    SPtr<Instances::fl_vec::Vector_double>, const Value &> TFunc_Instances_Vector_double_AS3sort;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3splice, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_double_AS3splice;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3indexOf, long, double, long>
    TFunc_Instances_Vector_double_AS3indexOf;
typedef ThunkFunc2<Instances::fl_vec::Vector_double, Instances::fl_vec::Vector_double::mid_AS3lastIndexOf, long, double, long>
    TFunc_Instances_Vector_double_AS3lastIndexOf;

template <> const TFunc_Instances_Vector_double_lengthGet::TMethod TFunc_Instances_Vector_double_lengthGet::Method
    = &Instances::fl_vec::Vector_double::lengthGet;
template <> const TFunc_Instances_Vector_double_lengthSet::TMethod TFunc_Instances_Vector_double_lengthSet::Method
    = &Instances::fl_vec::Vector_double::lengthSet;
template <> const TFunc_Instances_Vector_double_fixedSet::TMethod TFunc_Instances_Vector_double_fixedSet::Method
    = &Instances::fl_vec::Vector_double::fixedSet;
template <> const TFunc_Instances_Vector_double_fixedGet::TMethod TFunc_Instances_Vector_double_fixedGet::Method
    = &Instances::fl_vec::Vector_double::fixedGet;
template <> const TFunc_Instances_Vector_double_AS3toString::TMethod TFunc_Instances_Vector_double_AS3toString::Method
    = &Instances::fl_vec::Vector_double::AS3toString;
template <> const TFunc_Instances_Vector_double_AS3toLocaleString::TMethod TFunc_Instances_Vector_double_AS3toLocaleString::Method
    = &Instances::fl_vec::Vector_double::AS3toLocaleString;
template <> const TFunc_Instances_Vector_double_AS3join::TMethod TFunc_Instances_Vector_double_AS3join::Method
    = &Instances::fl_vec::Vector_double::AS3join;
template <> const TFunc_Instances_Vector_double_AS3every::TMethod TFunc_Instances_Vector_double_AS3every::Method
    = &Instances::fl_vec::Vector_double::AS3every;
template <> const TFunc_Instances_Vector_double_AS3forEach::TMethod TFunc_Instances_Vector_double_AS3forEach::Method
    = &Instances::fl_vec::Vector_double::AS3forEach;
template <> const TFunc_Instances_Vector_double_AS3map::TMethod TFunc_Instances_Vector_double_AS3map::Method
    = &Instances::fl_vec::Vector_double::AS3map;
template <> const TFunc_Instances_Vector_double_AS3push::TMethod TFunc_Instances_Vector_double_AS3push::Method
    = &Instances::fl_vec::Vector_double::AS3push;
template <> const TFunc_Instances_Vector_double_AS3some::TMethod TFunc_Instances_Vector_double_AS3some::Method
    = &Instances::fl_vec::Vector_double::AS3some;
template <> const TFunc_Instances_Vector_double_AS3unshift::TMethod TFunc_Instances_Vector_double_AS3unshift::Method
    = &Instances::fl_vec::Vector_double::AS3unshift;
template <> const TFunc_Instances_Vector_double_AS3concat::TMethod TFunc_Instances_Vector_double_AS3concat::Method
    = &Instances::fl_vec::Vector_double::AS3concat;
template <> const TFunc_Instances_Vector_double_AS3filter::TMethod TFunc_Instances_Vector_double_AS3filter::Method
    = &Instances::fl_vec::Vector_double::AS3filter;
template <> const TFunc_Instances_Vector_double_AS3pop::TMethod TFunc_Instances_Vector_double_AS3pop::Method
    = &Instances::fl_vec::Vector_double::AS3pop;
template <> const TFunc_Instances_Vector_double_AS3reverse::TMethod TFunc_Instances_Vector_double_AS3reverse::Method
    = &Instances::fl_vec::Vector_double::AS3reverse;
template <> const TFunc_Instances_Vector_double_AS3shift::TMethod TFunc_Instances_Vector_double_AS3shift::Method
    = &Instances::fl_vec::Vector_double::AS3shift;
template <> const TFunc_Instances_Vector_double_AS3slice::TMethod TFunc_Instances_Vector_double_AS3slice::Method
    = &Instances::fl_vec::Vector_double::AS3slice;
template <> const TFunc_Instances_Vector_double_AS3sort::TMethod TFunc_Instances_Vector_double_AS3sort::Method
    = &Instances::fl_vec::Vector_double::AS3sort;
template <> const TFunc_Instances_Vector_double_AS3splice::TMethod TFunc_Instances_Vector_double_AS3splice::Method
    = &Instances::fl_vec::Vector_double::AS3splice;
template <> const TFunc_Instances_Vector_double_AS3indexOf::TMethod TFunc_Instances_Vector_double_AS3indexOf::Method
    = &Instances::fl_vec::Vector_double::AS3indexOf;
template <> const TFunc_Instances_Vector_double_AS3lastIndexOf::TMethod TFunc_Instances_Vector_double_AS3lastIndexOf::Method
    = &Instances::fl_vec::Vector_double::AS3lastIndexOf;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

Vector_double::Vector_double(InstanceTraits::Traits &t) : Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

void Vector_double::lengthGet(unsigned long &result) {
    result = V.GetSize();
}

void Vector_double::lengthSet(const Value &result, unsigned long value) {
    V.Resize(value);
}

void Vector_double::fixedSet(const Value &result, bool value) {
    V.SetFixed(value);
}

void Vector_double::fixedGet(bool &result) {
    result = V.GetFixed();
}

void Vector_double::AS3toString(ASString &result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Vector_double::AS3toLocaleString(ASString &result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Vector_double::AS3join(ASString &result, const ASString &sep) {
    result = V.ToString(sep);
}

void Vector_double::AS3every(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Every(arValue2, arValue3, *this);
}

void Vector_double::AS3forEach(const Value &result, const Value &arValue2, const Value &arValue3) {
    V.ArrayBase::ForEach(arValue2, arValue3, *this);
}

void Vector_double::AS3map(SPtr<Vector_double> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Map(arSPtr, arValue, arValue2, this);
}

void Vector_double::AS3push(Value &result, unsigned argc, const Value *const argv) {
    V.PushBack(argc, argv, GetEnclosedClassTraits());
    result.SetUInt32(V.GetSize());
}

void Vector_double::AS3some(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Some(arValue2, arValue3, *this);
}

void Vector_double::AS3unshift(Value &result, unsigned argc, const Value *const argv) {
    V.Unshift(argc, argv, GetEnclosedClassTraits());
    result.SetUInt32(V.GetSize());
}

void Vector_double::AS3concat(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Concat(arValue, auiValue, aValueconstconst, *this);
}

void Vector_double::AS3filter(SPtr<Vector_double> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Filter(arSPtr, arValue, arValue2, *this);
}

void Vector_double::AS3pop(double &result) {
    V.Pop(result);
}

void Vector_double::AS3reverse(SPtr<Vector_double> &result) {
    V.Reverse();
    result = this;
}

void Vector_double::AS3shift(double &result) {
    V.Shift(result);
}

void Vector_double::AS3slice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Slice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_double::AS3sort(SPtr<Vector_double> &arSPtr, const Value &arValue) {
    V.Sort(arSPtr, arValue, *this);
}

void Vector_double::AS3splice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Splice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_double::AS3indexOf(long &result, double value, long from) {
    V.IndexOf(result, value, from);
}

void Vector_double::AS3lastIndexOf(long &result, double value, long from) {
    V.LastIndexOf(result, value, from);
}

void Vector_double::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc > 0) {
        UInt32 length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }
    if (argc > 1)
        V.SetFixed(argv[1].Convert2Boolean());
}

void Vector_double::GetNextPropertyName(Value &name, GlobalSlotIndex ind) const {
    if (ind.Get() == 0)
        name.SetUndefined();
    else
        name.SetUInt32(AbsoluteIndex(ind).Get());
}

GlobalSlotIndex Vector_double::GetNextDynPropIndex(GlobalSlotIndex ind) const {
    GlobalSlotIndex result(0);
    const AbsoluteIndex next = V.GetNextArrayIndex(AbsoluteIndex(ind));
    if (next.IsValid())
        result = GlobalSlotIndex(next);
    return result;
}

CheckResult Vector_double::SetProperty(const Multiname &prop_name, const Value &value) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return V.Set(ind, value, GetEnclosedClassTraits());
    return fl::Object::SetProperty(prop_name, value);
}

CheckResult Vector_double::GetProperty(const Multiname &prop_name, Value &value) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < V.GetSize()) {
            Get(ind, value);
            return true;
        }
        GetVM().ThrowRangeError(VM::Error(VM::eOutOfRangeError, GetVM()));
        return false;
    }
    return fl::Object::GetProperty(prop_name, value);
}

void Vector_double::GetDynamicProperty(AbsoluteIndex ind, Value &value) {
    V.GetValue(static_cast<UInt32>(ind.Get()), value);
}

CheckResult Vector_double::DeleteProperty(const Multiname &prop_name) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return V.RemoveAt(ind);
    return fl::Object::DeleteProperty(prop_name);
}

bool Vector_double::HasProperty(const Multiname &prop_name, bool check_prototype) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return ind < V.GetSize();
    return fl::Object::HasProperty(prop_name, check_prototype);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_vec {

const TypeInfo *Vector_double::tit[43] = {
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    &AS3::fl::BooleanTI, NULL, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    NULL,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    &AS3::fl::NumberTI,
    NULL,
    &AS3::fl::NumberTI,
    NULL,
    NULL, NULL,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::int_TI, &AS3::fl::NumberTI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::NumberTI, &AS3::fl::int_TI,
};

const Abc::ConstValue Vector_double::dva[2] = {
    {Abc::CONSTANT_Utf8, 1}, {Abc::CONSTANT_Int, 1},
};

const ThunkInfo Vector_double::ti[23] = {
    {TFunc_Instances_Vector_double_lengthGet::Func, &Vector_double::tit[0], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_double_lengthSet::Func, &Vector_double::tit[1], "length", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_double_fixedSet::Func, &Vector_double::tit[3], "fixed", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_double_fixedGet::Func, &Vector_double::tit[5], "fixed", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_double_AS3toString::Func, &Vector_double::tit[6], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Vector_double_AS3toLocaleString::Func, &Vector_double::tit[7], "toLocaleString", NS_AS3, Abc::NS_Public, CT_Method,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_double_AS3join::Func, &Vector_double::tit[8], "join", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 1,
     &Vector_double::dva[0]},
    {TFunc_Instances_Vector_double_AS3every::Func, &Vector_double::tit[10], "every", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_double_AS3forEach::Func, &Vector_double::tit[13], "forEach", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0,
     NULL},
    {TFunc_Instances_Vector_double_AS3map::Func, &Vector_double::tit[16], "map", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_double_AS3push::Func, &Vector_double::tit[19], "push", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_double_AS3some::Func, &Vector_double::tit[20], "some", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_double_AS3unshift::Func, &Vector_double::tit[23], "unshift", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_double_AS3concat::Func, &Vector_double::tit[24], "concat", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_double_AS3filter::Func, &Vector_double::tit[25], "filter", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_double_AS3pop::Func, &Vector_double::tit[28], "pop", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_double_AS3reverse::Func, &Vector_double::tit[29], "reverse", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Vector_double_AS3shift::Func, &Vector_double::tit[30], "shift", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_double_AS3slice::Func, &Vector_double::tit[31], "slice", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {TFunc_Instances_Vector_double_AS3sort::Func, &Vector_double::tit[32], "sort", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_double_AS3splice::Func, &Vector_double::tit[34], "splice", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_double_AS3indexOf::Func, &Vector_double::tit[37], "indexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0,
     NULL},
    {TFunc_Instances_Vector_double_AS3lastIndexOf::Func, &Vector_double::tit[40], "lastIndexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2,
     0, 1, &Vector_double::dva[1]},
};

Vector_double::Vector_double(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetArrayLike(true);
}

void Vector_double::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Vector_double &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec {

Vector_double::Vector_double(ClassTraits::Traits &t) : Class(t) {}

void Vector_double::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    if (argc == 1) {
        const Value &arg = argv[0];
        if (arg.IsNullOrUndefined()) {
            result.Assign(arg);
            return;
        }

        const ClassTraits::Traits &tr = GetClassTraits();
        InstanceTraits::Traits &itr = tr.GetInstanceTraits();
        if (&GetVM().GetValueTraits(arg) == &itr) {
            result.Assign(arg);
            return;
        }

        SPtr<Instances::fl_vec::Vector_double> vector = InstanceTraits::fl_vec::Vector_double::MakeInstance(static_cast<InstanceTraits::fl_vec::Vector_double &>(itr));
        if (vector->AppendCoerce(arg))
            result.Assign(vector);
        else
            GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        return;
    }
    GetVM().ThrowRangeError(VM::Error(VM::eCoerceArgumentCountError, GetVM()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec {

Vector_double::Vector_double(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Vector_double::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Vector_double(vm, AS3::fl_vec::Vector_doubleCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_vec::Vector_doubleCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_vec {

const TypeInfo Vector_doubleTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final,
    sizeof(ClassTraits::fl_vec::Vector_double::InstanceType),
    0, 0, 23, 0,
    "Vector$double", "__AS3__.vec", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo Vector_doubleCI = {
    &Vector_doubleTI,
    ClassTraits::fl_vec::Vector_double::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_vec::Vector_double::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
ASString GetMethodDefArg<Instances::fl_vec::Vector_String, 6, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString(",", 1);
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_String, 7, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_String, 8, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_String, 9, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_String, 11, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_String, 14, 1, const Value &>(StringManager &) {
    return Value::GetNull();
}

template <>
long GetMethodDefArg<Instances::fl_vec::Vector_String, 22, 1, long>(StringManager &) {
    return 0x7FFFFFFF;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_lengthGet, unsigned long>
    TFunc_Instances_Vector_String_lengthGet;
typedef ThunkFunc1<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_lengthSet, const Value, unsigned long>
    TFunc_Instances_Vector_String_lengthSet;
typedef ThunkFunc1<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_fixedSet, const Value, bool>
    TFunc_Instances_Vector_String_fixedSet;
typedef ThunkFunc0<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_fixedGet, bool>
    TFunc_Instances_Vector_String_fixedGet;
typedef ThunkFunc0<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3toString, ASString>
    TFunc_Instances_Vector_String_AS3toString;
typedef ThunkFunc0<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3toLocaleString, ASString>
    TFunc_Instances_Vector_String_AS3toLocaleString;
typedef ThunkFunc1<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3join, ASString, const ASString &>
    TFunc_Instances_Vector_String_AS3join;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3every, bool, const Value &, const Value &>
    TFunc_Instances_Vector_String_AS3every;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3forEach, const Value, const Value &,
                    const Value &> TFunc_Instances_Vector_String_AS3forEach;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3map,
                    SPtr<Instances::fl_vec::Vector_String>, const Value &, const Value &> TFunc_Instances_Vector_String_AS3map;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3push, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_String_AS3push;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3some, bool, const Value &, const Value &>
    TFunc_Instances_Vector_String_AS3some;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3unshift, Value, unsigned int,
                    const Value *> TFunc_Instances_Vector_String_AS3unshift;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3concat, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_String_AS3concat;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3filter,
                    SPtr<Instances::fl_vec::Vector_String>, const Value &, const Value &> TFunc_Instances_Vector_String_AS3filter;
typedef ThunkFunc0<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3pop, ASString>
    TFunc_Instances_Vector_String_AS3pop;
typedef ThunkFunc0<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3reverse,
                    SPtr<Instances::fl_vec::Vector_String>> TFunc_Instances_Vector_String_AS3reverse;
typedef ThunkFunc0<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3shift, ASString>
    TFunc_Instances_Vector_String_AS3shift;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3slice, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_String_AS3slice;
typedef ThunkFunc1<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3sort,
                    SPtr<Instances::fl_vec::Vector_String>, const Value &> TFunc_Instances_Vector_String_AS3sort;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3splice, Value, unsigned int, const Value *>
    TFunc_Instances_Vector_String_AS3splice;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3indexOf, long, const ASString &, long>
    TFunc_Instances_Vector_String_AS3indexOf;
typedef ThunkFunc2<Instances::fl_vec::Vector_String, Instances::fl_vec::Vector_String::mid_AS3lastIndexOf, long, const ASString &, long>
    TFunc_Instances_Vector_String_AS3lastIndexOf;

template <> const TFunc_Instances_Vector_String_lengthGet::TMethod TFunc_Instances_Vector_String_lengthGet::Method
    = &Instances::fl_vec::Vector_String::lengthGet;
template <> const TFunc_Instances_Vector_String_lengthSet::TMethod TFunc_Instances_Vector_String_lengthSet::Method
    = &Instances::fl_vec::Vector_String::lengthSet;
template <> const TFunc_Instances_Vector_String_fixedSet::TMethod TFunc_Instances_Vector_String_fixedSet::Method
    = &Instances::fl_vec::Vector_String::fixedSet;
template <> const TFunc_Instances_Vector_String_fixedGet::TMethod TFunc_Instances_Vector_String_fixedGet::Method
    = &Instances::fl_vec::Vector_String::fixedGet;
template <> const TFunc_Instances_Vector_String_AS3toString::TMethod TFunc_Instances_Vector_String_AS3toString::Method
    = &Instances::fl_vec::Vector_String::AS3toString;
template <> const TFunc_Instances_Vector_String_AS3toLocaleString::TMethod TFunc_Instances_Vector_String_AS3toLocaleString::Method
    = &Instances::fl_vec::Vector_String::AS3toLocaleString;
template <> const TFunc_Instances_Vector_String_AS3join::TMethod TFunc_Instances_Vector_String_AS3join::Method
    = &Instances::fl_vec::Vector_String::AS3join;
template <> const TFunc_Instances_Vector_String_AS3every::TMethod TFunc_Instances_Vector_String_AS3every::Method
    = &Instances::fl_vec::Vector_String::AS3every;
template <> const TFunc_Instances_Vector_String_AS3forEach::TMethod TFunc_Instances_Vector_String_AS3forEach::Method
    = &Instances::fl_vec::Vector_String::AS3forEach;
template <> const TFunc_Instances_Vector_String_AS3map::TMethod TFunc_Instances_Vector_String_AS3map::Method
    = &Instances::fl_vec::Vector_String::AS3map;
template <> const TFunc_Instances_Vector_String_AS3push::TMethod TFunc_Instances_Vector_String_AS3push::Method
    = &Instances::fl_vec::Vector_String::AS3push;
template <> const TFunc_Instances_Vector_String_AS3some::TMethod TFunc_Instances_Vector_String_AS3some::Method
    = &Instances::fl_vec::Vector_String::AS3some;
template <> const TFunc_Instances_Vector_String_AS3unshift::TMethod TFunc_Instances_Vector_String_AS3unshift::Method
    = &Instances::fl_vec::Vector_String::AS3unshift;
template <> const TFunc_Instances_Vector_String_AS3concat::TMethod TFunc_Instances_Vector_String_AS3concat::Method
    = &Instances::fl_vec::Vector_String::AS3concat;
template <> const TFunc_Instances_Vector_String_AS3filter::TMethod TFunc_Instances_Vector_String_AS3filter::Method
    = &Instances::fl_vec::Vector_String::AS3filter;
template <> const TFunc_Instances_Vector_String_AS3pop::TMethod TFunc_Instances_Vector_String_AS3pop::Method
    = &Instances::fl_vec::Vector_String::AS3pop;
template <> const TFunc_Instances_Vector_String_AS3reverse::TMethod TFunc_Instances_Vector_String_AS3reverse::Method
    = &Instances::fl_vec::Vector_String::AS3reverse;
template <> const TFunc_Instances_Vector_String_AS3shift::TMethod TFunc_Instances_Vector_String_AS3shift::Method
    = &Instances::fl_vec::Vector_String::AS3shift;
template <> const TFunc_Instances_Vector_String_AS3slice::TMethod TFunc_Instances_Vector_String_AS3slice::Method
    = &Instances::fl_vec::Vector_String::AS3slice;
template <> const TFunc_Instances_Vector_String_AS3sort::TMethod TFunc_Instances_Vector_String_AS3sort::Method
    = &Instances::fl_vec::Vector_String::AS3sort;
template <> const TFunc_Instances_Vector_String_AS3splice::TMethod TFunc_Instances_Vector_String_AS3splice::Method
    = &Instances::fl_vec::Vector_String::AS3splice;
template <> const TFunc_Instances_Vector_String_AS3indexOf::TMethod TFunc_Instances_Vector_String_AS3indexOf::Method
    = &Instances::fl_vec::Vector_String::AS3indexOf;
template <> const TFunc_Instances_Vector_String_AS3lastIndexOf::TMethod TFunc_Instances_Vector_String_AS3lastIndexOf::Method
    = &Instances::fl_vec::Vector_String::AS3lastIndexOf;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

Vector_String::Vector_String(InstanceTraits::Traits &t) : Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

void Vector_String::lengthGet(unsigned long &result) {
    result = V.GetSize();
}

void Vector_String::lengthSet(const Value &result, unsigned long value) {
    V.Resize(value);
}

void Vector_String::fixedSet(const Value &result, bool value) {
    V.SetFixed(value);
}

void Vector_String::fixedGet(bool &result) {
    result = V.GetFixed();
}

void Vector_String::AS3toString(ASString &result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Vector_String::AS3toLocaleString(ASString &result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3Builtin_comma));
}

void Vector_String::AS3join(ASString &result, const ASString &sep) {
    result = V.ToString(sep);
}

void Vector_String::AS3every(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Every(arValue2, arValue3, *this);
}

void Vector_String::AS3forEach(const Value &result, const Value &arValue2, const Value &arValue3) {
    V.ArrayBase::ForEach(arValue2, arValue3, *this);
}

void Vector_String::AS3map(SPtr<Vector_String> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Map(arSPtr, arValue, arValue2, this);
}

void Vector_String::AS3push(Value &result, unsigned argc, const Value *const argv) {
    V.PushBack(argc, argv, GetEnclosedClassTraits());
    result.SetUInt32(V.GetSize());
}

void Vector_String::AS3some(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Some(arValue2, arValue3, *this);
}

void Vector_String::AS3unshift(Value &result, unsigned argc, const Value *const argv) {
    V.Unshift(argc, argv, GetEnclosedClassTraits());
    result.SetUInt32(V.GetSize());
}

void Vector_String::AS3concat(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Concat(arValue, auiValue, aValueconstconst, *this);
}

void Vector_String::AS3filter(SPtr<Vector_String> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Filter(arSPtr, arValue, arValue2, *this);
}

void Vector_String::AS3pop(ASString &result) {
    V.Pop(result);
}

void Vector_String::AS3reverse(SPtr<Vector_String> &result) {
    V.Reverse();
    result = this;
}

void Vector_String::AS3shift(ASString &result) {
    V.Shift(result);
}

void Vector_String::AS3slice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Slice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_String::AS3sort(SPtr<Vector_String> &arSPtr, const Value &arValue) {
    V.Sort(arSPtr, arValue, *this);
}

void Vector_String::AS3splice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Splice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_String::AS3indexOf(long &result, const ASString &value, long from) {
    V.IndexOf(result, value.GetNode(), from);
}

void Vector_String::AS3lastIndexOf(long &result, const ASString &value, long from) {
    V.LastIndexOf(result, value.GetNode(), from);
}

void Vector_String::AS3Constructor(unsigned argc, const Value *argv) {
    if (argc > 0) {
        UInt32 length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }
    if (argc > 1)
        V.SetFixed(argv[1].Convert2Boolean());
}

void Vector_String::GetNextPropertyName(Value &name, GlobalSlotIndex ind) const {
    if (ind.Get() == 0)
        name.SetUndefined();
    else
        name.SetUInt32(AbsoluteIndex(ind).Get());
}

GlobalSlotIndex Vector_String::GetNextDynPropIndex(GlobalSlotIndex ind) const {
    GlobalSlotIndex result(0);
    const AbsoluteIndex next = V.GetNextArrayIndex(AbsoluteIndex(ind));
    if (next.IsValid())
        result = GlobalSlotIndex(next);
    return result;
}

CheckResult Vector_String::SetProperty(const Multiname &prop_name, const Value &value) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return V.Set(ind, value, GetEnclosedClassTraits());
    return fl::Object::SetProperty(prop_name, value);
}

CheckResult Vector_String::GetProperty(const Multiname &prop_name, Value &value) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < V.GetSize()) {
            Get(ind, value);
            return true;
        }
        GetVM().ThrowRangeError(VM::Error(VM::eOutOfRangeError, GetVM()));
        return false;
    }
    return fl::Object::GetProperty(prop_name, value);
}

void Vector_String::GetDynamicProperty(AbsoluteIndex ind, Value &value) {
    V.GetValue(static_cast<UInt32>(ind.Get()), value);
}

CheckResult Vector_String::DeleteProperty(const Multiname &prop_name) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return V.RemoveAt(ind);
    return fl::Object::DeleteProperty(prop_name);
}

bool Vector_String::HasProperty(const Multiname &prop_name, bool check_prototype) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind))
        return ind < V.GetSize();
    return fl::Object::HasProperty(prop_name, check_prototype);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_vec {

const TypeInfo *Vector_String::tit[43] = {
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl::BooleanTI,
    &AS3::fl::BooleanTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI,
    &AS3::fl::StringTI, &AS3::fl::StringTI,
    &AS3::fl::BooleanTI, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    &AS3::fl::BooleanTI, NULL, &AS3::fl::ObjectTI,
    &AS3::fl::uintTI,
    NULL,
    NULL, &AS3::fl::FunctionTI, &AS3::fl::ObjectTI,
    &AS3::fl::StringTI,
    NULL,
    &AS3::fl::StringTI,
    NULL,
    NULL, NULL,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::int_TI, &AS3::fl::StringTI, &AS3::fl::int_TI,
    &AS3::fl::int_TI, &AS3::fl::StringTI, &AS3::fl::int_TI,
};

const Abc::ConstValue Vector_String::dva[2] = {
    {Abc::CONSTANT_Utf8, 1}, {Abc::CONSTANT_Int, 1},
};

const ThunkInfo Vector_String::ti[23] = {
    {TFunc_Instances_Vector_String_lengthGet::Func, &Vector_String::tit[0], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_String_lengthSet::Func, &Vector_String::tit[1], "length", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_String_fixedSet::Func, &Vector_String::tit[3], "fixed", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_String_fixedGet::Func, &Vector_String::tit[5], "fixed", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_String_AS3toString::Func, &Vector_String::tit[6], "toString", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Vector_String_AS3toLocaleString::Func, &Vector_String::tit[7], "toLocaleString", NS_AS3, Abc::NS_Public, CT_Method,
     0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_String_AS3join::Func, &Vector_String::tit[8], "join", NS_AS3, Abc::NS_Public, CT_Method, 0, 1, 0, 1,
     &Vector_String::dva[0]},
    {TFunc_Instances_Vector_String_AS3every::Func, &Vector_String::tit[10], "every", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_String_AS3forEach::Func, &Vector_String::tit[13], "forEach", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0,
     NULL},
    {TFunc_Instances_Vector_String_AS3map::Func, &Vector_String::tit[16], "map", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_String_AS3push::Func, &Vector_String::tit[19], "push", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_String_AS3some::Func, &Vector_String::tit[20], "some", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_String_AS3unshift::Func, &Vector_String::tit[23], "unshift", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_String_AS3concat::Func, &Vector_String::tit[24], "concat", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_String_AS3filter::Func, &Vector_String::tit[25], "filter", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector_String_AS3pop::Func, &Vector_String::tit[28], "pop", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_String_AS3reverse::Func, &Vector_String::tit[29], "reverse", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Vector_String_AS3shift::Func, &Vector_String::tit[30], "shift", NS_AS3, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector_String_AS3slice::Func, &Vector_String::tit[31], "slice", NS_AS3, Abc::NS_Public, CT_Method, 0, 2, 1, 0, NULL},
    {TFunc_Instances_Vector_String_AS3sort::Func, &Vector_String::tit[32], "sort", NS_AS3, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector_String_AS3splice::Func, &Vector_String::tit[34], "splice", NS_AS3, Abc::NS_Public, CT_Method, 0,
     SF_AS3_VARARGNUM, 1, 0, NULL},
    {TFunc_Instances_Vector_String_AS3indexOf::Func, &Vector_String::tit[37], "indexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2, 0, 0,
     NULL},
    {TFunc_Instances_Vector_String_AS3lastIndexOf::Func, &Vector_String::tit[40], "lastIndexOf", NS_AS3, Abc::NS_Public, CT_Method, 1, 2,
     0, 1, &Vector_String::dva[1]},
};

Vector_String::Vector_String(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {
    SetArrayLike(true);
}

void Vector_String::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Vector_String &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec {

Vector_String::Vector_String(ClassTraits::Traits &t) : Class(t) {}

void Vector_String::Call(const Value &_this, Value &result, unsigned argc, const Value *const argv) {
    if (argc == 1) {
        const Value &arg = argv[0];
        if (arg.IsNullOrUndefined()) {
            result.Assign(arg);
            return;
        }

        const ClassTraits::Traits &tr = GetClassTraits();
        InstanceTraits::Traits &itr = tr.GetInstanceTraits();
        if (&GetVM().GetValueTraits(arg) == &itr) {
            result.Assign(arg);
            return;
        }

        SPtr<Instances::fl_vec::Vector_String> vector = InstanceTraits::fl_vec::Vector_String::MakeInstance(static_cast<InstanceTraits::fl_vec::Vector_String &>(itr));
        if (vector->AppendCoerce(arg))
            result.Assign(vector);
        else
            GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        return;
    }
    GetVM().ThrowRangeError(VM::Error(VM::eCoerceArgumentCountError, GetVM()));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec {

Vector_String::Vector_String(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Vector_String::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Vector_String(vm, AS3::fl_vec::Vector_StringCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_vec::Vector_StringCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_vec {

const TypeInfo Vector_StringTI = {
    TypeInfo::CompileTime | TypeInfo::DynamicObject | TypeInfo::Final,
    sizeof(ClassTraits::fl_vec::Vector_String::InstanceType),
    0, 0, 23, 0,
    "Vector$String", "__AS3__.vec", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo Vector_StringCI = {
    &Vector_StringTI,
    ClassTraits::fl_vec::Vector_String::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_vec::Vector_String::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 {

ArrayBase::ArrayBase(VM &arVM) : Fixed(false), VMRef(arVM) {}

ArrayBase::~ArrayBase() {}

template <>
void VectorBase<Value>::Value2NumberCollector::operator()(unsigned long ind, const Value &v) {
    double number;
    if (!v.Convert2Number(number))
        return;
    Pairs.PushBack(Pair<double, unsigned long>(number, ind));
}

template <>
void VectorBase<Ptr<ASStringNode> >::Value2NumberCollector::operator()(unsigned long ind, const Ptr<ASStringNode> &v) {
    double number;
    Value value(v.GetPtr());
    if (!value.Convert2Number(number))
        return;
    Pairs.PushBack(Pair<double, unsigned long>(number, ind));
}

template <>
void VectorBase<double>::Value2NumberCollector::operator()(unsigned long ind, const double &v) {
    Pairs.PushBack(Pair<double, unsigned long>(v, ind));
}

template <>
void VectorBase<unsigned long>::Value2NumberCollector::operator()(unsigned long ind, const unsigned long &v) {
    const double number = v;
    Pairs.PushBack(Pair<double, unsigned long>(number, ind));
}

template <>
void VectorBase<long>::Value2NumberCollector::operator()(unsigned long ind, const long &v) {
    const double number = v;
    Pairs.PushBack(Pair<double, unsigned long>(number, ind));
}

template <>
void VectorBase<Value>::Value2StrCollector::operator()(unsigned long ind, const Value &v) {
    ASString str = GetVM().GetStringManager().CreateEmptyString();
    if (!v.Convert2String(str))
        return;
    Pairs.PushBack(Pair<ASString, unsigned long>(str, ind));
}

template <>
void VectorBase<Ptr<ASStringNode> >::Value2StrCollector::operator()(unsigned long ind, const Ptr<ASStringNode> &v) {
    ASString str(v);
    Pairs.PushBack(Pair<ASString, unsigned long>(str, ind));
}

template <>
void VectorBase<double>::Value2StrCollector::operator()(unsigned long ind, const double &v) {
    ASString str = GetVM().GetStringManager().CreateEmptyString();
    if (!Value(v).Convert2String(str))
        return;
    Pairs.PushBack(Pair<ASString, unsigned long>(str, ind));
}

template <>
void VectorBase<unsigned long>::Value2StrCollector::operator()(unsigned long ind, const unsigned long &v) {
    ASString str = GetVM().GetStringManager().CreateEmptyString();
    if (!Value(v).Convert2String(str))
        return;
    Pairs.PushBack(Pair<ASString, unsigned long>(str, ind));
}

template <>
void VectorBase<long>::Value2StrCollector::operator()(unsigned long ind, const long &v) {
    ASString str = GetVM().GetStringManager().CreateEmptyString();
    if (!Value(v).Convert2String(str))
        return;
    Pairs.PushBack(Pair<ASString, unsigned long>(str, ind));
}

CheckResult ArrayBase::OfCorrectType(unsigned argc, const Value *const argv, const ClassTraits::Traits &tr) const {
    for (unsigned i = 0; i < argc; ++i) {
        const Value &v = argv[i];
        if (!tr.IsParentTypeOf(GetVM().GetClassTraits(v)))
            return false;
    }
    return true;
}

CheckResult ArrayBase::OfCorrectType(const Instances::fl::Array &other, const ClassTraits::Traits &tr) const {
    for (unsigned i = 0; i < other.GetSize(); ++i) {
        const Value &v = other.At(i);
        if (!tr.IsParentTypeOf(GetVM().GetClassTraits(v)))
            return false;
    }
    return true;
}

CheckResult ArrayBase::CheckFixed() const {
    if (Fixed)
        GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
    return !Fixed;
}

CheckResult ArrayBase::CheckCallable(const Value &v) const {
    if (!v.IsCallable()) {
        GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        return false;
    }
    return true;
}

CheckResult ArrayBase::CheckCoerce(const ClassTraits::Traits &tr, const Value &v, Value &result) const {
    if (!tr.Coerce(v, result)) {
        GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        return false;
    }
    return true;
}

ASString ArrayBase::ToString(const ASString &sep) const {
    StringBuffer buf(GetVM().GetMemoryHeap());
    const UInt32 size = GetArraySize();
    for (UInt32 i = 0; i < size; ++i) {
        if (i > 0)
            buf.AppendString(sep.ToCStr());

        Value v;
        GetValueUnsafe(i, v);
        if (!v.Convert2String(buf))
            break;
    }
    return GetStringManager().CreateString(buf.ToCStr(), buf.GetSize());
}

AbsoluteIndex ArrayBase::GetNextArrayIndex(AbsoluteIndex ind) const {
    const UInt32 size = GetArraySize();
    if (!ind.IsValid()) {
        if (size > 0)
            return 0;
    } else if (ind < UPInt(size - 1))
        return ind + UPInt(1);
    return -1;
}

void ArrayBase::Append(unsigned argc, const Value *const argv, const ClassTraits::Traits &tr) {
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    for (UPInt i = 0; i < argc; ++i)
        PushBackValueUnsafe(argv[i]);
}

void ArrayBase::Append(const Instances::fl::Array &other, const ClassTraits::Traits &tr) {
    if (!CheckFixed() || !CheckCorrectType(other, tr))
        return;
    for (UPInt i = 0; i < other.GetSize(); ++i)
        PushBackValueUnsafe(other.At(i));
}

void ArrayBase::AppendCoerce(const Instances::fl::Array &other, const ClassTraits::Traits &tr) {
    if (!CheckFixed())
        return;
    const UPInt size = other.GetSize();
    for (UPInt i = 0; i < size; ++i) {
        Value v;
        if (!CheckCoerce(tr, other.At(i), v))
            return;
        PushBackValueUnsafe(v);
    }
}

void ArrayBase::AppendCoerce(const ArrayBase &other, const ClassTraits::Traits &tr) {
    if (!CheckFixed())
        return;
    const UInt32 size = other.GetArraySize();
    for (UInt32 i = 0; i < size; ++i) {
        Value coerced;
        Value v;
        other.GetValueUnsafe(i, v);
        if (!CheckCoerce(tr, v, coerced))
            return;
        PushBackValueUnsafe(coerced);
    }
}

}}}  // namespace Scaleform::GFx::AS3
