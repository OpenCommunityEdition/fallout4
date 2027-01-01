#include "gamebryo/corelibs/nimain/nibooleanextradata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiBooleanExtraData::CopyMembers(NiBooleanExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    pDest->m_bValue = m_bValue;
}

namespace CreateNS_NiBooleanExtraData {

NiObject *Create() {
    return NiBooleanExtraData::CreateObject();
}

}  // namespace CreateNS_NiBooleanExtraData

void NiBooleanExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiBooleanExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

void NiBooleanExtraData::SaveBinary(NiStream &kStream) {
    NiExtraData::SaveBinary(kStream);
    bool bValue = m_bValue;
    NiStreamSaveBinary(kStream, bValue);
}

bool NiBooleanExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (m_bValue != static_cast<NiBooleanExtraData *>(pObject)->m_bValue)
        return false;
    return true;
}
