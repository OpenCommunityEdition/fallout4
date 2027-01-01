#include "gamebryo/corelibs/nianimation/nitextkey.h"
#include "gamebryo/corelibs/nianimation/nitextkeyextradata.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiTextKeyExtraData {

NiObject * Create() {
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
