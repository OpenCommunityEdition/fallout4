#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitribasedgeom.h"
#include "gamebryo/corelibs/nimain/nitrishape.h"
#include "gamebryo/corelibs/nimain/nitrishapedata.h"

NiTriShape::NiTriShape(NiTriShapeData *pkModelData) : NiTriBasedGeom(pkModelData) {
}

NiTriShape::NiTriShape() {
}

NiTriShape::~NiTriShape() {
}

void NiTriShape::CopyMembers(NiTriShape *pkDest, NiCloningProcess &kCloning) {
    NiTriBasedGeom::CopyMembers(pkDest, kCloning);
}

void NiTriShape::CopyTo(NiTriShape *pkDest, NiCloningProcess &kCloning) {
    NiTriBasedGeom::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiTriShape {

NiObject *Create() {
    return NiTriShape::CreateObject();
}

}  // namespace CreateNS_NiTriShape

void NiTriShape::LoadBinary(NiStream &kStream) {
    NiTriBasedGeom::LoadBinary(kStream);
}

void NiTriShape::LinkObject(NiStream &kStream) {
    NiTriBasedGeom::LinkObject(kStream);
}

bool NiTriShape::RegisterStreamables(NiStream &kStream) {
    return NiTriBasedGeom::RegisterStreamables(kStream);
}

void NiTriShape::SaveBinary(NiStream &kStream) {
    NiTriBasedGeom::SaveBinary(kStream);
}

bool NiTriShape::IsEqual(NiObject *pkObject) {
    return NiTriBasedGeom::IsEqual(pkObject);
}
