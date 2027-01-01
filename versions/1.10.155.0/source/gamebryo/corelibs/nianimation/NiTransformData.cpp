#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiTransformData::NiTransformData() {
    m_usNumRotKeys = 0;
    m_usNumPosKeys = 0;
    m_pkRotKeys = 0;
    m_eRotType = NiAnimationKey::NOINTERP;
    m_ePosType = NiAnimationKey::NOINTERP;
    m_ucRotSize = 0;
    m_ucPosSize = 0;
    m_pkPosKeys = 0;
    m_usNumScaleKeys = 0;
    m_pkScaleKeys = 0;
    m_eScaleType = NiAnimationKey::NOINTERP;
    m_ucScaleSize = 0;
}

namespace CreateNS_NiTransformData {

NiObject *Create() {
    return NiTransformData::CreateObject();
}

}  // namespace CreateNS_NiTransformData

void NiTransformData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiTransformData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}
