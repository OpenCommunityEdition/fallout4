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

bool BGSPrimitiveSphere::IsInside(const NiPoint3 &aPoint) const {
    return Radii.x * Radii.x > aPoint.x * aPoint.x + aPoint.y * aPoint.y + aPoint.z * aPoint.z;
}

void BGSPrimitiveSphere::SetRadius(float fRadius) {
    Radii.z = fabsf(fRadius);
    Radii.y = Radii.z;
    Radii.x = Radii.z;
}
