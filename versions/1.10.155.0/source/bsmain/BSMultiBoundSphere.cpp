#include <math.h>
#include "bscore/memorymanager.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsmultiboundsphere.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#endif

BSMultiBoundSphere::BSMultiBoundSphere() {}

void BSMultiBoundSphere::SetCenter(const NiPoint3 &arCenter) {
    Center = arCenter;
}

NiObject *BSMultiBoundSphere::CreateClone(NiCloningProcess &arCloneData) {
    BSMultiBoundSphere *pMultiBoundSphere = new BSMultiBoundSphere;
    BSMultiBoundShape::CopyMembers(pMultiBoundSphere, arCloneData);
    pMultiBoundSphere->SetCenter(Center);
    pMultiBoundSphere->Radius = Radius;
    return pMultiBoundSphere;
}

void BSMultiBoundSphere::CopyMembers(BSMultiBoundSphere *pDest, NiCloningProcess &arCloneData) {
    BSMultiBoundShape::CopyMembers(pDest, arCloneData);
    pDest->SetCenter(Center);
    pDest->Radius = Radius;
}

void BSMultiBoundSphere::LoadBinary(NiStream &arStream) {
    BSMultiBoundShape::LoadBinary(arStream);
    Center.LoadBinary(arStream);
    NiStreamLoadBinary(arStream, Radius);
}

void BSMultiBoundSphere::LinkObject(NiStream &arStream) {
    BSMultiBoundShape::LinkObject(arStream);
}

void BSMultiBoundSphere::SaveBinary(NiStream &arStream) {
    BSMultiBoundShape::SaveBinary(arStream);
    Center.SaveBinary(arStream);
    NiStreamSaveBinary(arStream, Radius);
}

BSMultiBoundShape::BSMBShapeType BSMultiBoundSphere::QType() const {
    return BSMultiBoundShape::BS_SHAPE_SPHERE;
}

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundSphere::CheckBound(const NiBound &aTargetBound) const {
    float dx = Center.x - aTargetBound.m_kCenter.x;
    float dy = Center.y - aTargetBound.m_kCenter.y;
    float dz = Center.z - aTargetBound.m_kCenter.z;
    float distance = NiSqrt(dx * dx + dy * dy + dz * dz);
    if (distance - (Radius - aTargetBound.m_fRadius) <= 0.0f)
        return BS_INTERSECT_CONTAINSTARGET;
    return static_cast<BSMultiBoundShape::BSMBIntersectResult>(distance - (aTargetBound.m_fRadius + Radius) <= 0.0f);
}

void BSMultiBoundSphere::GetNiBound(NiBound &aBound) const {
    float fRadius = Radius;
    aBound.m_kCenter = Center;
    aBound.m_fRadius = fRadius;
}

#ifdef BETAVERSION
int BSMultiBoundSphere::QDebugGeomLineSize() const {
    return 2;
}

int BSMultiBoundSphere::QDebugGeomShapeSize() const {
    return 3;
}

void BSMultiBoundSphere::MakeDebugGeom(NiNode *apNode, const NiColorA &arColorA) const {}
#endif

bool BSMultiBoundSphere::GetPointWithin(const NiPoint3 &aPoint) const {
    float dx = aPoint.x - Center.x;
    float dy = aPoint.y - Center.y;
    float dz = aPoint.z - Center.z;
    float distance_squared = dx * dx + dy * dy + dz * dz;
    float distance = NiSqrt(distance_squared);
    return distance < Radius;
}
