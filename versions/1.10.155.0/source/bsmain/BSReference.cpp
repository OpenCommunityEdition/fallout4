#include <windows.h>
#include "bsmain/bsreference.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_BSReference {

NiObject *Create() {
    return BSReference::CreateObject();
}

}  // namespace CreateNS_BSReference

void BSReference::LinkObject(NiStream &arStream) {}

bool BSReference::RegisterStreamables(NiStream &arStream) {
    return true;
}

void BSReference::SaveBinary(NiStream &arStream) {
    NiObject::SaveBinary(arStream);
    arStream.SaveCString(pName);
}

bool BSReference::IsEqual(NiObject *apObject) {
    if (NiObject::IsEqual(apObject) && pName && static_cast<BSReference *>(apObject)->pName)
        return _stricmp(pName, static_cast<BSReference *>(apObject)->pName) == 0;
    return false;
}

namespace CreateNS_BSNodeReferences {

NiObject *Create() {
    return BSNodeReferences::CreateObject();
}

}  // namespace CreateNS_BSNodeReferences

void BSNodeReferences::LoadBinary(NiStream &arStream) {
    NiObject::LoadBinary(arStream);
    arStream.ReadMultipleLinkIDs();
}

bool BSNodeReferences::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

bool BSNodeReferences::IsEqual(NiObject *apObject) {
    return false;
}
