#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_colortransform.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_perspectiveprojection.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_point.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_vector3d.h"
#include "scaleform/render/render_matrix2x4.h"

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

Point::Point(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), x(0.0), y(0.0) {}

void ColorTransform::colorGet(unsigned long &arValue) {
    arValue = (static_cast<unsigned char>(static_cast<__int64>(redOffset)) << 8 | static_cast<unsigned char>(static_cast<__int64>(greenOffset))) << 8 | static_cast<unsigned char>(static_cast<__int64>(blueOffset));
}

void Point::lengthGet(double &arValue) {
    arValue = sqrt(x * x + y * y);
}

Transform::Transform(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), pDispObj(0) {}

void ColorTransform::concat(const Value &arValue, ColorTransform *apColorTransform) {
    redOffset = redMultiplier * apColorTransform->redOffset + redOffset;
    blueOffset = blueMultiplier * apColorTransform->blueOffset + blueOffset;
    greenOffset = greenMultiplier * apColorTransform->greenOffset + greenOffset;
    alphaOffset = alphaMultiplier * apColorTransform->alphaOffset + alphaOffset;
    redMultiplier *= apColorTransform->redMultiplier;
    greenMultiplier *= apColorTransform->greenMultiplier;
    blueMultiplier *= apColorTransform->blueMultiplier;
    alphaMultiplier *= apColorTransform->alphaMultiplier;
}

void PerspectiveProjection::focalLengthGet(double &arValue) {
    arValue = focalLength;
}

Vector3D::Vector3D(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), x(0.0), y(0.0), z(0.0), w(0.0) {}

Rectangle::Rectangle(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), height(0.0), width(0.0), x(0.0), y(0.0) {}

void Vector3D::lengthGet(double &arValue) {
    arValue = sqrt(x * x + y * y + z * z);
}

void Rectangle::bottomGet(double &arValue) {
    arValue = y + height;
}

void Vector3D::lengthSquaredGet(double &arValue) {
    arValue = x * x + y * y + z * z;
}

void Rectangle::bottomSet(const Value &arValue, double adValue) {
    height = adValue - y;
}

void Vector3D::xSet(const Value &arValue, double adValue) {
    x = adValue;
}

void Point::offset(const Value &arValue, double adValue, double adValue2) {
    x = adValue + x;
    y = adValue2 + y;
}

void PerspectiveProjection::fieldOfViewGet(double &arValue) {
    arValue = fieldOfView;
}

Matrix::Matrix(InstanceTraits::Traits &arTraits) : fl::Object(arTraits), a(0.0), b(0.0), c(0.0), d(0.0), tx(0.0), ty(0.0) {}

void Matrix3D::determinantGet(double &arValue) {
    arValue = mat4.GetDeterminant();
}

void Vector3D::xGet(double &arValue) {
    arValue = x;
}

void Vector3D::ySet(const Value &arValue, double adValue) {
    y = adValue;
}

void Vector3D::yGet(double &arValue) {
    arValue = y;
}

void Rectangle::leftGet(double &arValue) {
    arValue = x;
}

void Vector3D::zSet(const Value &arValue, double adValue) {
    z = adValue;
}

void Rectangle::leftSet(const Value &arValue, double adValue) {
    double dX = x;
    x = adValue;
    width = dX - adValue + width;
}

void Vector3D::zGet(double &arValue) {
    arValue = z;
}

void Rectangle::rightGet(double &arValue) {
    arValue = x + width;
}

void Vector3D::wSet(const Value &arValue, double adValue) {
    w = adValue;
}

void Rectangle::rightSet(const Value &arValue, double adValue) {
    width = adValue - x;
}

void Vector3D::wGet(double &arValue) {
    arValue = w;
}

void Rectangle::topGet(double &arValue) {
    arValue = y;
}

void Rectangle::topSet(const Value &arValue, double adValue) {
    double dY = y;
    y = adValue;
    height = dY - adValue + height;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

Point::Point(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Matrix::rotate(const Value &arValue, double adValue) {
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

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom {

Point::Point(ClassTraits::Traits &arTraits) : Class(arTraits) {}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Rectangle::contains(bool &arValue, double adValue, double adValue2) {
    if (x + width > adValue && adValue >= x && y + height > adValue2 && adValue2 >= y)
        arValue = true;
    else
        arValue = false;
}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom {

void Point::distance(double &arValue, Instances::fl_geom::Point *apPoint, Instances::fl_geom::Point *apPoint2) {
    arValue = sqrt((apPoint->x - apPoint2->x) * (apPoint->x - apPoint2->x) + (apPoint->y - apPoint2->y) * (apPoint->y - apPoint2->y));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

ColorTransform::ColorTransform(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

ColorTransform::ColorTransform(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

PerspectiveProjection::PerspectiveProjection(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

Point::Point(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

PerspectiveProjection::PerspectiveProjection(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Matrix::SetMatrix(const Render::Matrix2x4<double> &arMatrix2x4) {
    a = arMatrix2x4.M[0][0];
    b = arMatrix2x4.M[1][0];
    c = arMatrix2x4.M[0][1];
    d = arMatrix2x4.M[1][1];
    tx = arMatrix2x4.M[0][3];
    ty = arMatrix2x4.M[1][3];
}

void Rectangle::inflate(const Value &arValue, double adValue, double adValue2) {
    x -= adValue;
    width = adValue * 2.0 + width;
    y -= adValue2;
    height = adValue2 * 2.0 + height;
}

void Vector3D::normalize(double &arValue) {
    double dSqrt = sqrt(x * x + y * y + z * z);
    arValue = dSqrt;
    x /= dSqrt;
    y /= arValue;
    z /= arValue;
}

void Vector3D::project(const Value &arValue) {
    x /= w;
    y /= w;
    z /= w;
}

void Rectangle::offset(const Value &arValue, double adValue, double adValue2) {
    x = adValue + x;
    y = adValue2 + y;
}

void Rectangle::setEmpty(const Value &arValue) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

Matrix::Matrix(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

Matrix::Matrix(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

Vector3D::Vector3D(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_geom {

void Transform::AS3Constructor(unsigned int auiValue, const Value *apValue) {}

}}}}}  // namespace Scaleform::GFx::AS3::Instances::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_geom {

void Vector3D::distance(double &arValue, Instances::fl_geom::Vector3D *apVector3D, Instances::fl_geom::Vector3D *apVector3D2) {
    arValue = sqrt((apVector3D->x - apVector3D2->x) * (apVector3D->x - apVector3D2->x) + (apVector3D->y - apVector3D2->y) * (apVector3D->y - apVector3D2->y) + (apVector3D->z - apVector3D2->z) * (apVector3D->z - apVector3D2->z));
}

}}}}}  // namespace Scaleform::GFx::AS3::Classes::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

Transform::Transform(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

Transform::Transform(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

Vector3D::Vector3D(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

Rectangle::Rectangle(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

Rectangle::Rectangle(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl_geom {

Matrix3D::Matrix3D(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits::fl_geom

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_geom {

Matrix3D::Matrix3D(VM &arVM, const ClassInfo &arClassInfo) : fl::Object(arVM, arClassInfo) {}

}}}}}  // namespace Scaleform::GFx::AS3::ClassTraits::fl_geom
