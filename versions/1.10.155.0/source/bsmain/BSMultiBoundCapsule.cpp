#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundcapsule.h"
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSMultiBoundCapsule::BSMultiBoundCapsule() {}

void BSMultiBoundCapsule::CopyMembers(BSMultiBoundCapsule *pDest, NiCloningProcess &arCloneData) {
    BSMultiBoundShape::CopyMembers(pDest, arCloneData);
    pDest->PointA = PointA;
    pDest->PointB = PointB;
    pDest->Radius = Radius;
}

void BSMultiBoundCapsule::LoadBinary(NiStream &arStream) {
    BSMultiBoundShape::LoadBinary(arStream);
    PointA.LoadBinary(arStream);
    PointB.LoadBinary(arStream);
    NiStreamLoadBinary(arStream, Radius);
}

void BSMultiBoundCapsule::LinkObject(NiStream &arStream) {
    BSMultiBoundShape::LinkObject(arStream);
}

void BSMultiBoundCapsule::SaveBinary(NiStream &arStream) {
    BSMultiBoundShape::SaveBinary(arStream);
    PointA.SaveBinary(arStream);
    PointB.SaveBinary(arStream);
    NiStreamSaveBinary(arStream, Radius);
}

BSMultiBoundShape::BSMBShapeType BSMultiBoundCapsule::QType() const {
    return BSMultiBoundShape::BS_SHAPE_CAPSULE;
}

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundCapsule::CheckBound(const NiBound &aTargetBound) const {
    return BSMultiBoundShape::BS_INTERSECT_NONE;
}

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundCapsule::CheckBound(const BSMultiBound &aTargetBound) const {
    aTargetBound.QShape()->QType();
    return BSMultiBoundShape::BS_INTERSECT_NONE;
}

bool BSMultiBoundCapsule::WithinFrustum(const NiFrustumPlanes &arFrustumPlanes) const {
    return false;
}

bool BSMultiBoundCapsule::CompletelyWithinFrustum(const NiFrustumPlanes &arFrustumPlanes) const {
    return false;
}

void BSMultiBoundCapsule::GetNiBound(NiBound &arBound) const {}
