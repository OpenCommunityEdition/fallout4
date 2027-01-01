#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"

class NiAVObject;
class NiPoint3;

class BSTestObjects {
public:
    static NiAVObject *CreateBox(const NiPoint3 &arLeftCorner, const NiPoint3 &arRightCorner, float afForwardDepth, float afBackwardDepth, float afUpwardHeight, float afDownwardHeight, const NiColorA *apLeftColor, const NiColorA *apRightColor);
    static NiAVObject *CreateBox(const NiPoint3 &arCenter, float afRadius, const NiColorA *apColor);
    static NiAVObject *CreateBox(const NiPoint3 &arExtents, const NiColorA *apColor);
    static NiAVObject *CreateTexturedBox(const NiPoint3 &arLeftCorner, const NiPoint3 &arRightCorner, float afForwardDepth, float afBackwardDepth, float afUpwardHeight, float afDownwardHeight, const NiColorA *apLeftColor, const NiColorA *apRightColor);
    static NiAVObject *CreateSquare(float afRadius, const NiPoint3 *apCenter, const NiColorA *apColor);
    static NiAVObject *CreateSphere(float afRadius, unsigned short aiSlices, unsigned short aiStacks, const NiColorA *apColor);
    static NiAVObject *CreateTorus(float afInnerRadius, float afOuterRadius, unsigned short aiSlices, unsigned short aiStacks, const NiColorA *apColor);
    static NiAVObject *CreateCylinder(float afBaseRadius, float afTopRadius, float afHeight, unsigned short aiSlices, unsigned short aiStacks, const NiColorA *apColor);
    static NiAVObject *CreateCappedCylinder(float afBaseRadius, float afTopRadius, float afHeight, unsigned short aiSlices, unsigned short aiStacks, const NiColorA *apColor);
    static NiAVObject *CreateCircle(float afRadius, unsigned short asSegments, const NiColorA *apColor);
    static NiAVObject *CreateCoordinateJack(float afScale);
    static NiAVObject *CreateArrow(float afLength, const NiColorA *apColor);
    static NiAVObject *CreateDirArrow(const NiPoint3 &arDir, const NiColorA *apColor);
    static NiAVObject *Create3DArrow(const NiPoint3 &arStart, const NiPoint3 &arFinish, float afSize, float afHeight, const NiColorA *apStartColor, const NiColorA *apEndColor);
    static const NiColorA &GetRed();
    static const NiColorA &GetGreen();
    static const NiColorA &GetBlue();
    static const NiColorA &GetColor(unsigned int aiIndex) { return pColorA[aiIndex % 10]; }
    static const char *GetColorName(unsigned int aiIndex);
    static const NiColorA pColorA[10];
    static const char *pColorNames[10];
};
