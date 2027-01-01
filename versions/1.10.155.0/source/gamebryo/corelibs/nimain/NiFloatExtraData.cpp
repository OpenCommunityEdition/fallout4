#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nifloatextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiFloatExtraData {

NiObject *Create() {
    return NiFloatExtraData::CreateObject();
}

}  // namespace CreateNS_NiFloatExtraData

void NiFloatExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiFloatExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

bool NiFloatExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (m_fValue != static_cast<NiFloatExtraData *>(pObject)->m_fValue)
        return false;
    return true;
}
