#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiShadeProperty::CopyMembers(NiShadeProperty *pDest, NiCloningProcess &kCloning) {
    NiProperty::CopyMembers(pDest, kCloning);
}

namespace CreateNS_NiShadeProperty {

NiObject *Create() {
    return NiShadeProperty::CreateObject();
}

}  // namespace CreateNS_NiShadeProperty

void NiShadeProperty::LoadBinary(NiStream &kStream) {
    NiProperty::LoadBinary(kStream);
}

void NiShadeProperty::LinkObject(NiStream &kStream) {
    NiProperty::LinkObject(kStream);
}

bool NiShadeProperty::RegisterStreamables(NiStream &kStream) {
    return NiProperty::RegisterStreamables(kStream);
}

void NiShadeProperty::SaveBinary(NiStream &kStream) {
    NiProperty::SaveBinary(kStream);
}

bool NiShadeProperty::IsEqual(NiObject *pkObject) {
    return NiProperty::IsEqual(pkObject);
}

bool NiShadeProperty::SetupGeometry(BSGeometry *) {
    return true;
}

void NiShadeProperty::_SDMShutdown() {
    ms_spDefault = 0;
}
