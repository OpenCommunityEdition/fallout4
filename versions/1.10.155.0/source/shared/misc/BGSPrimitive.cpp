#include <math.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/bgsprimitive.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\Misc\\BGSPrimitive.cpp"
extern SettingT<INISettingCollection> fLinePrimitiveWidth;

SettingT<INISettingCollection> fLinePrimitiveWidth("fLinePrimitiveWidth:Display", 8.0f);
#ifndef BETAVERSION
NiColorA BGSPrimitive::Color = NiColorA::WHITE;
#endif

BGSPrimitive::BGSPrimitive() {}

BGSPrimitive::~BGSPrimitive() {}

void BGSPrimitive::ClearGeometryData() {}

void BGSPrimitive::Build() {}

BGSPrimitivePlane *BGSPrimitive::CreatePlane(const NiPoint2 &aSize, const NiColorA &aColor) {
    AutoMemContext tempMemContext(MC_RENDER_PRIMITIVE, true, BS_FILE, 135);
    BGSPrimitivePlane *pprimitive = new BGSPrimitivePlane;
    pprimitive->Radii.x = aSize.x * 0.5f;
    pprimitive->Radii.y = 1.0f;
    pprimitive->Radii.z = aSize.y * 0.5f;
    pprimitive->SetColor(aColor);
    pprimitive->eType = PRIMITIVE_PLANE;
    return pprimitive;
}

BGSPrimitiveLine *BGSPrimitive::CreateLine(float fLength, const NiColorA &aColor) {
    AutoMemContext tempMemContext(MC_RENDER_PRIMITIVE, false, __FILE__, __LINE__);
    BGSPrimitiveLine *pprimitive = new BGSPrimitiveLine;
    NiPoint3 Radii(fLength, fLinePrimitiveWidth.uValue.f, fLinePrimitiveWidth.uValue.f);
    pprimitive->eType = PRIMITIVE_LINE;
    pprimitive->SetRadii(Radii);
    pprimitive->SetColor(aColor);
    return pprimitive;
}

BGSPrimitiveBox *BGSPrimitive::CreateBox(const NiPoint3 &aSize, const NiColorA &aColor) {
    AutoMemContext tempMemContext(MC_RENDER_PRIMITIVE, true, BS_FILE, 166);
    BGSPrimitiveBox *pprimitive = new BGSPrimitiveBox;
    NiPoint3 size(aSize.x * 0.5f, aSize.y * 0.5f, aSize.z * 0.5f);
    pprimitive->eType = PRIMITIVE_BOX;
    pprimitive->SetRadii(size);
    pprimitive->SetColor(aColor);
    return pprimitive;
}

BGSPrimitiveSphere *BGSPrimitive::CreateSphere(float afRadius, const NiColorA &aColor) {
    AutoMemContext tempMemContext(MC_RENDER_PRIMITIVE, true, BS_FILE, 181);
    BGSPrimitiveSphere *pprimitive = new BGSPrimitiveSphere;
    pprimitive->eType = PRIMITIVE_SPHERE;
    pprimitive->Radii.x = pprimitive->Radii.y = pprimitive->Radii.z = fabsf(afRadius);
    pprimitive->SetColor(aColor);
    return pprimitive;
}

BGSPrimitiveLine::BGSPrimitiveLine() {
    eType = BGSPrimitive::PRIMITIVE_LINE;
}

void BGSPrimitiveLine::SetRadii(const NiPoint3 &aRadii) {
    NiPoint3 line(fLinePrimitiveWidth.uValue.f, fLinePrimitiveWidth.uValue.f, fLinePrimitiveWidth.uValue.f);
    line.x = fabsf(aRadii.x);
    Radii.y = fabsf(line.y);
    Radii.z = fabsf(line.z);
    Radii.x = fabsf(line.x);
}

BGSPrimitivePlane::BGSPrimitivePlane() {
    eType = BGSPrimitive::PRIMITIVE_PLANE;
}

void BGSPrimitivePlane::SetColor(const NiColorA &aColor) {
    Color = aColor;
}

bool BGSPrimitivePlane::IsInside(const NiPoint3 &aPoint) const {
    if (aPoint.x < -Radii.x || aPoint.y < -Radii.y || aPoint.z < -Radii.z)
        return false;
    if (aPoint.x > Radii.x || aPoint.y > Radii.y || aPoint.z > Radii.z)
        return false;
    return true;
}

BGSPrimitiveBox::BGSPrimitiveBox() {
    eType = BGSPrimitive::PRIMITIVE_BOX;
}

void BGSPrimitiveBox::SetColor(const NiColorA &aColor) {
    Color = aColor;
}

void BGSPrimitiveBox::SetRadii(const NiPoint3 &aRadii) {
    Radii = NiPoint3(fabsf(aRadii.x), fabsf(aRadii.y), fabsf(aRadii.z));
}

bool BGSPrimitiveBox::IsInside(const NiPoint3 &aPoint) const {
    if (aPoint.x < -Radii.x || aPoint.y < -Radii.y || aPoint.z < -Radii.z)
        return false;
    if (aPoint.x > Radii.x || aPoint.y > Radii.y || aPoint.z > Radii.z)
        return false;
    return true;
}

BGSPrimitiveSphere::BGSPrimitiveSphere() {
    eType = BGSPrimitive::PRIMITIVE_SPHERE;
}

bool BGSPrimitiveSphere::IsInside(const NiPoint3 &aPoint) const {
    return Radii.x * Radii.x > aPoint.x * aPoint.x + aPoint.y * aPoint.y + aPoint.z * aPoint.z;
}

void BGSPrimitiveSphere::SetColor(const NiColorA &aColor) {
    Color = aColor;
}

void BGSPrimitiveSphere::SetRadius(float fRadius) {
    Radii.z = fabsf(fRadius);
    Radii.y = Radii.z;
    Radii.x = Radii.z;
}

void BGSPrimitiveEllipsoid::SetRadii(const NiPoint3 &aRadii) {
    Radii = NiPoint3(fabsf(aRadii.x), fabsf(aRadii.y), fabsf(aRadii.z));
}

BGSPrimitiveEllipsoid::BGSPrimitiveEllipsoid() {
    eType = BGSPrimitive::PRIMITIVE_ELLIPSOID;
}
