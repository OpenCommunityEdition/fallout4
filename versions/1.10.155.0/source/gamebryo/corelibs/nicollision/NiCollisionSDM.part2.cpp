#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141bdfa40
// NiCollisionSDM::NiCollisionSDM   nicollisionsdm.cpp:20
namespace f4m_141bdfa50 {
extern int siCounter;

void NiCollisionSDM_Init();
void NiCollisionSDM_Shutdown();
void NiStaticDataManager_AddLibrary(void (*init)(), void (*shutdown)());

// src: reasoned; registers the init and shutdown functions on the first use (a reference-counted static setup). Name unknown.
void* NiCollisionSDM_ctor(void* object)
{
    if (siCounter++ == 0) {
        NiStaticDataManager_AddLibrary(NiCollisionSDM_Init, NiCollisionSDM_Shutdown);
    }
    return object;
}
}   // namespace f4m_141bdfa50

// @f4 0x141bdfa80
// NiCollisionSDM::Init   nicollisionsdm.cpp:28
namespace f4m_141bdfa90 {
// These routines are registered by address. Their call signatures belong to the dispatch sites.
typedef void (*CollisionRoutine)();
enum VolumeKind { Sphere, Box, Capsule, Lozenge, Union, HalfSpace, VolumeCount };

typedef CollisionRoutine VolumeRow[VolumeCount];

typedef VolumeRow VolumePairs[VolumeCount];
void* NiMalloc(size_t bytes);
void NiStream_RegisterLoader(const char* name, CollisionRoutine factory);
extern bool NiCollisionSDM_ms_bInitialized;
extern VolumeRow* NiBoundingVolume_ms_pfnTestFuncTable;
extern VolumeRow* NiBoundingVolume_ms_pfnFindFuncTable;
extern VolumeRow* NiBoundingVolume_ms_pfnTriTestFuncTable;
extern VolumeRow* NiBoundingVolume_ms_pfnTriFindFuncTable;
extern CollisionRoutine NiBoundingVolume_ms_pfnConvertToSphereBV_Fast;
extern CollisionRoutine NiBoundingVolume_ms_pfnConvertToSphereBV_Safe;
extern CollisionRoutine NiBoundingVolume_ms_pfnConvertToBoxBV;
extern CollisionRoutine DAT_145c0a798;
extern CollisionRoutine DAT_145c0a7a0;
extern CollisionRoutine DAT_145c0a7b8;
extern CollisionRoutine DAT_145c0a7a8;
extern CollisionRoutine NiBoundingVolume_ms_apfnLoaders;
extern CollisionRoutine DAT_145c0a7b0;
void NiCollisionData_CreateObject();
void NiBoxBV_CreateFromStream();
void NiBoxBV_BoxSphereTestIntersect();
void NiBoxBV_BoxBoxTestIntersect();
void NiBoxBV_BoxCapsuleTestIntersect();
void NiBoxBV_BoxTriTestIntersect();
void NiCapsuleBV_CreateFromStream();
void NiCapsuleBV_CapsuleSphereTestIntersect();
void NiCapsuleBV_CapsuleCapsuleTestIntersect();
void NiCapsuleBV_CapsuleTriTestIntersect();
void NiHalfSpaceBV_CreateFromStream();
void NiHalfSpaceBV_HalfSpaceSphereTestIntersect();
void NiHalfSpaceBV_HalfSpaceBoxTestIntersect();
void NiHalfSpaceBV_HalfSpaceCapsuleTestIntersect();
void NiHalfSpaceBV_HalfSpaceHalfSpaceTestIntersect();
void NiHalfSpaceBV_HalfSpaceTriTestIntersect();
void NiSphereBV_CreateFromStream();
void NiSphereBV_ConvertLozengeToSphereBoundingVolume();
void NiSphereBV_SphereSphereTestIntersect();
void NiSphereBV_SphereTriTestIntersect();
void NiSphereBV_SphereSphereFindIntersect();
void NiUnionBV_CreateFromStream();
void NiUnionBV_UnionOtherTestIntersect();
void NiUnionBV_UnionUnionTestIntersect();
void NiUnionBV_UnionTriTestIntersect();
void NiCollisionConvert_ConvertToSphereBV_Fast();
void NiCollisionConvert_ConvertToSphereBV_Safe();
void NiCollisionConvert_ConvertToBoxBV();

// src: NiCollisionData stream registration and the six-by-six volume dispatch tables.
void InitializeCollisionTypes()
{
    if (NiCollisionSDM_ms_bInitialized)
        return;
    NiCollisionSDM_ms_bInitialized = true;
    NiStream_RegisterLoader("NiCollisionData", NiCollisionData_CreateObject);

    DAT_145c0a798 = NiBoxBV_CreateFromStream;
    DAT_145c0a7a0 = NiCapsuleBV_CreateFromStream;
    DAT_145c0a7b8 = NiHalfSpaceBV_CreateFromStream;
    DAT_145c0a7a8 = NiSphereBV_ConvertLozengeToSphereBoundingVolume;
    NiBoundingVolume_ms_apfnLoaders = NiSphereBV_CreateFromStream;
    DAT_145c0a7b0 = NiUnionBV_CreateFromStream;

    VolumeRow* tests = static_cast<VolumeRow*>(NiMalloc(sizeof(VolumePairs)));
    tests[Sphere][Sphere] = NiSphereBV_SphereSphereTestIntersect;
    tests[Sphere][Box] = 0;
    tests[Sphere][Capsule] = 0;
    tests[Sphere][Lozenge] = 0;
    tests[Sphere][Union] = 0;
    tests[Sphere][HalfSpace] = 0;

    tests[Box][Sphere] = NiBoxBV_BoxSphereTestIntersect;
    tests[Box][Box] = NiBoxBV_BoxBoxTestIntersect;
    tests[Box][Capsule] = NiBoxBV_BoxCapsuleTestIntersect;
    tests[Box][Lozenge] = 0;
    tests[Box][Union] = 0;
    tests[Box][HalfSpace] = 0;

    tests[Capsule][Sphere] = NiCapsuleBV_CapsuleSphereTestIntersect;
    tests[Capsule][Box] = 0;
    tests[Capsule][Capsule] = NiCapsuleBV_CapsuleCapsuleTestIntersect;
    tests[Capsule][Lozenge] = 0;
    tests[Capsule][Union] = 0;
    tests[Capsule][HalfSpace] = 0;

    tests[Lozenge][Sphere] = 0;
    tests[Lozenge][Box] = 0;
    tests[Lozenge][Capsule] = 0;
    tests[Lozenge][Lozenge] = 0;
    tests[Lozenge][Union] = 0;
    tests[Lozenge][HalfSpace] = 0;

    tests[Union][Sphere] = NiUnionBV_UnionOtherTestIntersect;
    tests[Union][Box] = NiUnionBV_UnionOtherTestIntersect;
    tests[Union][Capsule] = NiUnionBV_UnionOtherTestIntersect;
    tests[Union][Lozenge] = 0;
    tests[Union][Union] = NiUnionBV_UnionUnionTestIntersect;
    tests[Union][HalfSpace] = NiUnionBV_UnionOtherTestIntersect;

    tests[HalfSpace][Sphere] = NiHalfSpaceBV_HalfSpaceSphereTestIntersect;
    tests[HalfSpace][Box] = NiHalfSpaceBV_HalfSpaceBoxTestIntersect;
    tests[HalfSpace][Capsule] = NiHalfSpaceBV_HalfSpaceCapsuleTestIntersect;
    tests[HalfSpace][Lozenge] = 0;
    tests[HalfSpace][Union] = 0;
    tests[HalfSpace][HalfSpace] = NiHalfSpaceBV_HalfSpaceHalfSpaceTestIntersect;

    VolumeRow* intersections = static_cast<VolumeRow*>(NiMalloc(sizeof(VolumePairs)));
    intersections[Sphere][Sphere] = NiSphereBV_SphereSphereFindIntersect;
    intersections[Sphere][Box] = 0;
    intersections[Sphere][Capsule] = 0;
    intersections[Sphere][Lozenge] = 0;
    intersections[Sphere][Union] = 0;
    intersections[Sphere][HalfSpace] = 0;

    intersections[Box][Sphere] = 0;
    intersections[Box][Box] = 0;
    intersections[Box][Capsule] = 0;
    intersections[Box][Lozenge] = 0;
    intersections[Box][Union] = 0;
    intersections[Box][HalfSpace] = 0;

    intersections[Capsule][Sphere] = 0;
    intersections[Capsule][Box] = 0;
    intersections[Capsule][Capsule] = 0;
    intersections[Capsule][Lozenge] = 0;
    intersections[Capsule][Union] = 0;
    intersections[Capsule][HalfSpace] = 0;

    intersections[Lozenge][Sphere] = 0;
    intersections[Lozenge][Box] = 0;
    intersections[Lozenge][Capsule] = 0;
    intersections[Lozenge][Lozenge] = 0;
    intersections[Lozenge][Union] = 0;
    intersections[Lozenge][HalfSpace] = 0;

    intersections[Union][Sphere] = 0;
    intersections[Union][Box] = 0;
    intersections[Union][Capsule] = 0;
    intersections[Union][Lozenge] = 0;
    intersections[Union][Union] = 0;
    intersections[Union][HalfSpace] = 0;

    intersections[HalfSpace][Sphere] = 0;
    intersections[HalfSpace][Box] = 0;
    intersections[HalfSpace][Capsule] = 0;
    intersections[HalfSpace][Lozenge] = 0;
    intersections[HalfSpace][Union] = 0;
    intersections[HalfSpace][HalfSpace] = 0;

    VolumeRow* triangleTests = static_cast<VolumeRow*>(NiMalloc(sizeof(VolumeRow)));
    (*triangleTests)[Sphere] = NiSphereBV_SphereTriTestIntersect;
    (*triangleTests)[Box] = NiBoxBV_BoxTriTestIntersect;
    (*triangleTests)[Capsule] = NiCapsuleBV_CapsuleTriTestIntersect;
    (*triangleTests)[Lozenge] = 0;
    (*triangleTests)[Union] = NiUnionBV_UnionTriTestIntersect;
    (*triangleTests)[HalfSpace] = NiHalfSpaceBV_HalfSpaceTriTestIntersect;
    VolumeRow* triangleIntersections = static_cast<VolumeRow*>(NiMalloc(sizeof(VolumeRow)));
    (*triangleIntersections)[Sphere] = 0;
    (*triangleIntersections)[Box] = 0;
    (*triangleIntersections)[Capsule] = 0;
    (*triangleIntersections)[Lozenge] = 0;
    (*triangleIntersections)[Union] = 0;
    (*triangleIntersections)[HalfSpace] = 0;

    NiBoundingVolume_ms_pfnTestFuncTable = tests;
    NiBoundingVolume_ms_pfnFindFuncTable = intersections;
    NiBoundingVolume_ms_pfnTriTestFuncTable = triangleTests;
    NiBoundingVolume_ms_pfnTriFindFuncTable = triangleIntersections;
    NiBoundingVolume_ms_pfnConvertToSphereBV_Fast = NiCollisionConvert_ConvertToSphereBV_Fast;
    NiBoundingVolume_ms_pfnConvertToSphereBV_Safe = NiCollisionConvert_ConvertToSphereBV_Safe;
    NiBoundingVolume_ms_pfnConvertToBoxBV = NiCollisionConvert_ConvertToBoxBV;
}
}   // namespace f4m_141bdfa90

