#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkDebugDisplayHandler;
class hkRotationf;
class hkVector4f;

class hkpPrimitiveDrawer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPrimitiveDrawer);
    hkpPrimitiveDrawer();
    void setDisplayHandler(hkDebugDisplayHandler *);
    void displayOrientedPoint(const hkVector4f &, const hkRotationf &, float, unsigned int, int, int);
    void displayArrow(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, float, int, int);
    void displayCone(float, const hkVector4f &, const hkVector4f &, const hkVector4f &, int, unsigned int, float, int, int);
    void displayPlane(const hkVector4f &, const hkVector4f &, const hkVector4f &, unsigned int, float, int, int);
    void drawSemiCircle(const hkVector4f &, hkVector4f &, hkVector4f &, float, float, float, int, unsigned int, int, int);
protected:
    hkDebugDisplayHandler *m_displayHandler;
};
