#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niuvdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiUVData::NiUVData() : m_fLastUTiling(1.0f) {
    m_uiNumUOffsetKeys = 0;
    m_pkUOffsetKeys = 0;
    m_eUOffsetType = NiAnimationKey::NOINTERP;
    m_uiNumVOffsetKeys = 0;
    m_pkVOffsetKeys = 0;
    m_eVOffsetType = NiAnimationKey::NOINTERP;
    m_uiNumUTilingKeys = 0;
    m_pkUTilingKeys = 0;
    m_eUTilingType = NiAnimationKey::NOINTERP;
    m_uiNumVTilingKeys = 0;
    m_pkVTilingKeys = 0;
    m_eVTilingType = NiAnimationKey::NOINTERP;
    m_fLastUOffset = 0.0f;
    m_fLastVOffset = 0.0f;
    m_fLastVTiling = 1.0f;
    m_ucUOffsetSize = 0;
    m_ucVOffsetSize = 0;
    m_ucUTilingSize = 0;
    m_ucVTilingSize = 0;
}

namespace CreateNS_NiUVData {

NiObject *Create() {
    return NiUVData::CreateObject();
}

}  // namespace CreateNS_NiUVData

void NiUVData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiUVData::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}
