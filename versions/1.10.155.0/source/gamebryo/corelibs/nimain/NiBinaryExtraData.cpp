#include <string.h>
#include "gamebryo/corelibs/nimain/nibinaryextradata.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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
    return memcmp(m_pcBinaryData, static_cast<NiBinaryExtraData *>(pObject)->m_pcBinaryData, size) == 0;
}
