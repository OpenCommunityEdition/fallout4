#include <string.h>
#include "gamebryo/corelibs/nimain/nibinaryextradata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

void NiBinaryExtraData::CopyMembers(NiBinaryExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    unsigned int uiValue = m_uiSize;
    if (uiValue) {
        char *r1 = static_cast<char *>(_NiMalloc(uiValue));
        pDest->m_pcBinaryData = r1;
        BSmemcpy(r1, m_uiSize, m_pcBinaryData, m_uiSize);
        pDest->m_uiSize = m_uiSize;
        return;
    }
    pDest->m_pcBinaryData = 0;
    pDest->m_uiSize = 0;
}

namespace CreateNS_NiBinaryExtraData {

NiObject *Create() {
    return NiBinaryExtraData::CreateObject();
}

}  // namespace CreateNS_NiBinaryExtraData

void NiBinaryExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiBinaryExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

bool NiBinaryExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    unsigned int size = m_uiSize;
    if (size != static_cast<NiBinaryExtraData *>(pObject)->m_uiSize)
        return false;
    return !memcmp(m_pcBinaryData, static_cast<NiBinaryExtraData *>(pObject)->m_pcBinaryData, size);
}
