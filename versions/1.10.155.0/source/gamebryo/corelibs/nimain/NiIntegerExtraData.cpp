#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niintegerextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiIntegerExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiIntegerExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

bool NiIntegerExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (m_iValue != static_cast<NiIntegerExtraData *>(pObject)->m_iValue)
        return false;
    return true;
}
