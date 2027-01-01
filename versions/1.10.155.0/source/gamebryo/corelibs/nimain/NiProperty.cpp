#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

void NiProperty::Update(NiUpdateData &UpdateData) {
    NiTimeController *pkControl = m_spControllers;
    if (pkControl) {
        do {
            pkControl->Update(UpdateData);
            pkControl = pkControl->GetNext();
        } while (pkControl);
    }
}

void NiProperty::CopyMembers(NiProperty *pkDest, NiCloningProcess &kCloning) {
    NiObjectNET::CopyMembers(pkDest, kCloning);
}

void NiProperty::LoadBinary(NiStream &kStream) {
    NiObjectNET::LoadBinary(kStream);
}

void NiProperty::LinkObject(NiStream &kStream) {
    NiObjectNET::LinkObject(kStream);
}

bool NiProperty::RegisterStreamables(NiStream &kStream) {
    return NiObjectNET::RegisterStreamables(kStream);
}

void NiProperty::SaveBinary(NiStream &kStream) {
    NiObjectNET::SaveBinary(kStream);
}

bool NiProperty::IsEqual(NiObject *pkObject) {
    return NiObjectNET::IsEqual(pkObject);
}
