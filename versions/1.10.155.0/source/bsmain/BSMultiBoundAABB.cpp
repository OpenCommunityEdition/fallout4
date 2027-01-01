#include <math.h>
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSMultiBoundAABB::BSMultiBoundAABB() {
    Center.x = NiPoint3::ZERO.x;
    Center.y = NiPoint3::ZERO.y;
    Center.z = NiPoint3::ZERO.z;
    HalfExtents.x = NiPoint3::ZERO.x;
    HalfExtents.y = NiPoint3::ZERO.y;
    HalfExtents.z = NiPoint3::ZERO.z;
}

void BSMultiBoundAABB::SetCenter(const NiPoint3 &arCenter) {
    Center.x = arCenter.x;
    Center.y = arCenter.y;
    Center.z = arCenter.z;
}

void BSMultiBoundAABB::CopyMembers(BSMultiBoundAABB *pDest, NiCloningProcess &arCloneData) {
    BSMultiBoundShape::CopyMembers(pDest, arCloneData);
    pDest->SetCenter(Center);
    pDest->HalfExtents.x = HalfExtents.x;
    pDest->HalfExtents.y = HalfExtents.y;
    pDest->HalfExtents.z = HalfExtents.z;
}

void BSMultiBoundAABB::LoadBinary(NiStream &arStream) {
    BSMultiBoundShape::LoadBinary(arStream);
    Center.LoadBinary(arStream);
    HalfExtents.LoadBinary(arStream);
}

void BSMultiBoundAABB::LinkObject(NiStream &arStream) {
    BSMultiBoundShape::LinkObject(arStream);
}

void BSMultiBoundAABB::SaveBinary(NiStream &arStream) {
    BSMultiBoundShape::SaveBinary(arStream);
    Center.SaveBinary(arStream);
    HalfExtents.SaveBinary(arStream);
}

BSMultiBoundShape::BSMBShapeType BSMultiBoundAABB::QType() const {
    return BSMultiBoundShape::BS_SHAPE_AABB;
}

bool BSMultiBoundAABB::CompletelyWithinFrustum(const NiFrustumPlanes &aPlanes) const {
    unsigned int uiPlaneBit = 1;
    for (int ishift = 0; ishift < 6; ++ishift, uiPlaneBit <<= 1) {
        if (aPlanes.IsPlaneActivePreShifted(uiPlaneBit)) {
            NiPoint3 kAbs(fabsf(aPlanes.GetPlane(ishift).m_kNormal.x), fabsf(aPlanes.GetPlane(ishift).m_kNormal.y),
                fabsf(aPlanes.GetPlane(ishift).m_kNormal.z));
            if (Center.Dot(NiPoint3A(aPlanes.GetPlane(ishift).m_kNormal)) - HalfExtents.Dot(NiPoint3A(kAbs)) < aPlanes.GetPlane(ishift).m_fConstant)
                return false;
        }
    }
    return true;
}

#ifdef BETAVERSION
int BSMultiBoundAABB::QDebugGeomLineSize() const {
    return 24;
}

int BSMultiBoundAABB::QDebugGeomShapeSize() const {
    return 36;
}
#endif
