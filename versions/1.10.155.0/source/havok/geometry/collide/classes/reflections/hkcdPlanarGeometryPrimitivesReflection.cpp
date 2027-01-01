#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea000
// hkcdPlanarGeometryPrimitives::Plane::staticClass   hkcdplanargeometryprimitivesreflection.cpp:82
namespace f4m_141dea010 {
extern unsigned char hkcdPlanarGeometryPrimitivesPlaneClass_f[];

void* hkcdPlanarGeometryPrimitives_Plane_staticClass()
{
    return hkcdPlanarGeometryPrimitivesPlaneClass_f;
}
}   // namespace f4m_141dea010

// @f4 0x141dea010
// finishLoadedObjecthkcdPlanarGeometryPrimitivesPlane   hkcdplanargeometryprimitivesreflection.cpp:89
namespace f4m_141dea020 {
// src: PC_PDB_2019 0x141dea020
extern "C" void hkcdPlanarGeometryPrimitives_Plane_ctor(void* p);

extern "C" void finishLoadedObjecthkcdPlanarGeometryPrimitivesPlane_f(void* p) {
    if (p) hkcdPlanarGeometryPrimitives_Plane_ctor(p);
}
}   // namespace f4m_141dea020

// @f4 0x141dea030
// cleanupLoadedObjecthkcdPlanarGeometryPrimitivesPlane   hkcdplanargeometryprimitivesreflection.cpp:95
namespace f4m_141dea040 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdPlanarGeometryPrimitivesPlane_f() {
}
}   // namespace f4m_141dea040

// @f4 0x141dea040
// hkcdPlanarGeometryPrimitives::Plane::operator new   hkcdplanargeometryprimitives.h:62
namespace f4m_141dea050 {
namespace hkcdPlanarGeometryPrimitives {
class Plane {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hkcdPlanarGeometryPrimitives::Plane::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dea050

// @f4 0x142b01e90
// `dynamic initializer for 'hkcdPlanarGeometryPrimitivesPlaneClass''   hkcdplanargeometryprimitivesreflection.cpp:79
namespace f4m_142b01ea0 {
// src: reasoned
extern uint8_t hkcdPlanarGeometryPrimitivesPlaneClass_f[];
// src: reasoned
extern uint8_t hkcdPlanarGeometryPrimitives_Plane_Members[];

// src: reasoned
extern void* hkClass_ctor(
    void* outClass,
    const char* className,
    const void* parentClass,
    int32_t objectSize,
    const void* implementedInterfaces,
    int32_t numImplementedInterfaces,
    const void* declaredEnums,
    int32_t numDeclaredEnums,
    const void* declaredMembers,
    int32_t numDeclaredMembers,
    const void* defaults,
    const void* attributes,
    uint32_t flags,
    uint32_t describedVersion);

// hkcdPlanarGeometryPrimitivesPlane  // src: string in executable
void RegisterHkClass_hkcdPlanarGeometryPrimitivesPlane() {
    hkClass_ctor(
        hkcdPlanarGeometryPrimitivesPlaneClass_f,
        "hkcdPlanarGeometryPrimitivesPlane",
        0,
        0x40,
        0,
        0,
        0,
        0,
        hkcdPlanarGeometryPrimitives_Plane_Members,
        2,
        0,
        0,
        0,
        0);
}
}   // namespace f4m_142b01ea0
