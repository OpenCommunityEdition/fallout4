#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiAVObjectPalette::CopyMembers(NiAVObjectPalette *pkDest, NiCloningProcess &kCloning) {
    NiObject::CopyMembers(pkDest, kCloning);
}

void NiAVObjectPalette::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
}

void NiAVObjectPalette::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiAVObjectPalette::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream) != false;
}

void NiAVObjectPalette::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
}

bool NiAVObjectPalette::IsEqual(NiObject *pkObject) {
    bool bResult = NiObject::IsEqual(pkObject);
    return bResult != false;
}
