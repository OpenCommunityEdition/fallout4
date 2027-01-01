#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec {

Vector::Vector(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 {

ArrayBase::ArrayBase(VM &arVM) : Fixed(false), VMRef(arVM) {}

ArrayBase::~ArrayBase() {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec {

Vector::Vector(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

void Vector_String::lengthGet(unsigned long &arValue) {
    arValue = V.GetSize();
}

void Vector_double::lengthGet(unsigned long &arValue) {
    arValue = V.GetSize();
}

void Vector_int::lengthGet(unsigned long &arValue) {
    arValue = V.GetSize();
}

void Vector_uint::lengthGet(unsigned long &arValue) {
    arValue = V.GetSize();
}

void Vector_object::lengthGet(unsigned long &arValue) {
    arValue = V.GetSize();
}

void Vector_String::lengthSet(const Value &arValue, unsigned long aiValue) {
    V.Resize(aiValue);
}

void Vector_double::lengthSet(const Value &arValue, unsigned long aiValue) {
    V.Resize(aiValue);
}

void Vector_object::lengthSet(const Value &arValue, unsigned long aiValue) {
    V.Resize(aiValue);
}

void Vector_String::fixedSet(const Value &arValue, bool abValue) {
    V.SetFixed(abValue);
}

void Vector_double::fixedSet(const Value &arValue, bool abValue) {
    V.SetFixed(abValue);
}

void Vector_int::fixedSet(const Value &arValue, bool abValue) {
    V.SetFixed(abValue);
}

void Vector_uint::fixedSet(const Value &arValue, bool abValue) {
    V.SetFixed(abValue);
}

void Vector_object::fixedSet(const Value &arValue, bool abValue) {
    V.SetFixed(abValue);
}

void Vector_String::fixedGet(bool &arValue) {
    arValue = V.GetFixed();
}

void Vector_double::fixedGet(bool &arValue) {
    arValue = V.GetFixed();
}

void Vector_int::fixedGet(bool &arValue) {
    arValue = V.GetFixed();
}

void Vector_uint::fixedGet(bool &arValue) {
    arValue = V.GetFixed();
}

void Vector_object::fixedGet(bool &arValue) {
    arValue = V.GetFixed();
}

void Vector_String::AS3every(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Every(arValue2, arValue3, *this);
}

void Vector_double::AS3every(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Every(arValue2, arValue3, *this);
}

void Vector_int::AS3every(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Every(arValue2, arValue3, *this);
}

void Vector_uint::AS3every(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Every(arValue2, arValue3, *this);
}

void Vector_object::AS3every(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Every(arValue2, arValue3, *this);
}

void Vector_String::AS3forEach(const Value &arValue, const Value &arValue2, const Value &arValue3) {
    V.ArrayBase::ForEach(arValue2, arValue3, *this);
}

void Vector_double::AS3forEach(const Value &arValue, const Value &arValue2, const Value &arValue3) {
    V.ArrayBase::ForEach(arValue2, arValue3, *this);
}

void Vector_int::AS3forEach(const Value &arValue, const Value &arValue2, const Value &arValue3) {
    V.ArrayBase::ForEach(arValue2, arValue3, *this);
}

void Vector_uint::AS3forEach(const Value &arValue, const Value &arValue2, const Value &arValue3) {
    V.ArrayBase::ForEach(arValue2, arValue3, *this);
}

void Vector_object::AS3forEach(const Value &arValue, const Value &arValue2, const Value &arValue3) {
    V.ArrayBase::ForEach(arValue2, arValue3, *this);
}

void Vector_String::AS3map(SPtr<Vector_String> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Map(arSPtr, arValue, arValue2, this);
}

void Vector_double::AS3map(SPtr<Vector_double> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Map(arSPtr, arValue, arValue2, this);
}

void Vector_int::AS3map(SPtr<Vector_int> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Map(arSPtr, arValue, arValue2, this);
}

void Vector_uint::AS3map(SPtr<Vector_uint> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Map(arSPtr, arValue, arValue2, this);
}

void Vector_object::AS3map(SPtr<Vector_object> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Map(arSPtr, arValue, arValue2, this);
}

void Vector_String::AS3some(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Some(arValue2, arValue3, *this);
}

void Vector_double::AS3some(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Some(arValue2, arValue3, *this);
}

void Vector_int::AS3some(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Some(arValue2, arValue3, *this);
}

void Vector_uint::AS3some(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Some(arValue2, arValue3, *this);
}

void Vector_object::AS3some(bool &arValue, const Value &arValue2, const Value &arValue3) {
    arValue = V.Some(arValue2, arValue3, *this);
}

void Vector_String::AS3concat(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Concat(arValue, auiValue, aValueconstconst, *this);
}

void Vector_double::AS3concat(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Concat(arValue, auiValue, aValueconstconst, *this);
}

void Vector_int::AS3concat(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Concat(arValue, auiValue, aValueconstconst, *this);
}

void Vector_uint::AS3concat(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Concat(arValue, auiValue, aValueconstconst, *this);
}

void Vector_object::AS3concat(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Concat(arValue, auiValue, aValueconstconst, *this);
}

void Vector_String::AS3filter(SPtr<Vector_String> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Filter(arSPtr, arValue, arValue2, *this);
}

void Vector_double::AS3filter(SPtr<Vector_double> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Filter(arSPtr, arValue, arValue2, *this);
}

void Vector_int::AS3filter(SPtr<Vector_int> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Filter(arSPtr, arValue, arValue2, *this);
}

void Vector_uint::AS3filter(SPtr<Vector_uint> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Filter(arSPtr, arValue, arValue2, *this);
}

void Vector_object::AS3filter(SPtr<Vector_object> &arSPtr, const Value &arValue, const Value &arValue2) {
    V.Filter(arSPtr, arValue, arValue2, *this);
}

void Vector_String::AS3pop(ASString &arASString) {
    V.Pop(arASString);
}

void Vector_object::AS3pop(Value &arValue) {
    V.Pop(arValue);
}

void Vector_String::AS3slice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Slice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_double::AS3slice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Slice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_int::AS3slice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Slice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_uint::AS3slice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Slice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_object::AS3slice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Slice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_String::AS3sort(SPtr<Vector_String> &arSPtr, const Value &arValue) {
    V.Sort(arSPtr, arValue, *this);
}

void Vector_double::AS3sort(SPtr<Vector_double> &arSPtr, const Value &arValue) {
    V.Sort(arSPtr, arValue, *this);
}

void Vector_int::AS3sort(SPtr<Vector_int> &arSPtr, const Value &arValue) {
    V.Sort(arSPtr, arValue, *this);
}

void Vector_uint::AS3sort(SPtr<Vector_uint> &arSPtr, const Value &arValue) {
    V.Sort(arSPtr, arValue, *this);
}

void Vector_object::AS3sort(SPtr<Vector_object> &arSPtr, const Value &arValue) {
    V.Sort(arSPtr, arValue, *this);
}

void Vector_String::AS3splice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Splice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_double::AS3splice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Splice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_int::AS3splice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Splice(arValue, auiValue, aValueconstconst, *this);
}

void Vector_uint::AS3splice(Value &arValue, unsigned int auiValue, Value const *const aValueconstconst) {
    V.Splice(arValue, auiValue, aValueconstconst, *this);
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

void Vector_object::ForEachChild_GC(RefCountCollector<328> *apRefCountCollector,
                                    void (*apValue)(RefCountCollector<328> *, const RefCountBaseGC<328> **)) const {
    Object::ForEachChild_GC(apRefCountCollector, apValue);
    V.ForEachChild_GC(apRefCountCollector, apValue);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_vec {

Vector_String::Vector_String(ClassTraits::Traits &arTraits) : Class(arTraits) {}

Vector_double::Vector_double(ClassTraits::Traits &arTraits) : Class(arTraits) {}

Vector_int::Vector_int(ClassTraits::Traits &arTraits) : Class(arTraits) {}

Vector_uint::Vector_uint(ClassTraits::Traits &arTraits) : Class(arTraits) {}

Vector_object::Vector_object(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_vec

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_vec {

Vector_String::Vector_String(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

Vector_double::Vector_double(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

Vector_int::Vector_int(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

Vector_uint::Vector_uint(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

VMAbcFile *Vector_object::GetFilePtr() const {
    if (EnclosedClassTraits)
        return EnclosedClassTraits->GetFilePtr();
    return 0;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_vec
