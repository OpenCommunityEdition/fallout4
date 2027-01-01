#pragma once
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_colortransform.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_perspectiveprojection.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_point.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.h"
#include "scaleform/gfx/as3/obj/geom/as3_obj_geom_vector3d.h"
#include <math.h>

// What the combined source of the package fl_geom has inline: the default arguments of its methods and the constructors of its instances, for MakeInstance.

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Impl {

template <>
inline double GetMethodDefArg<Instances::fl_geom::Matrix, 2, 2, double>(StringManager &) {
    return 0;
}

template <>
inline double GetMethodDefArg<Instances::fl_geom::Matrix, 2, 3, double>(StringManager &) {
    return 0;
}

template <>
inline double GetMethodDefArg<Instances::fl_geom::Matrix, 2, 4, double>(StringManager &) {
    return 0;
}

template <>
inline double GetMethodDefArg<Instances::fl_geom::Matrix, 3, 2, double>(StringManager &) {
    return 0;
}

template <>
inline double GetMethodDefArg<Instances::fl_geom::Matrix, 3, 3, double>(StringManager &) {
    return 0;
}

template <>
inline double GetMethodDefArg<Instances::fl_geom::Matrix, 3, 4, double>(StringManager &) {
    return 0;
}

template <>
inline ASString GetMethodDefArg<Instances::fl_geom::Matrix3D, 10, 0, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("eulerAngles", 11);
}

template <>
inline ASString GetMethodDefArg<Instances::fl_geom::Matrix3D, 21, 1, const ASString &>(StringManager &sm) {
    return sm.CreateConstString("eulerAngles", 11);
}

}  // namespace Impl

inline Instances::fl_geom::ColorTransform::ColorTransform(InstanceTraits::Traits &t) : Object(t) {
    redMultiplier = 1;
    greenMultiplier = 1;
    blueMultiplier = 1;
    alphaMultiplier = 1;
    redOffset = 0;
    greenOffset = 0;
    blueOffset = 0;
    alphaOffset = 0;
}

inline Instances::fl_geom::Matrix::Matrix(InstanceTraits::Traits &t) : Object(t), a(0), b(0), c(0), d(0), tx(0), ty(0) { }

inline Instances::fl_geom::PerspectiveProjection::PerspectiveProjection(InstanceTraits::Traits &t) :
    Object(t), projectionCenter(250, 250), fieldOfView(55), pDispObj(NULL) {
    focalLength = 250 / tan(fieldOfView / 2 * 3.141592653589793 / 180);
}

inline Instances::fl_geom::Point::Point(InstanceTraits::Traits &t) : Object(t), x(0), y(0) { }

inline Instances::fl_geom::Rectangle::Rectangle(InstanceTraits::Traits &t) : Object(t), height(0), width(0), x(0), y(0) { }

inline Instances::fl_geom::Transform::Transform(InstanceTraits::Traits &t) : Object(t), pDispObj(NULL) { }

inline Instances::fl_geom::Vector3D::Vector3D(InstanceTraits::Traits &t) : Object(t), x(0), y(0), z(0), w(0) { }

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
