#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nifloatextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiFloatExtraData::CopyMembers(NiFloatExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    pDest->m_fValue = m_fValue;
}

namespace CreateNS_NiFloatExtraData {

NiObject *Create() {
    return NiFloatExtraData::CreateObject();
}

}  // namespace CreateNS_NiFloatExtraData

void NiFloatExtraData::LoadBinary(NiStream &kStream) {
    NiExtraData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fValue);
}

void NiFloatExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiFloatExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

void NiFloatExtraData::SaveBinary(NiStream &kStream) {
    NiExtraData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fValue);
}

bool NiFloatExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (m_fValue != static_cast<NiFloatExtraData *>(pObject)->m_fValue)
        return false;
    return true;
}
