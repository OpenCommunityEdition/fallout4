#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bssegmentedtrishape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitrishape.h"

BSSegmentedTriShape::BSSegmentedTriShape() {
}

BSSegmentedTriShape::~BSSegmentedTriShape() {
}

namespace CreateNS_BSSegmentedTriShape {

NiObject *Create() {
    return BSSegmentedTriShape::CreateObject();
}

}  // namespace CreateNS_BSSegmentedTriShape

void BSSegmentedTriShape::LoadBinary(NiStream &kStream) {
    NiTriShape::LoadBinary(kStream);
    SegmentData.LoadBinary(kStream);
}

void BSSegmentedTriShape::LinkObject(NiStream &kStream) {
    NiTriShape::LinkObject(kStream);
}

bool BSSegmentedTriShape::RegisterStreamables(NiStream &kStream) {
    return NiTriShape::RegisterStreamables(kStream);
}

void BSSegmentedTriShape::SaveBinary(NiStream &kStream) {
    NiTriShape::SaveBinary(kStream);
    SegmentData.SaveBinary(kStream);
}

bool BSSegmentedTriShape::IsEqual(NiObject *pkObject) {
    return NiTriShape::IsEqual(pkObject);
}

void BSSegmentedTriShape::CopyMembers(BSSegmentedTriShape *pkDest, NiCloningProcess &kCloning) {
    NiTriShape::CopyMembers(pkDest, kCloning);
    pkDest->SegmentData.CopyMembers(&pkDest->SegmentData, kCloning);
}
