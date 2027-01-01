#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitribasedgeom.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"

NiTriBasedGeom::NiTriBasedGeom(NiTriBasedGeomData *pkModelData) : NiGeometry(pkModelData) {
}

NiTriBasedGeom::NiTriBasedGeom() {
}

NiTriBasedGeom::~NiTriBasedGeom() {
}

void NiTriBasedGeom::SetModelData(NiGeometryData *pkModelData) {
    NiGeometry::SetModelData(pkModelData);
}

void NiTriBasedGeom::CopyMembers(NiTriBasedGeom *pkDest, NiCloningProcess &kCloning) {
    NiGeometry::CopyMembers(pkDest, kCloning);
}

void NiTriBasedGeom::LoadBinary(NiStream &kStream) {
    NiGeometry::LoadBinary(kStream);
}

void NiTriBasedGeom::LinkObject(NiStream &kStream) {
    NiGeometry::LinkObject(kStream);
}

bool NiTriBasedGeom::RegisterStreamables(NiStream &kStream) {
    return NiGeometry::RegisterStreamables(kStream);
}

void NiTriBasedGeom::SaveBinary(NiStream &kStream) {
    NiGeometry::SaveBinary(kStream);
}

bool NiTriBasedGeom::IsEqual(NiObject *pkObject) {
    return NiGeometry::IsEqual(pkObject);
}