// @f4 0x141bdfdf0
// NiCollisionSDM::Shutdown   nicollisionsdm.cpp:178
namespace f4m_141bdfe00 {
extern unsigned char NiCollisionSDM_ms_bInitialized;
extern void* NiBoundingVolume_ms_pfnTestFuncTable;
extern void* NiBoundingVolume_ms_pfnFindFuncTable;
extern void* NiBoundingVolume_ms_pfnTriTestFuncTable;
extern void* NiBoundingVolume_ms_pfnTriFindFuncTable;
extern void* NiBoundingVolume_ms_pfnConvertToSphereBV_Fast;
extern void* NiBoundingVolume_ms_pfnConvertToSphereBV_Safe;
extern void* NiBoundingVolume_ms_pfnConvertToBoxBV;
extern void* NiBoundingVolume_ms_apfnLoaders;
extern void* DAT_145c0a798;
extern void* DAT_145c0a7a0;
extern void* DAT_145c0a7a8;
extern void* DAT_145c0a7b0;
extern void* DAT_145c0a7b8;
void NiFree(void*);
void NiStream_UnregisterLoader(const char*);

void NiCollisionSDM_Shutdown()
{
    if (NiCollisionSDM_ms_bInitialized != 0)
    {
        NiCollisionSDM_ms_bInitialized = 0;
        NiStream_UnregisterLoader("NiCollisionData");
        DAT_145c0a798 = 0;
        DAT_145c0a7a0 = 0;
        DAT_145c0a7b8 = 0;
        DAT_145c0a7a8 = 0;
        NiBoundingVolume_ms_apfnLoaders = 0;
        DAT_145c0a7b0 = 0;
        NiFree(NiBoundingVolume_ms_pfnTestFuncTable);
        NiFree(NiBoundingVolume_ms_pfnFindFuncTable);
        NiFree(NiBoundingVolume_ms_pfnTriTestFuncTable);
        NiFree(NiBoundingVolume_ms_pfnTriFindFuncTable);
        NiBoundingVolume_ms_pfnTestFuncTable = 0;
        NiBoundingVolume_ms_pfnFindFuncTable = 0;
        NiBoundingVolume_ms_pfnTriTestFuncTable = 0;
        NiBoundingVolume_ms_pfnTriFindFuncTable = 0;
        NiBoundingVolume_ms_pfnConvertToSphereBV_Fast = 0;
        NiBoundingVolume_ms_pfnConvertToSphereBV_Safe = 0;
        NiBoundingVolume_ms_pfnConvertToBoxBV = 0;
    }
}
}   // namespace f4m_141bdfe00
