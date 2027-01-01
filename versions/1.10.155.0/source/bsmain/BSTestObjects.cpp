#include "bsmain/bstestobjects.h"
#include "bsshader/bsshaderutil.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern NiColorA RED;
extern NiColorA GREEN;
extern NiColorA BLUE;

NiAVObject *BSTestObjects::CreateSquare(float afRadius, const NiPoint3 *apCenter, const NiColorA *apColor) {
    return 0;
}

NiAVObject *BSTestObjects::CreateBox(const NiPoint3 &arCenter, float afRadius, const NiColorA *apColor) {
    NiPoint3 kPoint3(arCenter.x, arCenter.y - afRadius, arCenter.z);
    NiPoint3 kPoint32(arCenter.x, arCenter.y + afRadius, arCenter.z);
    return CreateBox(kPoint3, kPoint32, afRadius, afRadius, afRadius, afRadius, apColor, apColor);
}

NiAVObject *BSTestObjects::CreateSphere(float afRadius, unsigned short aiSlices, unsigned short aiStacks, const NiColorA *apColor) {
    return BSShaderUtil::GenerateSphere(afRadius, *(apColor ? apColor : &NiColorA::WHITE), *(apColor ? apColor : &NiColorA::WHITE),
        aiSlices, aiStacks);
}

NiAVObject *BSTestObjects::CreateTorus(float afInnerRadius, float afOuterRadius, unsigned short aiSlices, unsigned short aiStacks,
                                       const NiColorA *apColor) {
    return 0;
}

NiAVObject *BSTestObjects::CreateCylinder(float afBaseRadius, float afTopRadius, float afHeight, unsigned short aiSlices,
                                          unsigned short aiStacks, const NiColorA *apColor) {
    return 0;
}

NiAVObject *BSTestObjects::CreateCircle(float afRadius, unsigned short asSegments, const NiColorA *apColor) {
    return 0;
}

NiAVObject *BSTestObjects::CreateCoordinateJack(float afScale) {
    return 0;
}

NiAVObject *BSTestObjects::CreateArrow(float afLength, const NiColorA *apColor) {
    return 0;
}

NiAVObject *BSTestObjects::CreateDirArrow(const NiPoint3 &arDir, const NiColorA *apColor) {
    return 0;
}

NiAVObject *BSTestObjects::Create3DArrow(const NiPoint3 &arStart, const NiPoint3 &arFinish, float afSize, float afHeight,
                                         const NiColorA *apStartColor, const NiColorA *apEndColor) {
    return 0;
}

const NiColorA &BSTestObjects::GetRed() {
    return RED;
}

const NiColorA &BSTestObjects::GetGreen() {
    return GREEN;
}

const NiColorA &BSTestObjects::GetBlue() {
    return BLUE;
}
