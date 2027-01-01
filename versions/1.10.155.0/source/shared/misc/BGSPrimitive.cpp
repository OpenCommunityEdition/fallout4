#include <math.h>
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/bgsprimitive.h"

SettingT<INISettingCollection> fLinePrimitiveWidth("fLinePrimitiveWidth:Display", 8.0f);

BGSPrimitive::BGSPrimitive() {
    spNode = 0;
}

BGSPrimitive::~BGSPrimitive() {}

void BGSPrimitive::ClearGeometryData() {}

void BGSPrimitive::Build() {}

BGSPrimitiveLine::BGSPrimitiveLine() {
    eType = BGSPrimitive::PRIMITIVE_LINE;
}

BGSPrimitivePlane::BGSPrimitivePlane() {
    eType = BGSPrimitive::PRIMITIVE_PLANE;
}

BGSPrimitiveBox::BGSPrimitiveBox() {
    eType = BGSPrimitive::PRIMITIVE_BOX;
}

BGSPrimitiveSphere::BGSPrimitiveSphere() {
    eType = BGSPrimitive::PRIMITIVE_SPHERE;
}

bool BGSPrimitiveSphere::IsInside(const NiPoint3 &aPoint) const {
    return Radii.x * Radii.x > aPoint.x * aPoint.x + aPoint.y * aPoint.y + aPoint.z * aPoint.z;
}

void BGSPrimitiveSphere::SetRadius(float fRadius) {
    Radii.z = fabsf(fRadius);
    Radii.y = Radii.z;
    Radii.x = Radii.z;
}

BGSPrimitiveEllipsoid::BGSPrimitiveEllipsoid() {
    eType = BGSPrimitive::PRIMITIVE_ELLIPSOID;
}
