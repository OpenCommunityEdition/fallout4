#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpSphereRepShape : public hkpShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpSphereRepShape);
    static const hkClass &staticClass();
    hkpSphereRepShape(hkFinishLoadedObjectFlag flag) : hkpShape(flag) {}
    hkpSphereRepShape(hkcdShapeType::ShapeTypeEnum);
    hkpSphereRepShape();
    static const hkInternalClassMember Members[];
};
