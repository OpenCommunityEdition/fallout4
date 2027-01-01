#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_colortransform.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_perspectiveprojection.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_point.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_vector3d.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h"
#include "scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix4x4.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Matrix::invert(const Value &arValue) {
    Render::Matrix2x4<double> kMatrix2x4;
    kMatrix2x4.M[0][0] = a;
    kMatrix2x4.M[0][1] = c;
    kMatrix2x4.M[0][2] = 0.0;
    kMatrix2x4.M[0][3] = tx;
    kMatrix2x4.M[1][0] = b;
    kMatrix2x4.M[1][1] = d;
    kMatrix2x4.M[1][2] = 0.0;
    kMatrix2x4.M[1][3] = ty;
    Render::Matrix2x4<double> kMatrix2x42;
    kMatrix2x42.M[0][0] = a;
    kMatrix2x42.M[0][1] = c;
    kMatrix2x42.M[0][2] = 0.0;
    kMatrix2x42.M[0][3] = tx;
    kMatrix2x42.M[1][0] = b;
    kMatrix2x42.M[1][1] = d;
    kMatrix2x42.M[1][2] = 0.0;
    kMatrix2x42.M[1][3] = ty;
    kMatrix2x4.SetInverse(kMatrix2x42);
    a = kMatrix2x4.M[0][0];
    b = kMatrix2x4.M[1][0];
    c = kMatrix2x4.M[0][1];
    d = kMatrix2x4.M[1][1];
    tx = kMatrix2x4.M[0][3];
    ty = kMatrix2x4.M[1][3];
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_geom::ColorTransform, Instances::fl_geom::ColorTransform::mid_colorGet, unsigned long>
    TFunc_Instances_ColorTransform_colorGet;
typedef ThunkFunc1<Instances::fl_geom::ColorTransform, Instances::fl_geom::ColorTransform::mid_colorSet, const Value, unsigned long>
    TFunc_Instances_ColorTransform_colorSet;
typedef ThunkFunc1<Instances::fl_geom::ColorTransform, Instances::fl_geom::ColorTransform::mid_concat, const Value,
                    Instances::fl_geom::ColorTransform *> TFunc_Instances_ColorTransform_concat;
typedef ThunkFunc0<Instances::fl_geom::ColorTransform, Instances::fl_geom::ColorTransform::mid_toString, ASString>
    TFunc_Instances_ColorTransform_toString;

template <> const TFunc_Instances_ColorTransform_colorGet::TMethod TFunc_Instances_ColorTransform_colorGet::Method
    = &Instances::fl_geom::ColorTransform::colorGet;
template <> const TFunc_Instances_ColorTransform_colorSet::TMethod TFunc_Instances_ColorTransform_colorSet::Method
    = &Instances::fl_geom::ColorTransform::colorSet;
template <> const TFunc_Instances_ColorTransform_concat::TMethod TFunc_Instances_ColorTransform_concat::Method
    = &Instances::fl_geom::ColorTransform::concat;
template <> const TFunc_Instances_ColorTransform_toString::TMethod TFunc_Instances_ColorTransform_toString::Method
    = &Instances::fl_geom::ColorTransform::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

ColorTransform::ColorTransform(InstanceTraits::Traits &t) : Object(t) {
    redMultiplier = 1;
    greenMultiplier = 1;
    blueMultiplier = 1;
    alphaMultiplier = 1;
    redOffset = 0;
    greenOffset = 0;
    blueOffset = 0;
    alphaOffset = 0;
}

void ColorTransform::colorGet(unsigned long &result) {
    result = (static_cast<unsigned char>(static_cast<__int64>(redOffset)) << 8 | static_cast<unsigned char>(static_cast<__int64>(greenOffset))) << 8 | static_cast<unsigned char>(static_cast<__int64>(blueOffset));
}

