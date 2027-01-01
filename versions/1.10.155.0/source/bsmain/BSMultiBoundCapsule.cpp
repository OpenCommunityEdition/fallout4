#include "bscore/bsassert.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundcapsule.h"
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#endif

#undef BS_FILE
#define BS_FILE "BSMultiBoundCapsule.cpp"

BSMultiBoundCapsule::BSMultiBoundCapsule() {}

NiObject *BSMultiBoundCapsule::CreateClone(NiCloningProcess &arCloneData) {
    BSMultiBoundCapsule *pMultiBoundCapsule = new BSMultiBoundCapsule;
    BSMultiBoundShape::CopyMembers(pMultiBoundCapsule, arCloneData);
    pMultiBoundCapsule->PointA = PointA;
    pMultiBoundCapsule->PointB = PointB;
    pMultiBoundCapsule->Radius = Radius;
    return pMultiBoundCapsule;
}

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
    BSASSERT(190, false, "Warning : attempting to use BSMultiBoundCapsule which is unimplemented.");
    return BSMultiBoundShape::BS_INTERSECT_NONE;
}

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundCapsule::CheckBound(const BSMultiBound &aTargetBound) const {
    aTargetBound.QShape()->QType();
    return BSMultiBoundShape::BS_INTERSECT_NONE;
}

bool BSMultiBoundCapsule::WithinFrustum(const NiFrustumPlanes &arFrustumPlanes) const {
    BSASSERT(234, false, "Warning : attempting to use BSMultiBoundCapsule which is unimplemented.");
    return false;
}

bool BSMultiBoundCapsule::CompletelyWithinFrustum(const NiFrustumPlanes &arFrustumPlanes) const {
    BSASSERT(247, false, "Warning : attempting to use BSMultiBoundCapsule which is unimplemented.");
    return false;
}

void BSMultiBoundCapsule::GetNiBound(NiBound &arBound) const {
    BSASSERT(257, false, "Warning : attempting to use BSMultiBoundCapsule which is unimplemented.");
}

#ifdef BETAVERSION
int BSMultiBoundCapsule::QDebugGeomLineSize() const {
    return 2;
}

int BSMultiBoundCapsule::QDebugGeomShapeSize() const {
    return 3;
}

void BSMultiBoundCapsule::MakeDebugGeom(NiNode *apNode, const NiColorA &arColorA) const {
    BSASSERT(276, false, "Warning : attempting to use BSMultiBoundCapsule which is unimplemented.");
}
#endif
