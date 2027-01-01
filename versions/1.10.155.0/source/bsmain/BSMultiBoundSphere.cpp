#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsmultiboundsphere.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSMultiBoundSphere::BSMultiBoundSphere() {}

void BSMultiBoundSphere::SetCenter(const NiPoint3 &arCenter) {
    Center = arCenter;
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

void BSMultiBoundSphere::GetNiBound(NiBound &aBound) const {
    float fRadius = Radius;
    aBound.m_kCenter = Center;
    aBound.m_fRadius = fRadius;
}
