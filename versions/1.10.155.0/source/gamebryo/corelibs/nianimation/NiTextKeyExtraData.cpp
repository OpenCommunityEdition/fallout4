#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nitextkey.h"
#include "gamebryo/corelibs/nianimation/nitextkeyextradata.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace CreateNS_NiTextKeyExtraData {

NiObject *Create() {
    return NiTextKeyExtraData::CreateObject();
}

}  // namespace CreateNS_NiTextKeyExtraData

void NiTextKeyExtraData::LinkObject(NiStream &stream) {
    NiExtraData::LinkObject(stream);
}

bool NiTextKeyExtraData::RegisterStreamables(NiStream &stream) {
    if (!NiExtraData::RegisterStreamables(stream))
        return false;
    for (unsigned int uiI = 0; uiI < m_uiNumKeys; ++uiI)
        m_pKeys[uiI].RegisterStreamables(stream);
    return true;
}

void NiTextKeyExtraData::SaveBinary(NiStream &stream) {
    NiExtraData::SaveBinary(stream);
    NiStreamSaveBinary(stream, m_uiNumKeys);
    for (unsigned int i = 0; i < m_uiNumKeys; ++i)
        m_pKeys[i].SaveBinary(stream);
}

bool NiTextKeyExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (!NiObject::IsEqual(pObject))
        return false;
    if (m_uiNumKeys != static_cast<NiTextKeyExtraData *>(pObject)->m_uiNumKeys)
        return false;
    for (unsigned int uiI = 0; uiI < m_uiNumKeys; ++uiI) {
        if (m_pKeys[uiI].GetTime() != static_cast<NiTextKeyExtraData *>(pObject)->m_pKeys[uiI].GetTime()
            || operator!=(m_pKeys[uiI].GetText(), static_cast<NiTextKeyExtraData *>(pObject)->m_pKeys[uiI].GetText()))
            return false;
    }
    return true;
}