void ColorTransform::concat(const Value &result, ColorTransform *apColorTransform) {
    redOffset = redMultiplier * apColorTransform->redOffset + redOffset;
    blueOffset = blueMultiplier * apColorTransform->blueOffset + blueOffset;
    greenOffset = greenMultiplier * apColorTransform->greenOffset + greenOffset;
    alphaOffset = alphaMultiplier * apColorTransform->alphaOffset + alphaOffset;
    redMultiplier *= apColorTransform->redMultiplier;
    greenMultiplier *= apColorTransform->greenMultiplier;
    blueMultiplier *= apColorTransform->blueMultiplier;
    alphaMultiplier *= apColorTransform->alphaMultiplier;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

void Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::AS3Constructor(unsigned int count, const Scaleform::GFx::AS3::Value *slots) {
    if (!count)
        return;
    unsigned int uiValue = const_cast<Value *>(slots)->Convert2Number(redMultiplier);
    if (!uiValue || count <= 1)
        return;
    uiValue = slots[1].Convert2Number(greenMultiplier);
    if (!uiValue || count <= 2)
        return;
    uiValue = slots[2].Convert2Number(blueMultiplier);
    if (!uiValue || count <= 3)
        return;
    uiValue = slots[3].Convert2Number(alphaMultiplier);
    if (!uiValue || count <= 4)
        return;
    uiValue = slots[4].Convert2Number(redOffset);
    if (!uiValue || count <= 5)
        return;
    uiValue = slots[5].Convert2Number(greenOffset);
    if (!uiValue || count <= 6)
        return;
    uiValue = slots[6].Convert2Number(blueOffset);
    if (!uiValue || count <= 7)
        return;
    uiValue = slots[7].Convert2Number(alphaOffset);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

const TypeInfo *ColorTransform::tit[6] = {
    &AS3::fl::uintTI,
    NULL, &AS3::fl::uintTI,
    NULL, &AS3::fl_geom::ColorTransformTI,
    &AS3::fl::StringTI,
};

const ThunkInfo ColorTransform::ti[4] = {
    {TFunc_Instances_ColorTransform_colorGet::Func, &ColorTransform::tit[0], "color", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_ColorTransform_colorSet::Func, &ColorTransform::tit[1], "color", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ColorTransform_concat::Func, &ColorTransform::tit[3], "concat", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_ColorTransform_toString::Func, &ColorTransform::tit[5], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

const MemberInfo ColorTransform::mi[8] = {
    {"alphaMultiplier", NULL, offsetof(Instances::fl_geom::ColorTransform, alphaMultiplier), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"alphaOffset", NULL, offsetof(Instances::fl_geom::ColorTransform, alphaOffset), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"blueMultiplier", NULL, offsetof(Instances::fl_geom::ColorTransform, blueMultiplier), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"blueOffset", NULL, offsetof(Instances::fl_geom::ColorTransform, blueOffset), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"greenMultiplier", NULL, offsetof(Instances::fl_geom::ColorTransform, greenMultiplier), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"greenOffset", NULL, offsetof(Instances::fl_geom::ColorTransform, greenOffset), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"redMultiplier", NULL, offsetof(Instances::fl_geom::ColorTransform, redMultiplier), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"redOffset", NULL, offsetof(Instances::fl_geom::ColorTransform, redOffset), Abc::NS_Public, SlotInfo::BT_Number, 0},
};

ColorTransform::ColorTransform(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void ColorTransform::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<ColorTransform &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

ColorTransform::ColorTransform(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> ColorTransform::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) ColorTransform(vm, AS3::fl_geom::ColorTransformCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_geom::ColorTransformCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

Scaleform::Render::Cxform Scaleform::GFx::AS3::ClassTraits::fl_geom::ColorTransform::GetCxformFromColorTransform(Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *src) {
    Scaleform::Render::Cxform kCxform;
    if (src) {
        kCxform.M[0][0] = src->redMultiplier;
        kCxform.M[0][1] = src->greenMultiplier;
        kCxform.M[0][2] = src->blueMultiplier;
        kCxform.M[0][3] = src->alphaMultiplier;
        kCxform.M[1][0] = src->redOffset;
        kCxform.M[1][1] = src->greenOffset;
        kCxform.M[1][2] = src->blueOffset;
        kCxform.M[1][3] = src->alphaOffset;
        kCxform.Normalize();
    }
    return kCxform;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_geom {

const TypeInfo ColorTransformTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_geom::ColorTransform::InstanceType),
    0, 0, 4, 8,
    "ColorTransform", "flash.geom", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo ColorTransformCI = {
    &ColorTransformTI,
    ClassTraits::fl_geom::ColorTransform::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_geom::ColorTransform::ti,
    InstanceTraits::fl_geom::ColorTransform::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_lengthGet, double> TFunc_Instances_Vector3D_lengthGet;
typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_lengthSquaredGet, double>
    TFunc_Instances_Vector3D_lengthSquaredGet;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_xSet, const Value, double> TFunc_Instances_Vector3D_xSet;
typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_xGet, double> TFunc_Instances_Vector3D_xGet;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_ySet, const Value, double> TFunc_Instances_Vector3D_ySet;
typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_yGet, double> TFunc_Instances_Vector3D_yGet;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_zSet, const Value, double> TFunc_Instances_Vector3D_zSet;
typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_zGet, double> TFunc_Instances_Vector3D_zGet;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_wSet, const Value, double> TFunc_Instances_Vector3D_wSet;
typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_wGet, double> TFunc_Instances_Vector3D_wGet;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_add, SPtr<Instances::fl_geom::Vector3D>,
                    Instances::fl_geom::Vector3D *> TFunc_Instances_Vector3D_add;
typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_clone, SPtr<Instances::fl_geom::Vector3D>>
    TFunc_Instances_Vector3D_clone;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_crossProduct, SPtr<Instances::fl_geom::Vector3D>,
                    Instances::fl_geom::Vector3D *> TFunc_Instances_Vector3D_crossProduct;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_decrementBy, const Value,
                    Instances::fl_geom::Vector3D *> TFunc_Instances_Vector3D_decrementBy;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_dotProduct, double, Instances::fl_geom::Vector3D *>
    TFunc_Instances_Vector3D_dotProduct;
typedef ThunkFunc2<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_equals, bool, Instances::fl_geom::Vector3D *, bool>
    TFunc_Instances_Vector3D_equals;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_incrementBy, const Value,
                    Instances::fl_geom::Vector3D *> TFunc_Instances_Vector3D_incrementBy;
typedef ThunkFunc3<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_nearEquals, bool, Instances::fl_geom::Vector3D *,
                    double, bool> TFunc_Instances_Vector3D_nearEquals;
typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_negate, const Value> TFunc_Instances_Vector3D_negate;
typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_normalize, double> TFunc_Instances_Vector3D_normalize;
typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_project, const Value> TFunc_Instances_Vector3D_project;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_scaleBy, const Value, double>
    TFunc_Instances_Vector3D_scaleBy;
typedef ThunkFunc1<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_subtract, SPtr<Instances::fl_geom::Vector3D>,
                    Instances::fl_geom::Vector3D *> TFunc_Instances_Vector3D_subtract;
typedef ThunkFunc0<Instances::fl_geom::Vector3D, Instances::fl_geom::Vector3D::mid_toString, ASString> TFunc_Instances_Vector3D_toString;

template <> const TFunc_Instances_Vector3D_lengthGet::TMethod TFunc_Instances_Vector3D_lengthGet::Method
    = &Instances::fl_geom::Vector3D::lengthGet;
template <> const TFunc_Instances_Vector3D_lengthSquaredGet::TMethod TFunc_Instances_Vector3D_lengthSquaredGet::Method
    = &Instances::fl_geom::Vector3D::lengthSquaredGet;
template <> const TFunc_Instances_Vector3D_xSet::TMethod TFunc_Instances_Vector3D_xSet::Method = &Instances::fl_geom::Vector3D::xSet;
template <> const TFunc_Instances_Vector3D_xGet::TMethod TFunc_Instances_Vector3D_xGet::Method = &Instances::fl_geom::Vector3D::xGet;
template <> const TFunc_Instances_Vector3D_ySet::TMethod TFunc_Instances_Vector3D_ySet::Method = &Instances::fl_geom::Vector3D::ySet;
template <> const TFunc_Instances_Vector3D_yGet::TMethod TFunc_Instances_Vector3D_yGet::Method = &Instances::fl_geom::Vector3D::yGet;
template <> const TFunc_Instances_Vector3D_zSet::TMethod TFunc_Instances_Vector3D_zSet::Method = &Instances::fl_geom::Vector3D::zSet;
template <> const TFunc_Instances_Vector3D_zGet::TMethod TFunc_Instances_Vector3D_zGet::Method = &Instances::fl_geom::Vector3D::zGet;
template <> const TFunc_Instances_Vector3D_wSet::TMethod TFunc_Instances_Vector3D_wSet::Method = &Instances::fl_geom::Vector3D::wSet;
template <> const TFunc_Instances_Vector3D_wGet::TMethod TFunc_Instances_Vector3D_wGet::Method = &Instances::fl_geom::Vector3D::wGet;
template <> const TFunc_Instances_Vector3D_add::TMethod TFunc_Instances_Vector3D_add::Method = &Instances::fl_geom::Vector3D::add;
template <> const TFunc_Instances_Vector3D_clone::TMethod TFunc_Instances_Vector3D_clone::Method = &Instances::fl_geom::Vector3D::clone;
template <> const TFunc_Instances_Vector3D_crossProduct::TMethod TFunc_Instances_Vector3D_crossProduct::Method
    = &Instances::fl_geom::Vector3D::crossProduct;
template <> const TFunc_Instances_Vector3D_decrementBy::TMethod TFunc_Instances_Vector3D_decrementBy::Method
    = &Instances::fl_geom::Vector3D::decrementBy;
template <> const TFunc_Instances_Vector3D_dotProduct::TMethod TFunc_Instances_Vector3D_dotProduct::Method
    = &Instances::fl_geom::Vector3D::dotProduct;
template <> const TFunc_Instances_Vector3D_equals::TMethod TFunc_Instances_Vector3D_equals::Method = &Instances::fl_geom::Vector3D::equals;
template <> const TFunc_Instances_Vector3D_incrementBy::TMethod TFunc_Instances_Vector3D_incrementBy::Method
    = &Instances::fl_geom::Vector3D::incrementBy;
template <> const TFunc_Instances_Vector3D_nearEquals::TMethod TFunc_Instances_Vector3D_nearEquals::Method
    = &Instances::fl_geom::Vector3D::nearEquals;
template <> const TFunc_Instances_Vector3D_negate::TMethod TFunc_Instances_Vector3D_negate::Method = &Instances::fl_geom::Vector3D::negate;
template <> const TFunc_Instances_Vector3D_normalize::TMethod TFunc_Instances_Vector3D_normalize::Method
    = &Instances::fl_geom::Vector3D::normalize;
template <> const TFunc_Instances_Vector3D_project::TMethod TFunc_Instances_Vector3D_project::Method
    = &Instances::fl_geom::Vector3D::project;
template <> const TFunc_Instances_Vector3D_scaleBy::TMethod TFunc_Instances_Vector3D_scaleBy::Method
    = &Instances::fl_geom::Vector3D::scaleBy;
template <> const TFunc_Instances_Vector3D_subtract::TMethod TFunc_Instances_Vector3D_subtract::Method
    = &Instances::fl_geom::Vector3D::subtract;
template <> const TFunc_Instances_Vector3D_toString::TMethod TFunc_Instances_Vector3D_toString::Method
    = &Instances::fl_geom::Vector3D::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

Vector3D::Vector3D(InstanceTraits::Traits &t) : Object(t), x(0), y(0), z(0), w(0) {}

void Vector3D::lengthGet(double &result) {
    result = sqrt(x * x + y * y + z * z);
}

void Vector3D::lengthSquaredGet(double &result) {
    result = x * x + y * y + z * z;
}

void Vector3D::xSet(const Value &result, double value) {
    x = value;
}

void Vector3D::xGet(double &result) {
    result = x;
}

void Vector3D::ySet(const Value &result, double value) {
    y = value;
}

void Vector3D::yGet(double &result) {
    result = y;
}

void Vector3D::zSet(const Value &result, double value) {
    z = value;
}

void Vector3D::zGet(double &result) {
    result = z;
}

void Vector3D::wSet(const Value &result, double value) {
    w = value;
}

void Vector3D::wGet(double &result) {
    result = w;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

void Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::equals(bool &result,
    Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *toCompare, bool allFour) {
    if (!toCompare) {
        GetTraits().GetVM().ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, GetTraits().GetVM()));
        return;
    }
    result = x == toCompare->x && y == toCompare->y && z == toCompare->z;
    if (allFour)
        result = result && w == toCompare->w;
}

void Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::negate(const Scaleform::GFx::AS3::Value &) {
    x = -x;
    y = -y;
    z = -z;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Vector3D::normalize(double &result) {
    double dSqrt = sqrt(x * x + y * y + z * z);
    result = dSqrt;
    x /= dSqrt;
    y /= result;
    z /= result;
}

void Vector3D::project(const Value &result) {
    x /= w;
    y /= w;
    z /= w;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

void Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::scaleBy(const Scaleform::GFx::AS3::Value &, double factor) {
    x *= factor;
    y *= factor;
    z *= factor;
}

void Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::AS3Constructor(unsigned int count, const Scaleform::GFx::AS3::Value *slots) {
    if (!count)
        return;
    unsigned int uiValue = const_cast<Value *>(slots)->Convert2Number(x);
    if (!uiValue || count <= 1)
        return;
    uiValue = slots[1].Convert2Number(y);
    if (!uiValue || count <= 2)
        return;
    uiValue = slots[2].Convert2Number(z);
    if (!uiValue || count <= 3)
        return;
    uiValue = slots[3].Convert2Number(w);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

const TypeInfo *Vector3D::tit[40] = {
    &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI,
    &AS3::fl_geom::Vector3DTI,
    &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI,
    NULL, &AS3::fl_geom::Vector3DTI,
    &AS3::fl::NumberTI, &AS3::fl_geom::Vector3DTI,
    &AS3::fl::BooleanTI, &AS3::fl_geom::Vector3DTI, &AS3::fl::BooleanTI,
    NULL, &AS3::fl_geom::Vector3DTI,
    &AS3::fl::BooleanTI, &AS3::fl_geom::Vector3DTI, &AS3::fl::NumberTI, &AS3::fl::BooleanTI,
    NULL,
    &AS3::fl::NumberTI,
    NULL,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI,
    &AS3::fl::StringTI,
};

const ThunkInfo Vector3D::ti[24] = {
    {TFunc_Instances_Vector3D_lengthGet::Func, &Vector3D::tit[0], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector3D_lengthSquaredGet::Func, &Vector3D::tit[1], "lengthSquared", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector3D_xSet::Func, &Vector3D::tit[2], "x", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_xGet::Func, &Vector3D::tit[4], "x", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector3D_ySet::Func, &Vector3D::tit[5], "y", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_yGet::Func, &Vector3D::tit[7], "y", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector3D_zSet::Func, &Vector3D::tit[8], "z", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_zGet::Func, &Vector3D::tit[10], "z", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector3D_wSet::Func, &Vector3D::tit[11], "w", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_wGet::Func, &Vector3D::tit[13], "w", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector3D_add::Func, &Vector3D::tit[14], "add", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_clone::Func, &Vector3D::tit[16], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector3D_crossProduct::Func, &Vector3D::tit[17], "crossProduct", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_decrementBy::Func, &Vector3D::tit[19], "decrementBy", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_dotProduct::Func, &Vector3D::tit[21], "dotProduct", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_equals::Func, &Vector3D::tit[23], "equals", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 0, NULL},
    {TFunc_Instances_Vector3D_incrementBy::Func, &Vector3D::tit[26], "incrementBy", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_nearEquals::Func, &Vector3D::tit[28], "nearEquals", NULL, Abc::NS_Public, CT_Method, 2, 3, 0, 0, NULL},
    {TFunc_Instances_Vector3D_negate::Func, &Vector3D::tit[32], "negate", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector3D_normalize::Func, &Vector3D::tit[33], "normalize", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector3D_project::Func, &Vector3D::tit[34], "project", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Vector3D_scaleBy::Func, &Vector3D::tit[35], "scaleBy", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_subtract::Func, &Vector3D::tit[37], "subtract", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Vector3D_toString::Func, &Vector3D::tit[39], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

Vector3D::Vector3D(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Vector3D::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Vector3D &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

void Scaleform::GFx::AS3::Classes::fl_geom::Vector3D::angleBetween(double &result, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *a,
    Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *b) {
    double ay = a->y;
    double ax = a->x;
    double az = a->z;
    double by = b->y;
    double bx = b->x;
    double bz = b->z;
    double dot = ay * by + ax * bx + az * bz;
    double lenA = sqrt(ay * ay + ax * ax + az * az);
    double lenB = sqrt(bx * bx + by * by + bz * bz);
    result = acos(dot / (lenA * lenB));
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom {

void Vector3D::distance(double &arValue, Instances::fl_geom::Vector3D *apVector3D, Instances::fl_geom::Vector3D *apVector3D2) {
    arValue = sqrt((apVector3D->x - apVector3D2->x) * (apVector3D->x - apVector3D2->x) + (apVector3D->y - apVector3D2->y) * (apVector3D->y - apVector3D2->y) + (apVector3D->z - apVector3D2->z) * (apVector3D->z - apVector3D2->z));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc2<Classes::fl_geom::Vector3D, Classes::fl_geom::Vector3D::mid_angleBetween, double, Instances::fl_geom::Vector3D *,
                    Instances::fl_geom::Vector3D *> TFunc_Classes_Vector3D_angleBetween;
typedef ThunkFunc2<Classes::fl_geom::Vector3D, Classes::fl_geom::Vector3D::mid_distance, double, Instances::fl_geom::Vector3D *,
                    Instances::fl_geom::Vector3D *> TFunc_Classes_Vector3D_distance;

template <> const TFunc_Classes_Vector3D_angleBetween::TMethod TFunc_Classes_Vector3D_angleBetween::Method
    = &Classes::fl_geom::Vector3D::angleBetween;
template <> const TFunc_Classes_Vector3D_distance::TMethod TFunc_Classes_Vector3D_distance::Method = &Classes::fl_geom::Vector3D::distance;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

const TypeInfo *Vector3D::tit[6] = {
    &AS3::fl::NumberTI, &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI,
    &AS3::fl::NumberTI, &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI,
};

const ThunkInfo Vector3D::ti[2] = {
    {TFunc_Classes_Vector3D_angleBetween::Func, &Vector3D::tit[0], "angleBetween", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_Vector3D_distance::Func, &Vector3D::tit[3], "distance", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
};

const MemberInfo Vector3D::mi[3] = {
    {"X_AXIS", NULL, offsetof(Classes::fl_geom::Vector3D, X_AXIS), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 1},
    {"Y_AXIS", NULL, offsetof(Classes::fl_geom::Vector3D, Y_AXIS), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 1},
    {"Z_AXIS", NULL, offsetof(Classes::fl_geom::Vector3D, Z_AXIS), Abc::NS_Public, SlotInfo::BT_ObjectCpp, 1},
};

Vector3D::Vector3D(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Vector3D::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Vector3D(vm, AS3::fl_geom::Vector3DCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_geom::Vector3DCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_geom {

const TypeInfo Vector3DTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_geom::Vector3D::InstanceType),
    2, 3, 24, 0,
    "Vector3D", "flash.geom", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo Vector3DCI = {
    &Vector3DTI,
    ClassTraits::fl_geom::Vector3D::MakeClassTraits,
    ClassTraits::fl_geom::Vector3D::ti,
    ClassTraits::fl_geom::Vector3D::mi,
    InstanceTraits::fl_geom::Vector3D::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
ASString GetMethodDefArg<Instances::fl_geom::Matrix3D, 10, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("eulerAngles", 11);
}

template <>
ASString GetMethodDefArg<Instances::fl_geom::Matrix3D, 21, 1, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("eulerAngles", 11);
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_determinantGet, double>
    TFunc_Instances_Matrix3D_determinantGet;
typedef ThunkFunc0<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_positionGet, SPtr<Instances::fl_geom::Vector3D>>
    TFunc_Instances_Matrix3D_positionGet;
typedef ThunkFunc1<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_positionSet, const Value,
                    Instances::fl_geom::Vector3D *> TFunc_Instances_Matrix3D_positionSet;
typedef ThunkFunc0<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_rawDataGet, SPtr<Instances::fl_vec::Vector_double>>
    TFunc_Instances_Matrix3D_rawDataGet;
typedef ThunkFunc1<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_rawDataSet, const Value,
                    Instances::fl_vec::Vector_double *> TFunc_Instances_Matrix3D_rawDataSet;
typedef ThunkFunc1<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_append, const Value, Instances::fl_geom::Matrix3D *>
    TFunc_Instances_Matrix3D_append;
typedef ThunkFunc3<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_appendRotation, const Value, double,
                    Instances::fl_geom::Vector3D *, Instances::fl_geom::Vector3D *> TFunc_Instances_Matrix3D_appendRotation;
typedef ThunkFunc3<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_appendScale, const Value, double, double, double>
    TFunc_Instances_Matrix3D_appendScale;
typedef ThunkFunc3<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_appendTranslation, const Value, double, double,
                    double> TFunc_Instances_Matrix3D_appendTranslation;
typedef ThunkFunc0<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_clone, SPtr<Instances::fl_geom::Matrix3D>>
    TFunc_Instances_Matrix3D_clone;
typedef ThunkFunc1<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_decompose, SPtr<Instances::fl_vec::Vector_object>,
                    const ASString &> TFunc_Instances_Matrix3D_decompose;
typedef ThunkFunc1<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_deltaTransformVector,
                    SPtr<Instances::fl_geom::Vector3D>, Instances::fl_geom::Vector3D *> TFunc_Instances_Matrix3D_deltaTransformVector;
typedef ThunkFunc0<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_identity, const Value> TFunc_Instances_Matrix3D_identity;
typedef ThunkFunc3<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_interpolate, SPtr<Instances::fl_geom::Matrix3D>,
                    Instances::fl_geom::Matrix3D *, Instances::fl_geom::Matrix3D *, double> TFunc_Instances_Matrix3D_interpolate;
typedef ThunkFunc2<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_interpolateTo, const Value,
                    Instances::fl_geom::Matrix3D *, double> TFunc_Instances_Matrix3D_interpolateTo;
typedef ThunkFunc0<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_invert, bool> TFunc_Instances_Matrix3D_invert;
typedef ThunkFunc3<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_pointAt, const Value, Instances::fl_geom::Vector3D *,
                    Instances::fl_geom::Vector3D *, Instances::fl_geom::Vector3D *> TFunc_Instances_Matrix3D_pointAt;
typedef ThunkFunc1<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_prepend, const Value, Instances::fl_geom::Matrix3D *>
    TFunc_Instances_Matrix3D_prepend;
typedef ThunkFunc3<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_prependRotation, const Value, double,
                    Instances::fl_geom::Vector3D *, Instances::fl_geom::Vector3D *> TFunc_Instances_Matrix3D_prependRotation;
typedef ThunkFunc3<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_prependScale, const Value, double, double, double>
    TFunc_Instances_Matrix3D_prependScale;
typedef ThunkFunc3<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_prependTranslation, const Value, double, double,
                    double> TFunc_Instances_Matrix3D_prependTranslation;
typedef ThunkFunc2<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_recompose, bool, Instances::fl_vec::Vector_object *,
                    const ASString &> TFunc_Instances_Matrix3D_recompose;
typedef ThunkFunc1<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_transformVector, SPtr<Instances::fl_geom::Vector3D>,
                    Instances::fl_geom::Vector3D *> TFunc_Instances_Matrix3D_transformVector;
typedef ThunkFunc2<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_transformVectors, const Value,
                    Instances::fl_vec::Vector_double *, Instances::fl_vec::Vector_double *> TFunc_Instances_Matrix3D_transformVectors;
typedef ThunkFunc0<Instances::fl_geom::Matrix3D, Instances::fl_geom::Matrix3D::mid_transpose, const Value>
    TFunc_Instances_Matrix3D_transpose;

template <> const TFunc_Instances_Matrix3D_determinantGet::TMethod TFunc_Instances_Matrix3D_determinantGet::Method
    = &Instances::fl_geom::Matrix3D::determinantGet;
template <> const TFunc_Instances_Matrix3D_positionGet::TMethod TFunc_Instances_Matrix3D_positionGet::Method
    = &Instances::fl_geom::Matrix3D::positionGet;
template <> const TFunc_Instances_Matrix3D_positionSet::TMethod TFunc_Instances_Matrix3D_positionSet::Method
    = &Instances::fl_geom::Matrix3D::positionSet;
template <> const TFunc_Instances_Matrix3D_rawDataGet::TMethod TFunc_Instances_Matrix3D_rawDataGet::Method
    = &Instances::fl_geom::Matrix3D::rawDataGet;
template <> const TFunc_Instances_Matrix3D_rawDataSet::TMethod TFunc_Instances_Matrix3D_rawDataSet::Method
    = &Instances::fl_geom::Matrix3D::rawDataSet;
template <> const TFunc_Instances_Matrix3D_append::TMethod TFunc_Instances_Matrix3D_append::Method = &Instances::fl_geom::Matrix3D::append;
template <> const TFunc_Instances_Matrix3D_appendRotation::TMethod TFunc_Instances_Matrix3D_appendRotation::Method
    = &Instances::fl_geom::Matrix3D::appendRotation;
template <> const TFunc_Instances_Matrix3D_appendScale::TMethod TFunc_Instances_Matrix3D_appendScale::Method
    = &Instances::fl_geom::Matrix3D::appendScale;
template <> const TFunc_Instances_Matrix3D_appendTranslation::TMethod TFunc_Instances_Matrix3D_appendTranslation::Method
    = &Instances::fl_geom::Matrix3D::appendTranslation;
template <> const TFunc_Instances_Matrix3D_clone::TMethod TFunc_Instances_Matrix3D_clone::Method = &Instances::fl_geom::Matrix3D::clone;
template <> const TFunc_Instances_Matrix3D_decompose::TMethod TFunc_Instances_Matrix3D_decompose::Method
    = &Instances::fl_geom::Matrix3D::decompose;
template <> const TFunc_Instances_Matrix3D_deltaTransformVector::TMethod TFunc_Instances_Matrix3D_deltaTransformVector::Method
    = &Instances::fl_geom::Matrix3D::deltaTransformVector;
template <> const TFunc_Instances_Matrix3D_identity::TMethod TFunc_Instances_Matrix3D_identity::Method
    = &Instances::fl_geom::Matrix3D::identity;
template <> const TFunc_Instances_Matrix3D_interpolate::TMethod TFunc_Instances_Matrix3D_interpolate::Method
    = &Instances::fl_geom::Matrix3D::interpolate;
template <> const TFunc_Instances_Matrix3D_interpolateTo::TMethod TFunc_Instances_Matrix3D_interpolateTo::Method
    = &Instances::fl_geom::Matrix3D::interpolateTo;
template <> const TFunc_Instances_Matrix3D_invert::TMethod TFunc_Instances_Matrix3D_invert::Method = &Instances::fl_geom::Matrix3D::invert;
template <> const TFunc_Instances_Matrix3D_pointAt::TMethod TFunc_Instances_Matrix3D_pointAt::Method
    = &Instances::fl_geom::Matrix3D::pointAt;
template <> const TFunc_Instances_Matrix3D_prepend::TMethod TFunc_Instances_Matrix3D_prepend::Method
    = &Instances::fl_geom::Matrix3D::prepend;
template <> const TFunc_Instances_Matrix3D_prependRotation::TMethod TFunc_Instances_Matrix3D_prependRotation::Method
    = &Instances::fl_geom::Matrix3D::prependRotation;
template <> const TFunc_Instances_Matrix3D_prependScale::TMethod TFunc_Instances_Matrix3D_prependScale::Method
    = &Instances::fl_geom::Matrix3D::prependScale;
template <> const TFunc_Instances_Matrix3D_prependTranslation::TMethod TFunc_Instances_Matrix3D_prependTranslation::Method
    = &Instances::fl_geom::Matrix3D::prependTranslation;
template <> const TFunc_Instances_Matrix3D_recompose::TMethod TFunc_Instances_Matrix3D_recompose::Method
    = &Instances::fl_geom::Matrix3D::recompose;
template <> const TFunc_Instances_Matrix3D_transformVector::TMethod TFunc_Instances_Matrix3D_transformVector::Method
    = &Instances::fl_geom::Matrix3D::transformVector;
template <> const TFunc_Instances_Matrix3D_transformVectors::TMethod TFunc_Instances_Matrix3D_transformVectors::Method
    = &Instances::fl_geom::Matrix3D::transformVectors;
template <> const TFunc_Instances_Matrix3D_transpose::TMethod TFunc_Instances_Matrix3D_transpose::Method
    = &Instances::fl_geom::Matrix3D::transpose;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Matrix3D::determinantGet(double &result) {
    result = mat4.GetDeterminant();
}

SPtr<Vector3D> Matrix3D::positionGet() {
    SPtr<Vector3D> result;
    positionGet(result);
    return result;
}

SPtr<fl_vec::Vector_double> Matrix3D::rawDataGet() {
    SPtr<fl_vec::Vector_double> result;
    rawDataGet(result);
    return result;
}

SPtr<Vector3D> Matrix3D::deltaTransformVector(Vector3D *value) {
    SPtr<Vector3D> result;
    deltaTransformVector(result, value);
    return result;
}

SPtr<Vector3D> Matrix3D::transformVector(Vector3D *value) {
    SPtr<Vector3D> result;
    transformVector(result, value);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

Scaleform::Render::Matrix4x4<float> Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::GetMatrix3DF() const {
    Scaleform::Render::Matrix4x4<float> kMatrix4x;
    for (int i = 0; i < 16; ++i)
        kMatrix4x.Data()[i] = mat4.Data()[i];
    return kMatrix4x;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

const TypeInfo *Matrix3D::tit[62] = {
    &AS3::fl::NumberTI,
    &AS3::fl_geom::Vector3DTI,
    NULL, &AS3::fl_geom::Vector3DTI,
    NULL,
    NULL, NULL,
    NULL, &AS3::fl_geom::Matrix3DTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl_geom::Matrix3DTI,
    NULL, &AS3::fl::StringTI,
    &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI,
    NULL,
    &AS3::fl_geom::Matrix3DTI, &AS3::fl_geom::Matrix3DTI, &AS3::fl_geom::Matrix3DTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl_geom::Matrix3DTI, &AS3::fl::NumberTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI,
    NULL, &AS3::fl_geom::Matrix3DTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::BooleanTI, NULL, &AS3::fl::StringTI,
    &AS3::fl_geom::Vector3DTI, &AS3::fl_geom::Vector3DTI,
    NULL, NULL, NULL,
    NULL,
};

const Abc::ConstValue Matrix3D::dva[2] = {
    {Abc::CONSTANT_Utf8, 9}, {Abc::CONSTANT_Utf8, 9},
};

const ThunkInfo Matrix3D::ti[25] = {
    {TFunc_Instances_Matrix3D_determinantGet::Func, &Matrix3D::tit[0], "determinant", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_positionGet::Func, &Matrix3D::tit[1], "position", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_positionSet::Func, &Matrix3D::tit[2], "position", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_rawDataGet::Func, &Matrix3D::tit[4], "rawData", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_rawDataSet::Func, &Matrix3D::tit[5], "rawData", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_append::Func, &Matrix3D::tit[7], "append", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_appendRotation::Func, &Matrix3D::tit[9], "appendRotation", NULL, Abc::NS_Public, CT_Method, 2, 3, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_appendScale::Func, &Matrix3D::tit[13], "appendScale", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_appendTranslation::Func, &Matrix3D::tit[17], "appendTranslation", NULL, Abc::NS_Public, CT_Method, 3, 3, 0,
     0, NULL},
    {TFunc_Instances_Matrix3D_clone::Func, &Matrix3D::tit[21], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_decompose::Func, &Matrix3D::tit[22], "decompose", NULL, Abc::NS_Public, CT_Method, 0, 1, 0, 1,
     &Matrix3D::dva[0]},
    {TFunc_Instances_Matrix3D_deltaTransformVector::Func, &Matrix3D::tit[24], "deltaTransformVector", NULL, Abc::NS_Public, CT_Method, 1,
     1, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_identity::Func, &Matrix3D::tit[26], "identity", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_interpolate::Func, &Matrix3D::tit[27], "interpolate", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_interpolateTo::Func, &Matrix3D::tit[31], "interpolateTo", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_invert::Func, &Matrix3D::tit[34], "invert", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_pointAt::Func, &Matrix3D::tit[35], "pointAt", NULL, Abc::NS_Public, CT_Method, 1, 3, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_prepend::Func, &Matrix3D::tit[39], "prepend", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_prependRotation::Func, &Matrix3D::tit[41], "prependRotation", NULL, Abc::NS_Public, CT_Method, 2, 3, 0, 0,
     NULL},
    {TFunc_Instances_Matrix3D_prependScale::Func, &Matrix3D::tit[45], "prependScale", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Instances_Matrix3D_prependTranslation::Func, &Matrix3D::tit[49], "prependTranslation", NULL, Abc::NS_Public, CT_Method, 3, 3,
     0, 0, NULL},
    {TFunc_Instances_Matrix3D_recompose::Func, &Matrix3D::tit[53], "recompose", NULL, Abc::NS_Public, CT_Method, 1, 2, 0, 1,
     &Matrix3D::dva[1]},
    {TFunc_Instances_Matrix3D_transformVector::Func, &Matrix3D::tit[56], "transformVector", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_Matrix3D_transformVectors::Func, &Matrix3D::tit[58], "transformVectors", NULL, Abc::NS_Public, CT_Method, 2, 2, 0,
     0, NULL},
    {TFunc_Instances_Matrix3D_transpose::Func, &Matrix3D::tit[61], "transpose", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

Matrix3D::Matrix3D(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Matrix3D::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Matrix3D &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

Matrix3D::Matrix3D(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Matrix3D::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Matrix3D(vm, AS3::fl_geom::Matrix3DCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_geom::Matrix3DCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_geom {

const TypeInfo Matrix3DTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_geom::Matrix3D::InstanceType),
    0, 0, 25, 0,
    "Matrix3D", "flash.geom", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo Matrix3DCI = {
    &Matrix3DTI,
    ClassTraits::fl_geom::Matrix3D::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_geom::Matrix3D::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace Impl {

template <>
double GetMethodDefArg<Instances::fl_geom::Matrix, 2, 2, double>(StringManager &) {
    return 0;
}

template <>
double GetMethodDefArg<Instances::fl_geom::Matrix, 2, 3, double>(StringManager &) {
    return 0;
}

template <>
double GetMethodDefArg<Instances::fl_geom::Matrix, 2, 4, double>(StringManager &) {
    return 0;
}

template <>
double GetMethodDefArg<Instances::fl_geom::Matrix, 3, 2, double>(StringManager &) {
    return 0;
}

template <>
double GetMethodDefArg<Instances::fl_geom::Matrix, 3, 3, double>(StringManager &) {
    return 0;
}

template <>
double GetMethodDefArg<Instances::fl_geom::Matrix, 3, 4, double>(StringManager &) {
    return 0;
}

}}}}  // namespace Scaleform::GFx::AS3::Impl

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_clone, SPtr<Instances::fl_geom::Matrix>>
    TFunc_Instances_Matrix_clone;
typedef ThunkFunc1<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_concat, const Value, Instances::fl_geom::Matrix *>
    TFunc_Instances_Matrix_concat;
typedef ThunkFunc5<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_createBox, const Value, double, double, double, double,
                    double> TFunc_Instances_Matrix_createBox;
typedef ThunkFunc5<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_createGradientBox, const Value, double, double, double,
                    double, double> TFunc_Instances_Matrix_createGradientBox;
typedef ThunkFunc1<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_deltaTransformPoint, SPtr<Instances::fl_geom::Point>,
                    Instances::fl_geom::Point *> TFunc_Instances_Matrix_deltaTransformPoint;
typedef ThunkFunc0<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_identity, const Value> TFunc_Instances_Matrix_identity;
typedef ThunkFunc0<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_invert, const Value> TFunc_Instances_Matrix_invert;
typedef ThunkFunc1<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_rotate, const Value, double> TFunc_Instances_Matrix_rotate;
typedef ThunkFunc2<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_scale, const Value, double, double>
    TFunc_Instances_Matrix_scale;
typedef ThunkFunc0<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_toString, ASString> TFunc_Instances_Matrix_toString;
typedef ThunkFunc1<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_transformPoint, SPtr<Instances::fl_geom::Point>,
                    Instances::fl_geom::Point *> TFunc_Instances_Matrix_transformPoint;
typedef ThunkFunc2<Instances::fl_geom::Matrix, Instances::fl_geom::Matrix::mid_translate, const Value, double, double>
    TFunc_Instances_Matrix_translate;

template <> const TFunc_Instances_Matrix_clone::TMethod TFunc_Instances_Matrix_clone::Method = &Instances::fl_geom::Matrix::clone;
template <> const TFunc_Instances_Matrix_concat::TMethod TFunc_Instances_Matrix_concat::Method = &Instances::fl_geom::Matrix::concat;
template <> const TFunc_Instances_Matrix_createBox::TMethod TFunc_Instances_Matrix_createBox::Method
    = &Instances::fl_geom::Matrix::createBox;
template <> const TFunc_Instances_Matrix_createGradientBox::TMethod TFunc_Instances_Matrix_createGradientBox::Method
    = &Instances::fl_geom::Matrix::createGradientBox;
template <> const TFunc_Instances_Matrix_deltaTransformPoint::TMethod TFunc_Instances_Matrix_deltaTransformPoint::Method
    = &Instances::fl_geom::Matrix::deltaTransformPoint;
template <> const TFunc_Instances_Matrix_identity::TMethod TFunc_Instances_Matrix_identity::Method = &Instances::fl_geom::Matrix::identity;
template <> const TFunc_Instances_Matrix_invert::TMethod TFunc_Instances_Matrix_invert::Method = &Instances::fl_geom::Matrix::invert;
template <> const TFunc_Instances_Matrix_rotate::TMethod TFunc_Instances_Matrix_rotate::Method = &Instances::fl_geom::Matrix::rotate;
template <> const TFunc_Instances_Matrix_scale::TMethod TFunc_Instances_Matrix_scale::Method = &Instances::fl_geom::Matrix::scale;
template <> const TFunc_Instances_Matrix_toString::TMethod TFunc_Instances_Matrix_toString::Method = &Instances::fl_geom::Matrix::toString;
template <> const TFunc_Instances_Matrix_transformPoint::TMethod TFunc_Instances_Matrix_transformPoint::Method
    = &Instances::fl_geom::Matrix::transformPoint;
template <> const TFunc_Instances_Matrix_translate::TMethod TFunc_Instances_Matrix_translate::Method
    = &Instances::fl_geom::Matrix::translate;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

Matrix::Matrix(InstanceTraits::Traits &t) : Object(t), a(0), b(0), c(0), d(0), tx(0), ty(0) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

void Scaleform::GFx::AS3::Instances::fl_geom::Matrix::identity(const Scaleform::GFx::AS3::Value &) {
    a = 1.0;
    b = 0.0;
    c = 0.0;
    d = 1.0;
    tx = 0.0;
    ty = 0.0;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Matrix::rotate(const Value &result, double adValue) {
    Render::Matrix2x4<double> kMatrix2x4;
    kMatrix2x4.M[0][0] = a;
    kMatrix2x4.M[0][1] = c;
    kMatrix2x4.M[0][2] = 0.0;
    kMatrix2x4.M[0][3] = tx;
    kMatrix2x4.M[1][0] = b;
    kMatrix2x4.M[1][1] = d;
    kMatrix2x4.M[1][2] = 0.0;
    kMatrix2x4.M[1][3] = ty;
    kMatrix2x4.AppendRotation(adValue);
    a = kMatrix2x4.M[0][0];
    b = kMatrix2x4.M[1][0];
    c = kMatrix2x4.M[0][1];
    d = kMatrix2x4.M[1][1];
    tx = kMatrix2x4.M[0][3];
    ty = kMatrix2x4.M[1][3];
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

void Scaleform::GFx::AS3::Instances::fl_geom::Matrix::scale(const Scaleform::GFx::AS3::Value &result, double sx, double sy) {
    Scaleform::Render::Matrix2x4<double> m(a, c, tx, b, d, ty);
    m.M[0][0] *= sx;
    m.M[0][1] *= sx;
    m.M[0][2] *= sx;
    m.M[0][3] *= sx;
    m.M[1][0] *= sy;
    m.M[1][1] *= sy;
    m.M[1][2] *= sy;
    m.M[1][3] *= sy;
    a = m.M[0][0];
    b = m.M[1][0];
    c = m.M[0][1];
    d = m.M[1][1];
    tx = m.M[0][3];
    ty = m.M[1][3];
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

SPtr<Point> Matrix::deltaTransformPoint(Point *value) {
    SPtr<Point> result;
    deltaTransformPoint(result, value);
    return result;
}

SPtr<Point> Matrix::transformPoint(Point *value) {
    SPtr<Point> result;
    transformPoint(result, value);
    return result;
}

void Matrix::SetMatrix(const Render::Matrix2x4<double> &arMatrix2x4) {
    a = arMatrix2x4.M[0][0];
    b = arMatrix2x4.M[1][0];
    c = arMatrix2x4.M[0][1];
    d = arMatrix2x4.M[1][1];
    tx = arMatrix2x4.M[0][3];
    ty = arMatrix2x4.M[1][3];
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

Scaleform::Render::Matrix2x4<double> Scaleform::GFx::AS3::Instances::fl_geom::Matrix::GetMatrix() const {
    Scaleform::Render::Matrix2x4<double> kMatrix2x;
    kMatrix2x.M[0][2] = 0.0;
    kMatrix2x.M[1][2] = 0.0;
    kMatrix2x.M[0][0] = a;
    kMatrix2x.M[1][0] = b;
    kMatrix2x.M[0][1] = c;
    kMatrix2x.M[1][1] = d;
    kMatrix2x.M[0][3] = tx;
    kMatrix2x.M[1][3] = ty;
    return kMatrix2x;
}

Scaleform::Render::Matrix2x4<float> Scaleform::GFx::AS3::Instances::fl_geom::Matrix::GetMatrixF() const {
    Scaleform::Render::Matrix2x4<float> kMatrix2x;
    kMatrix2x.M[0][2] = 0.0f;
    kMatrix2x.M[1][2] = 0.0f;
    kMatrix2x.M[0][0] = a;
    kMatrix2x.M[1][0] = b;
    kMatrix2x.M[0][1] = c;
    kMatrix2x.M[1][1] = d;
    kMatrix2x.M[0][3] = tx;
    kMatrix2x.M[1][3] = ty;
    return kMatrix2x;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

const TypeInfo *Matrix::tit[30] = {
    &AS3::fl_geom::MatrixTI,
    NULL, &AS3::fl_geom::MatrixTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl_geom::PointTI, &AS3::fl_geom::PointTI,
    NULL,
    NULL,
    NULL, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::StringTI,
    &AS3::fl_geom::PointTI, &AS3::fl_geom::PointTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
};

const Abc::ConstValue Matrix::dva[6] = {
    {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_Double, 0}, {Abc::CONSTANT_Double, 0},
    {Abc::CONSTANT_Double, 0},
};

const ThunkInfo Matrix::ti[12] = {
    {TFunc_Instances_Matrix_clone::Func, &Matrix::tit[0], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Matrix_concat::Func, &Matrix::tit[1], "concat", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Matrix_createBox::Func, &Matrix::tit[3], "createBox", NULL, Abc::NS_Public, CT_Method, 2, 5, 0, 3, &Matrix::dva[0]},
    {TFunc_Instances_Matrix_createGradientBox::Func, &Matrix::tit[9], "createGradientBox", NULL, Abc::NS_Public, CT_Method, 2, 5, 0, 3,
     &Matrix::dva[3]},
    {TFunc_Instances_Matrix_deltaTransformPoint::Func, &Matrix::tit[15], "deltaTransformPoint", NULL, Abc::NS_Public, CT_Method, 1, 1, 0,
     0, NULL},
    {TFunc_Instances_Matrix_identity::Func, &Matrix::tit[17], "identity", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Matrix_invert::Func, &Matrix::tit[18], "invert", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Matrix_rotate::Func, &Matrix::tit[19], "rotate", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Matrix_scale::Func, &Matrix::tit[21], "scale", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Matrix_toString::Func, &Matrix::tit[24], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Matrix_transformPoint::Func, &Matrix::tit[25], "transformPoint", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Matrix_translate::Func, &Matrix::tit[27], "translate", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
};

const MemberInfo Matrix::mi[6] = {
    {"a", NULL, offsetof(Instances::fl_geom::Matrix, a), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"b", NULL, offsetof(Instances::fl_geom::Matrix, b), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"c", NULL, offsetof(Instances::fl_geom::Matrix, c), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"d", NULL, offsetof(Instances::fl_geom::Matrix, d), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"tx", NULL, offsetof(Instances::fl_geom::Matrix, tx), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"ty", NULL, offsetof(Instances::fl_geom::Matrix, ty), Abc::NS_Public, SlotInfo::BT_Number, 0},
};

Matrix::Matrix(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Matrix::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Matrix &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

Matrix::Matrix(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Matrix::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Matrix(vm, AS3::fl_geom::MatrixCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_geom::MatrixCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_geom {

const TypeInfo MatrixTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_geom::Matrix::InstanceType),
    0, 0, 12, 6,
    "Matrix", "flash.geom", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo MatrixCI = {
    &MatrixTI,
    ClassTraits::fl_geom::Matrix::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_geom::Matrix::ti,
    InstanceTraits::fl_geom::Matrix::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_geom::PerspectiveProjection, Instances::fl_geom::PerspectiveProjection::mid_projectionCenterGet,
                    SPtr<Instances::fl_geom::Point>> TFunc_Instances_PerspectiveProjection_projectionCenterGet;
typedef ThunkFunc1<Instances::fl_geom::PerspectiveProjection, Instances::fl_geom::PerspectiveProjection::mid_projectionCenterSet,
                    const Value, Instances::fl_geom::Point *> TFunc_Instances_PerspectiveProjection_projectionCenterSet;
typedef ThunkFunc0<Instances::fl_geom::PerspectiveProjection, Instances::fl_geom::PerspectiveProjection::mid_focalLengthGet, double>
    TFunc_Instances_PerspectiveProjection_focalLengthGet;
typedef ThunkFunc1<Instances::fl_geom::PerspectiveProjection, Instances::fl_geom::PerspectiveProjection::mid_focalLengthSet,
                    const Value, double> TFunc_Instances_PerspectiveProjection_focalLengthSet;
typedef ThunkFunc0<Instances::fl_geom::PerspectiveProjection, Instances::fl_geom::PerspectiveProjection::mid_fieldOfViewGet, double>
    TFunc_Instances_PerspectiveProjection_fieldOfViewGet;
typedef ThunkFunc1<Instances::fl_geom::PerspectiveProjection, Instances::fl_geom::PerspectiveProjection::mid_fieldOfViewSet,
                    const Value, double> TFunc_Instances_PerspectiveProjection_fieldOfViewSet;
typedef ThunkFunc0<Instances::fl_geom::PerspectiveProjection, Instances::fl_geom::PerspectiveProjection::mid_toMatrix3D,
                    SPtr<Instances::fl_geom::Matrix3D>> TFunc_Instances_PerspectiveProjection_toMatrix3D;

template <> const TFunc_Instances_PerspectiveProjection_projectionCenterGet::TMethod TFunc_Instances_PerspectiveProjection_projectionCenterGet::Method
    = &Instances::fl_geom::PerspectiveProjection::projectionCenterGet;
template <> const TFunc_Instances_PerspectiveProjection_projectionCenterSet::TMethod TFunc_Instances_PerspectiveProjection_projectionCenterSet::Method
    = &Instances::fl_geom::PerspectiveProjection::projectionCenterSet;
template <> const TFunc_Instances_PerspectiveProjection_focalLengthGet::TMethod TFunc_Instances_PerspectiveProjection_focalLengthGet::Method
    = &Instances::fl_geom::PerspectiveProjection::focalLengthGet;
template <> const TFunc_Instances_PerspectiveProjection_focalLengthSet::TMethod TFunc_Instances_PerspectiveProjection_focalLengthSet::Method
    = &Instances::fl_geom::PerspectiveProjection::focalLengthSet;
template <> const TFunc_Instances_PerspectiveProjection_fieldOfViewGet::TMethod TFunc_Instances_PerspectiveProjection_fieldOfViewGet::Method
    = &Instances::fl_geom::PerspectiveProjection::fieldOfViewGet;
template <> const TFunc_Instances_PerspectiveProjection_fieldOfViewSet::TMethod TFunc_Instances_PerspectiveProjection_fieldOfViewSet::Method
    = &Instances::fl_geom::PerspectiveProjection::fieldOfViewSet;
template <> const TFunc_Instances_PerspectiveProjection_toMatrix3D::TMethod TFunc_Instances_PerspectiveProjection_toMatrix3D::Method
    = &Instances::fl_geom::PerspectiveProjection::toMatrix3D;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void PerspectiveProjection::focalLengthGet(double &result) {
    result = focalLength;
}

void PerspectiveProjection::fieldOfViewGet(double &result) {
    result = fieldOfView;
}

SPtr<Point> PerspectiveProjection::projectionCenterGet() {
    SPtr<Point> result;
    projectionCenterGet(result);
    return result;
}

SPtr<Matrix3D> PerspectiveProjection::toMatrix3D() {
    SPtr<Matrix3D> result;
    toMatrix3D(result);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

double Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::CalculateFocalLength(float viewportHeight) {
    double halfHeight = viewportHeight * 0.5f;
    double halfAngle = fieldOfView * 0.5;
    double angleRadians = halfAngle * 3.141592653589793 / 180.0;
    return halfHeight / tan(angleRadians);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

const TypeInfo *PerspectiveProjection::tit[10] = {
    &AS3::fl_geom::PointTI,
    NULL, &AS3::fl_geom::PointTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_geom::Matrix3DTI,
};

const ThunkInfo PerspectiveProjection::ti[7] = {
    {TFunc_Instances_PerspectiveProjection_projectionCenterGet::Func, &PerspectiveProjection::tit[0], "projectionCenter", NULL,
     Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_PerspectiveProjection_projectionCenterSet::Func, &PerspectiveProjection::tit[1], "projectionCenter", NULL,
     Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_PerspectiveProjection_focalLengthGet::Func, &PerspectiveProjection::tit[3], "focalLength", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_PerspectiveProjection_focalLengthSet::Func, &PerspectiveProjection::tit[4], "focalLength", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_PerspectiveProjection_fieldOfViewGet::Func, &PerspectiveProjection::tit[6], "fieldOfView", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_PerspectiveProjection_fieldOfViewSet::Func, &PerspectiveProjection::tit[7], "fieldOfView", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_PerspectiveProjection_toMatrix3D::Func, &PerspectiveProjection::tit[9], "toMatrix3D", NULL, Abc::NS_Public,
     CT_Method, 0, 0, 0, 0, NULL},
};

PerspectiveProjection::PerspectiveProjection(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

PerspectiveProjection::PerspectiveProjection(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> PerspectiveProjection::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) PerspectiveProjection(vm, AS3::fl_geom::PerspectiveProjectionCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_geom::PerspectiveProjectionCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_geom {

const TypeInfo PerspectiveProjectionTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_geom::PerspectiveProjection::InstanceType),
    0, 0, 7, 0,
    "PerspectiveProjection", "flash.geom", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo PerspectiveProjectionCI = {
    &PerspectiveProjectionTI,
    ClassTraits::fl_geom::PerspectiveProjection::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_geom::PerspectiveProjection::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_geom::Point, Instances::fl_geom::Point::mid_lengthGet, double> TFunc_Instances_Point_lengthGet;
typedef ThunkFunc1<Instances::fl_geom::Point, Instances::fl_geom::Point::mid_add, SPtr<Instances::fl_geom::Point>,
                    Instances::fl_geom::Point *> TFunc_Instances_Point_add;
typedef ThunkFunc0<Instances::fl_geom::Point, Instances::fl_geom::Point::mid_clone, SPtr<Instances::fl_geom::Point>>
    TFunc_Instances_Point_clone;
typedef ThunkFunc1<Instances::fl_geom::Point, Instances::fl_geom::Point::mid_equals, bool, Instances::fl_geom::Point *>
    TFunc_Instances_Point_equals;
typedef ThunkFunc1<Instances::fl_geom::Point, Instances::fl_geom::Point::mid_normalize, const Value, double>
    TFunc_Instances_Point_normalize;
typedef ThunkFunc2<Instances::fl_geom::Point, Instances::fl_geom::Point::mid_offset, const Value, double, double>
    TFunc_Instances_Point_offset;
typedef ThunkFunc1<Instances::fl_geom::Point, Instances::fl_geom::Point::mid_subtract, SPtr<Instances::fl_geom::Point>,
                    Instances::fl_geom::Point *> TFunc_Instances_Point_subtract;
typedef ThunkFunc0<Instances::fl_geom::Point, Instances::fl_geom::Point::mid_toString, ASString> TFunc_Instances_Point_toString;

template <> const TFunc_Instances_Point_lengthGet::TMethod TFunc_Instances_Point_lengthGet::Method = &Instances::fl_geom::Point::lengthGet;
template <> const TFunc_Instances_Point_add::TMethod TFunc_Instances_Point_add::Method = &Instances::fl_geom::Point::add;
template <> const TFunc_Instances_Point_clone::TMethod TFunc_Instances_Point_clone::Method = &Instances::fl_geom::Point::clone;
template <> const TFunc_Instances_Point_equals::TMethod TFunc_Instances_Point_equals::Method = &Instances::fl_geom::Point::equals;
template <> const TFunc_Instances_Point_normalize::TMethod TFunc_Instances_Point_normalize::Method = &Instances::fl_geom::Point::normalize;
template <> const TFunc_Instances_Point_offset::TMethod TFunc_Instances_Point_offset::Method = &Instances::fl_geom::Point::offset;
template <> const TFunc_Instances_Point_subtract::TMethod TFunc_Instances_Point_subtract::Method = &Instances::fl_geom::Point::subtract;
template <> const TFunc_Instances_Point_toString::TMethod TFunc_Instances_Point_toString::Method = &Instances::fl_geom::Point::toString;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

Point::Point(InstanceTraits::Traits &t) : Object(t), x(0), y(0) {}

void Point::lengthGet(double &result) {
    result = sqrt(x * x + y * y);
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

void Scaleform::GFx::AS3::Instances::fl_geom::Point::normalize(const Scaleform::GFx::AS3::Value &reservedA, double scale) {
    double vx = x;
    if (vx == 0.0 && y == 0.0) {
        x = 0.0;
        y = 0.0;
        return;
    }
    double vy = y;
    double length = sqrt(vx * vx + vy * vy);
    double numerators[2] = {vx * scale, vy * scale};
    double results[2] = {numerators[0] / length, numerators[1] / length};
    y = results[1];
    x = results[0];
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Point::offset(const Value &result, double adValue, double adValue2) {
    x = adValue + x;
    y = adValue2 + y;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

void Scaleform::GFx::AS3::Instances::fl_geom::Point::toString(Scaleform::GFx::ASString &result) {
    result += GetStringManager().CreateConstString("(x=") + GetVM().AsString(Value(x)) + GetStringManager().CreateConstString(", ") + GetStringManager().CreateConstString("y=") + GetVM().AsString(Value(y)) + GetStringManager().CreateConstString(")");
}

void Scaleform::GFx::AS3::Instances::fl_geom::Point::AS3Constructor(unsigned int count, const Scaleform::GFx::AS3::Value *slots) {
    if (!count)
        return;
    unsigned int uiValue = const_cast<Value *>(slots)->Convert2Number(x);
    if (!uiValue || count <= 1)
        return;
    uiValue = slots[1].Convert2Number(y);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

const TypeInfo *Point::tit[14] = {
    &AS3::fl::NumberTI,
    &AS3::fl_geom::PointTI, &AS3::fl_geom::PointTI,
    &AS3::fl_geom::PointTI,
    &AS3::fl::BooleanTI, &AS3::fl_geom::PointTI,
    NULL, &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl_geom::PointTI, &AS3::fl_geom::PointTI,
    &AS3::fl::StringTI,
};

const ThunkInfo Point::ti[8] = {
    {TFunc_Instances_Point_lengthGet::Func, &Point::tit[0], "length", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Point_add::Func, &Point::tit[1], "add", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Point_clone::Func, &Point::tit[3], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Point_equals::Func, &Point::tit[4], "equals", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Point_normalize::Func, &Point::tit[6], "normalize", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Point_offset::Func, &Point::tit[8], "offset", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Point_subtract::Func, &Point::tit[11], "subtract", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Point_toString::Func, &Point::tit[13], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
};

const MemberInfo Point::mi[2] = {
    {"x", NULL, offsetof(Instances::fl_geom::Point, x), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"y", NULL, offsetof(Instances::fl_geom::Point, y), Abc::NS_Public, SlotInfo::BT_Number, 0},
};

Point::Point(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Point::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Point &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom {

Point::Point(ClassTraits::Traits &t) : Class(t) {}

void Point::distance(double &arValue, Instances::fl_geom::Point *apPoint, Instances::fl_geom::Point *apPoint2) {
    arValue = sqrt((apPoint->x - apPoint2->x) * (apPoint->x - apPoint2->x) + (apPoint->y - apPoint2->y) * (apPoint->y - apPoint2->y));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc2<Classes::fl_geom::Point, Classes::fl_geom::Point::mid_distance, double, Instances::fl_geom::Point *,
                    Instances::fl_geom::Point *> TFunc_Classes_Point_distance;
typedef ThunkFunc3<Classes::fl_geom::Point, Classes::fl_geom::Point::mid_interpolate, SPtr<Instances::fl_geom::Point>,
                    Instances::fl_geom::Point *, Instances::fl_geom::Point *, double> TFunc_Classes_Point_interpolate;
typedef ThunkFunc2<Classes::fl_geom::Point, Classes::fl_geom::Point::mid_polar, SPtr<Instances::fl_geom::Point>, double, double>
    TFunc_Classes_Point_polar;

template <> const TFunc_Classes_Point_distance::TMethod TFunc_Classes_Point_distance::Method = &Classes::fl_geom::Point::distance;
template <> const TFunc_Classes_Point_interpolate::TMethod TFunc_Classes_Point_interpolate::Method = &Classes::fl_geom::Point::interpolate;
template <> const TFunc_Classes_Point_polar::TMethod TFunc_Classes_Point_polar::Method = &Classes::fl_geom::Point::polar;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

const TypeInfo *Point::tit[10] = {
    &AS3::fl::NumberTI, &AS3::fl_geom::PointTI, &AS3::fl_geom::PointTI,
    &AS3::fl_geom::PointTI, &AS3::fl_geom::PointTI, &AS3::fl_geom::PointTI, &AS3::fl::NumberTI,
    &AS3::fl_geom::PointTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
};

const ThunkInfo Point::ti[3] = {
    {TFunc_Classes_Point_distance::Func, &Point::tit[0], "distance", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Classes_Point_interpolate::Func, &Point::tit[3], "interpolate", NULL, Abc::NS_Public, CT_Method, 3, 3, 0, 0, NULL},
    {TFunc_Classes_Point_polar::Func, &Point::tit[7], "polar", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
};

Point::Point(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Point::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Point(vm, AS3::fl_geom::PointCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_geom::PointCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_geom {

const TypeInfo PointTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_geom::Point::InstanceType),
    3, 0, 8, 2,
    "Point", "flash.geom", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo PointCI = {
    &PointTI,
    ClassTraits::fl_geom::Point::MakeClassTraits,
    ClassTraits::fl_geom::Point::ti,
    NULL,
    InstanceTraits::fl_geom::Point::ti,
    InstanceTraits::fl_geom::Point::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_bottomGet, double> TFunc_Instances_Rectangle_bottomGet;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_bottomSet, const Value, double>
    TFunc_Instances_Rectangle_bottomSet;
typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_bottomRightGet, SPtr<Instances::fl_geom::Point>>
    TFunc_Instances_Rectangle_bottomRightGet;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_bottomRightSet, const Value,
                    Instances::fl_geom::Point *> TFunc_Instances_Rectangle_bottomRightSet;
typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_leftGet, double> TFunc_Instances_Rectangle_leftGet;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_leftSet, const Value, double>
    TFunc_Instances_Rectangle_leftSet;
typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_rightGet, double> TFunc_Instances_Rectangle_rightGet;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_rightSet, const Value, double>
    TFunc_Instances_Rectangle_rightSet;
typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_sizeGet, SPtr<Instances::fl_geom::Point>>
    TFunc_Instances_Rectangle_sizeGet;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_sizeSet, const Value, Instances::fl_geom::Point *>
    TFunc_Instances_Rectangle_sizeSet;
typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_topGet, double> TFunc_Instances_Rectangle_topGet;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_topSet, const Value, double>
    TFunc_Instances_Rectangle_topSet;
typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_topLeftGet, SPtr<Instances::fl_geom::Point>>
    TFunc_Instances_Rectangle_topLeftGet;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_topLeftSet, const Value,
                    Instances::fl_geom::Point *> TFunc_Instances_Rectangle_topLeftSet;
typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_clone, SPtr<Instances::fl_geom::Rectangle>>
    TFunc_Instances_Rectangle_clone;
typedef ThunkFunc2<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_contains, bool, double, double>
    TFunc_Instances_Rectangle_contains;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_containsPoint, bool, Instances::fl_geom::Point *>
    TFunc_Instances_Rectangle_containsPoint;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_containsRect, bool, Instances::fl_geom::Rectangle *>
    TFunc_Instances_Rectangle_containsRect;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_equals, bool, Instances::fl_geom::Rectangle *>
    TFunc_Instances_Rectangle_equals;
typedef ThunkFunc2<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_inflate, const Value, double, double>
    TFunc_Instances_Rectangle_inflate;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_inflatePoint, const Value,
                    Instances::fl_geom::Point *> TFunc_Instances_Rectangle_inflatePoint;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_intersection, SPtr<Instances::fl_geom::Rectangle>,
                    Instances::fl_geom::Rectangle *> TFunc_Instances_Rectangle_intersection;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_intersects, bool, Instances::fl_geom::Rectangle *>
    TFunc_Instances_Rectangle_intersects;
typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_isEmpty, bool> TFunc_Instances_Rectangle_isEmpty;
typedef ThunkFunc2<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_offset, const Value, double, double>
    TFunc_Instances_Rectangle_offset;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_offsetPoint, const Value,
                    Instances::fl_geom::Point *> TFunc_Instances_Rectangle_offsetPoint;
typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_setEmpty, const Value>
    TFunc_Instances_Rectangle_setEmpty;
typedef ThunkFunc0<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_toString, ASString> TFunc_Instances_Rectangle_toString;
typedef ThunkFunc1<Instances::fl_geom::Rectangle, Instances::fl_geom::Rectangle::mid_union_, SPtr<Instances::fl_geom::Rectangle>,
                    Instances::fl_geom::Rectangle *> TFunc_Instances_Rectangle_union_;

template <> const TFunc_Instances_Rectangle_bottomGet::TMethod TFunc_Instances_Rectangle_bottomGet::Method
    = &Instances::fl_geom::Rectangle::bottomGet;
template <> const TFunc_Instances_Rectangle_bottomSet::TMethod TFunc_Instances_Rectangle_bottomSet::Method
    = &Instances::fl_geom::Rectangle::bottomSet;
template <> const TFunc_Instances_Rectangle_bottomRightGet::TMethod TFunc_Instances_Rectangle_bottomRightGet::Method
    = &Instances::fl_geom::Rectangle::bottomRightGet;
template <> const TFunc_Instances_Rectangle_bottomRightSet::TMethod TFunc_Instances_Rectangle_bottomRightSet::Method
    = &Instances::fl_geom::Rectangle::bottomRightSet;
template <> const TFunc_Instances_Rectangle_leftGet::TMethod TFunc_Instances_Rectangle_leftGet::Method
    = &Instances::fl_geom::Rectangle::leftGet;
template <> const TFunc_Instances_Rectangle_leftSet::TMethod TFunc_Instances_Rectangle_leftSet::Method
    = &Instances::fl_geom::Rectangle::leftSet;
template <> const TFunc_Instances_Rectangle_rightGet::TMethod TFunc_Instances_Rectangle_rightGet::Method
    = &Instances::fl_geom::Rectangle::rightGet;
template <> const TFunc_Instances_Rectangle_rightSet::TMethod TFunc_Instances_Rectangle_rightSet::Method
    = &Instances::fl_geom::Rectangle::rightSet;
template <> const TFunc_Instances_Rectangle_sizeGet::TMethod TFunc_Instances_Rectangle_sizeGet::Method
    = &Instances::fl_geom::Rectangle::sizeGet;
template <> const TFunc_Instances_Rectangle_sizeSet::TMethod TFunc_Instances_Rectangle_sizeSet::Method
    = &Instances::fl_geom::Rectangle::sizeSet;
template <> const TFunc_Instances_Rectangle_topGet::TMethod TFunc_Instances_Rectangle_topGet::Method
    = &Instances::fl_geom::Rectangle::topGet;
template <> const TFunc_Instances_Rectangle_topSet::TMethod TFunc_Instances_Rectangle_topSet::Method
    = &Instances::fl_geom::Rectangle::topSet;
template <> const TFunc_Instances_Rectangle_topLeftGet::TMethod TFunc_Instances_Rectangle_topLeftGet::Method
    = &Instances::fl_geom::Rectangle::topLeftGet;
template <> const TFunc_Instances_Rectangle_topLeftSet::TMethod TFunc_Instances_Rectangle_topLeftSet::Method
    = &Instances::fl_geom::Rectangle::topLeftSet;
template <> const TFunc_Instances_Rectangle_clone::TMethod TFunc_Instances_Rectangle_clone::Method = &Instances::fl_geom::Rectangle::clone;
template <> const TFunc_Instances_Rectangle_contains::TMethod TFunc_Instances_Rectangle_contains::Method
    = &Instances::fl_geom::Rectangle::contains;
template <> const TFunc_Instances_Rectangle_containsPoint::TMethod TFunc_Instances_Rectangle_containsPoint::Method
    = &Instances::fl_geom::Rectangle::containsPoint;
template <> const TFunc_Instances_Rectangle_containsRect::TMethod TFunc_Instances_Rectangle_containsRect::Method
    = &Instances::fl_geom::Rectangle::containsRect;
template <> const TFunc_Instances_Rectangle_equals::TMethod TFunc_Instances_Rectangle_equals::Method
    = &Instances::fl_geom::Rectangle::equals;
template <> const TFunc_Instances_Rectangle_inflate::TMethod TFunc_Instances_Rectangle_inflate::Method
    = &Instances::fl_geom::Rectangle::inflate;
template <> const TFunc_Instances_Rectangle_inflatePoint::TMethod TFunc_Instances_Rectangle_inflatePoint::Method
    = &Instances::fl_geom::Rectangle::inflatePoint;
template <> const TFunc_Instances_Rectangle_intersection::TMethod TFunc_Instances_Rectangle_intersection::Method
    = &Instances::fl_geom::Rectangle::intersection;
template <> const TFunc_Instances_Rectangle_intersects::TMethod TFunc_Instances_Rectangle_intersects::Method
    = &Instances::fl_geom::Rectangle::intersects;
template <> const TFunc_Instances_Rectangle_isEmpty::TMethod TFunc_Instances_Rectangle_isEmpty::Method
    = &Instances::fl_geom::Rectangle::isEmpty;
template <> const TFunc_Instances_Rectangle_offset::TMethod TFunc_Instances_Rectangle_offset::Method
    = &Instances::fl_geom::Rectangle::offset;
template <> const TFunc_Instances_Rectangle_offsetPoint::TMethod TFunc_Instances_Rectangle_offsetPoint::Method
    = &Instances::fl_geom::Rectangle::offsetPoint;
template <> const TFunc_Instances_Rectangle_setEmpty::TMethod TFunc_Instances_Rectangle_setEmpty::Method
    = &Instances::fl_geom::Rectangle::setEmpty;
template <> const TFunc_Instances_Rectangle_toString::TMethod TFunc_Instances_Rectangle_toString::Method
    = &Instances::fl_geom::Rectangle::toString;
template <> const TFunc_Instances_Rectangle_union_::TMethod TFunc_Instances_Rectangle_union_::Method
    = &Instances::fl_geom::Rectangle::union_;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

Rectangle::Rectangle(InstanceTraits::Traits &t) : Object(t), height(0), width(0), x(0), y(0) {}

void Rectangle::bottomGet(double &result) {
    result = y + height;
}

void Rectangle::bottomSet(const Value &result, double value) {
    height = value - y;
}

void Rectangle::leftGet(double &result) {
    result = x;
}

void Rectangle::leftSet(const Value &result, double value) {
    double dX = x;
    x = value;
    width = dX - value + width;
}

void Rectangle::rightGet(double &result) {
    result = x + width;
}

void Rectangle::rightSet(const Value &result, double value) {
    width = value - x;
}

void Rectangle::topGet(double &result) {
    result = y;
}

void Rectangle::topSet(const Value &result, double value) {
    double dY = y;
    y = value;
    height = dY - value + height;
}

void Rectangle::contains(bool &arValue, double adValue, double adValue2) {
    if (x + width > adValue && adValue >= x && y + height > adValue2 && adValue2 >= y)
        arValue = true;
    else
        arValue = false;
}

void Rectangle::inflate(const Value &result, double adValue, double adValue2) {
    x -= adValue;
    width = adValue * 2.0 + width;
    y -= adValue2;
    height = adValue2 * 2.0 + height;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

void Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::intersects(bool &result,
    Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *toIntersect) {
    if (!toIntersect) {
        GetVM().ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
        return;
    }
    if (toIntersect->width <= 0.0 || toIntersect->height <= 0.0 || width <= 0.0 || height <= 0.0) {
        result = false;
        return;
    }
    if (y + height >= toIntersect->y && toIntersect->y + toIntersect->height >= y && toIntersect->x + toIntersect->width >= x
        && x + width >= toIntersect->x)
        result = true;
    else
        result = false;
}

void Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::isEmpty(bool &result) {
    result = width <= 0.0 || height <= 0.0;
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Rectangle::offset(const Value &result, double adValue, double adValue2) {
    x = adValue + x;
    y = adValue2 + y;
}

void Rectangle::setEmpty(const Value &result) {}

SPtr<Point> Rectangle::bottomRightGet() {
    SPtr<Point> result;
    bottomRightGet(result);
    return result;
}

SPtr<Point> Rectangle::sizeGet() {
    SPtr<Point> result;
    sizeGet(result);
    return result;
}

SPtr<Point> Rectangle::topLeftGet() {
    SPtr<Point> result;
    topLeftGet(result);
    return result;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

void Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::AS3Constructor(unsigned int count, const Scaleform::GFx::AS3::Value *slots) {
    if (!count)
        return;
    unsigned int uiValue = const_cast<Value *>(slots)->Convert2Number(x);
    if (!uiValue || count <= 1)
        return;
    uiValue = slots[1].Convert2Number(y);
    if (!uiValue || count <= 2)
        return;
    uiValue = slots[2].Convert2Number(width);
    if (!uiValue || count <= 3)
        return;
    uiValue = slots[3].Convert2Number(height);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

const TypeInfo *Rectangle::tit[50] = {
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_geom::PointTI,
    NULL, &AS3::fl_geom::PointTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_geom::PointTI,
    NULL, &AS3::fl_geom::PointTI,
    &AS3::fl::NumberTI,
    NULL, &AS3::fl::NumberTI,
    &AS3::fl_geom::PointTI,
    NULL, &AS3::fl_geom::PointTI,
    &AS3::fl_geom::RectangleTI,
    &AS3::fl::BooleanTI, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    &AS3::fl::BooleanTI, &AS3::fl_geom::PointTI,
    &AS3::fl::BooleanTI, &AS3::fl_geom::RectangleTI,
    &AS3::fl::BooleanTI, &AS3::fl_geom::RectangleTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl_geom::PointTI,
    &AS3::fl_geom::RectangleTI, &AS3::fl_geom::RectangleTI,
    &AS3::fl::BooleanTI, &AS3::fl_geom::RectangleTI,
    &AS3::fl::BooleanTI,
    NULL, &AS3::fl::NumberTI, &AS3::fl::NumberTI,
    NULL, &AS3::fl_geom::PointTI,
    NULL,
    &AS3::fl::StringTI,
    &AS3::fl_geom::RectangleTI, &AS3::fl_geom::RectangleTI,
};

const ThunkInfo Rectangle::ti[29] = {
    {TFunc_Instances_Rectangle_bottomGet::Func, &Rectangle::tit[0], "bottom", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_bottomSet::Func, &Rectangle::tit[1], "bottom", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_bottomRightGet::Func, &Rectangle::tit[3], "bottomRight", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_bottomRightSet::Func, &Rectangle::tit[4], "bottomRight", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_leftGet::Func, &Rectangle::tit[6], "left", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_leftSet::Func, &Rectangle::tit[7], "left", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_rightGet::Func, &Rectangle::tit[9], "right", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_rightSet::Func, &Rectangle::tit[10], "right", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_sizeGet::Func, &Rectangle::tit[12], "size", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_sizeSet::Func, &Rectangle::tit[13], "size", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_topGet::Func, &Rectangle::tit[15], "top", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_topSet::Func, &Rectangle::tit[16], "top", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_topLeftGet::Func, &Rectangle::tit[18], "topLeft", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_topLeftSet::Func, &Rectangle::tit[19], "topLeft", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_clone::Func, &Rectangle::tit[21], "clone", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_contains::Func, &Rectangle::tit[22], "contains", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Rectangle_containsPoint::Func, &Rectangle::tit[25], "containsPoint", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_Rectangle_containsRect::Func, &Rectangle::tit[27], "containsRect", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_equals::Func, &Rectangle::tit[29], "equals", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_inflate::Func, &Rectangle::tit[31], "inflate", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Rectangle_inflatePoint::Func, &Rectangle::tit[34], "inflatePoint", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_intersection::Func, &Rectangle::tit[36], "intersection", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_intersects::Func, &Rectangle::tit[38], "intersects", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_isEmpty::Func, &Rectangle::tit[40], "isEmpty", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_offset::Func, &Rectangle::tit[41], "offset", NULL, Abc::NS_Public, CT_Method, 2, 2, 0, 0, NULL},
    {TFunc_Instances_Rectangle_offsetPoint::Func, &Rectangle::tit[44], "offsetPoint", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Rectangle_setEmpty::Func, &Rectangle::tit[46], "setEmpty", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_toString::Func, &Rectangle::tit[47], "toString", NULL, Abc::NS_Public, CT_Method, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Rectangle_union_::Func, &Rectangle::tit[48], "union", NULL, Abc::NS_Public, CT_Method, 1, 1, 0, 0, NULL},
};

const MemberInfo Rectangle::mi[4] = {
    {"height", NULL, offsetof(Instances::fl_geom::Rectangle, height), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"width", NULL, offsetof(Instances::fl_geom::Rectangle, width), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"x", NULL, offsetof(Instances::fl_geom::Rectangle, x), Abc::NS_Public, SlotInfo::BT_Number, 0},
    {"y", NULL, offsetof(Instances::fl_geom::Rectangle, y), Abc::NS_Public, SlotInfo::BT_Number, 0},
};

Rectangle::Rectangle(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Rectangle::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Rectangle &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

Rectangle::Rectangle(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Rectangle::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Rectangle(vm, AS3::fl_geom::RectangleCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_geom::RectangleCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_geom {

const TypeInfo RectangleTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_geom::Rectangle::InstanceType),
    0, 0, 29, 4,
    "Rectangle", "flash.geom", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo RectangleCI = {
    &RectangleTI,
    ClassTraits::fl_geom::Rectangle::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_geom::Rectangle::ti,
    InstanceTraits::fl_geom::Rectangle::mi,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_colorTransformGet,
                    SPtr<Instances::fl_geom::ColorTransform>> TFunc_Instances_Transform_colorTransformGet;
typedef ThunkFunc1<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_colorTransformSet, const Value,
                    Instances::fl_geom::ColorTransform *> TFunc_Instances_Transform_colorTransformSet;
typedef ThunkFunc0<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_concatenatedColorTransformGet,
                    SPtr<Instances::fl_geom::ColorTransform>> TFunc_Instances_Transform_concatenatedColorTransformGet;
typedef ThunkFunc0<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_concatenatedMatrixGet,
                    SPtr<Instances::fl_geom::Matrix>> TFunc_Instances_Transform_concatenatedMatrixGet;
typedef ThunkFunc0<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_matrixGet, SPtr<Instances::fl_geom::Matrix>>
    TFunc_Instances_Transform_matrixGet;
typedef ThunkFunc1<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_matrixSet, const Value,
                    Instances::fl_geom::Matrix *> TFunc_Instances_Transform_matrixSet;
typedef ThunkFunc0<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_matrix3DGet, SPtr<Instances::fl_geom::Matrix3D>>
    TFunc_Instances_Transform_matrix3DGet;
typedef ThunkFunc1<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_matrix3DSet, const Value,
                    Instances::fl_geom::Matrix3D *> TFunc_Instances_Transform_matrix3DSet;
typedef ThunkFunc0<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_perspectiveProjectionGet,
                    SPtr<Instances::fl_geom::PerspectiveProjection>> TFunc_Instances_Transform_perspectiveProjectionGet;
typedef ThunkFunc1<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_perspectiveProjectionSet, const Value,
                    Instances::fl_geom::PerspectiveProjection *> TFunc_Instances_Transform_perspectiveProjectionSet;
typedef ThunkFunc0<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_pixelBoundsGet, SPtr<Instances::fl_geom::Rectangle>>
    TFunc_Instances_Transform_pixelBoundsGet;
typedef ThunkFunc1<Instances::fl_geom::Transform, Instances::fl_geom::Transform::mid_getRelativeMatrix3D,
                    SPtr<Instances::fl_geom::Matrix3D>, Instances::fl_display::DisplayObject *>
    TFunc_Instances_Transform_getRelativeMatrix3D;

template <> const TFunc_Instances_Transform_colorTransformGet::TMethod TFunc_Instances_Transform_colorTransformGet::Method
    = &Instances::fl_geom::Transform::colorTransformGet;
template <> const TFunc_Instances_Transform_colorTransformSet::TMethod TFunc_Instances_Transform_colorTransformSet::Method
    = &Instances::fl_geom::Transform::colorTransformSet;
template <> const TFunc_Instances_Transform_concatenatedColorTransformGet::TMethod TFunc_Instances_Transform_concatenatedColorTransformGet::Method
    = &Instances::fl_geom::Transform::concatenatedColorTransformGet;
template <> const TFunc_Instances_Transform_concatenatedMatrixGet::TMethod TFunc_Instances_Transform_concatenatedMatrixGet::Method
    = &Instances::fl_geom::Transform::concatenatedMatrixGet;
template <> const TFunc_Instances_Transform_matrixGet::TMethod TFunc_Instances_Transform_matrixGet::Method
    = &Instances::fl_geom::Transform::matrixGet;
template <> const TFunc_Instances_Transform_matrixSet::TMethod TFunc_Instances_Transform_matrixSet::Method
    = &Instances::fl_geom::Transform::matrixSet;
template <> const TFunc_Instances_Transform_matrix3DGet::TMethod TFunc_Instances_Transform_matrix3DGet::Method
    = &Instances::fl_geom::Transform::matrix3DGet;
template <> const TFunc_Instances_Transform_matrix3DSet::TMethod TFunc_Instances_Transform_matrix3DSet::Method
    = &Instances::fl_geom::Transform::matrix3DSet;
template <> const TFunc_Instances_Transform_perspectiveProjectionGet::TMethod TFunc_Instances_Transform_perspectiveProjectionGet::Method
    = &Instances::fl_geom::Transform::perspectiveProjectionGet;
template <> const TFunc_Instances_Transform_perspectiveProjectionSet::TMethod TFunc_Instances_Transform_perspectiveProjectionSet::Method
    = &Instances::fl_geom::Transform::perspectiveProjectionSet;
template <> const TFunc_Instances_Transform_pixelBoundsGet::TMethod TFunc_Instances_Transform_pixelBoundsGet::Method
    = &Instances::fl_geom::Transform::pixelBoundsGet;
template <> const TFunc_Instances_Transform_getRelativeMatrix3D::TMethod TFunc_Instances_Transform_getRelativeMatrix3D::Method
    = &Instances::fl_geom::Transform::getRelativeMatrix3D;

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

Transform::Transform(InstanceTraits::Traits &t) : Object(t), pDispObj(NULL) {}

SPtr<ColorTransform> Transform::colorTransformGet() {
    SPtr<ColorTransform> result;
    colorTransformGet(result);
    return result;
}

SPtr<ColorTransform> Transform::concatenatedColorTransformGet() {
    SPtr<ColorTransform> result;
    concatenatedColorTransformGet(result);
    return result;
}

SPtr<Matrix> Transform::concatenatedMatrixGet() {
    SPtr<Matrix> result;
    concatenatedMatrixGet(result);
    return result;
}

SPtr<Matrix> Transform::matrixGet() {
    SPtr<Matrix> result;
    matrixGet(result);
    return result;
}

SPtr<Matrix3D> Transform::matrix3DGet() {
    SPtr<Matrix3D> result;
    matrix3DGet(result);
    return result;
}

SPtr<PerspectiveProjection> Transform::perspectiveProjectionGet() {
    SPtr<PerspectiveProjection> result;
    perspectiveProjectionGet(result);
    return result;
}

SPtr<Rectangle> Transform::pixelBoundsGet() {
    SPtr<Rectangle> result;
    pixelBoundsGet(result);
    return result;
}

SPtr<Matrix3D> Transform::getRelativeMatrix3D(fl_display::DisplayObject *value) {
    SPtr<Matrix3D> result;
    getRelativeMatrix3D(result, value);
    return result;
}

void Transform::AS3Constructor(unsigned int auiValue, const Value *apValue) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

const TypeInfo *Transform::tit[17] = {
    &AS3::fl_geom::ColorTransformTI,
    NULL, &AS3::fl_geom::ColorTransformTI,
    &AS3::fl_geom::ColorTransformTI,
    &AS3::fl_geom::MatrixTI,
    &AS3::fl_geom::MatrixTI,
    NULL, &AS3::fl_geom::MatrixTI,
    &AS3::fl_geom::Matrix3DTI,
    NULL, &AS3::fl_geom::Matrix3DTI,
    &AS3::fl_geom::PerspectiveProjectionTI,
    NULL, &AS3::fl_geom::PerspectiveProjectionTI,
    &AS3::fl_geom::RectangleTI,
    &AS3::fl_geom::Matrix3DTI, &AS3::fl_display::DisplayObjectTI,
};

const ThunkInfo Transform::ti[12] = {
    {TFunc_Instances_Transform_colorTransformGet::Func, &Transform::tit[0], "colorTransform", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0,
     NULL},
    {TFunc_Instances_Transform_colorTransformSet::Func, &Transform::tit[1], "colorTransform", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0,
     NULL},
    {TFunc_Instances_Transform_concatenatedColorTransformGet::Func, &Transform::tit[3], "concatenatedColorTransform", NULL,
     Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Transform_concatenatedMatrixGet::Func, &Transform::tit[4], "concatenatedMatrix", NULL, Abc::NS_Public, CT_Get, 0, 0,
     0, 0, NULL},
    {TFunc_Instances_Transform_matrixGet::Func, &Transform::tit[5], "matrix", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Transform_matrixSet::Func, &Transform::tit[6], "matrix", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Transform_matrix3DGet::Func, &Transform::tit[8], "matrix3D", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Transform_matrix3DSet::Func, &Transform::tit[9], "matrix3D", NULL, Abc::NS_Public, CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Transform_perspectiveProjectionGet::Func, &Transform::tit[11], "perspectiveProjection", NULL, Abc::NS_Public,
     CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Transform_perspectiveProjectionSet::Func, &Transform::tit[12], "perspectiveProjection", NULL, Abc::NS_Public,
     CT_Set, 1, 1, 0, 0, NULL},
    {TFunc_Instances_Transform_pixelBoundsGet::Func, &Transform::tit[14], "pixelBounds", NULL, Abc::NS_Public, CT_Get, 0, 0, 0, 0, NULL},
    {TFunc_Instances_Transform_getRelativeMatrix3D::Func, &Transform::tit[15], "getRelativeMatrix3D", NULL, Abc::NS_Public, CT_Method, 1,
     1, 0, 0, NULL},
};

Transform::Transform(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

void Transform::MakeObject(Value &result, Traits &t) {
    result = MakeInstance(static_cast<Transform &>(t));
}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

Transform::Transform(VM &vm, const ClassInfo &ci) : fl::Object(vm, ci) {}

Pickable<Traits> Transform::MakeClassTraits(VM &vm) {
    MemoryHeap *mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(SF_HEAP_NEW(mh) Transform(vm, AS3::fl_geom::TransformCI));
    Pickable<InstanceTraits::Traits> itr(SF_HEAP_NEW(mh) InstanceTraitsType(vm, AS3::fl_geom::TransformCI));
    ctr->SetInstanceTraits(itr);

    // The class takes care of its traits: nothing has to keep what is made here.
    Pickable<Class> cl(SF_HEAP_NEW(mh) ClassType(*ctr));
    return ctr;
}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_geom {

const TypeInfo TransformTI = {
    TypeInfo::CompileTime,
    sizeof(ClassTraits::fl_geom::Transform::InstanceType),
    0, 0, 12, 0,
    "Transform", "flash.geom", &AS3::fl::ObjectTI,
    TypeInfo::None
};

const ClassInfo TransformCI = {
    &TransformTI,
    ClassTraits::fl_geom::Transform::MakeClassTraits,
    NULL,
    NULL,
    InstanceTraits::fl_geom::Transform::ti,
    NULL,
};

}}}}  // namespace Scaleform::GFx::AS3::fl_geom
