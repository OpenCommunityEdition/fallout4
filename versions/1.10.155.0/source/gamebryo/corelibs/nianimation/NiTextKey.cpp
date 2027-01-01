#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nitextkey.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiTextKey::NiTextKey(float fTime, const BSFixedString &kText) {
    m_fTime = fTime;
    m_kText = kText;
}

NiTextKey::~NiTextKey() {
}

void NiTextKey::SetText(const BSFixedString &kText) {
    m_kText = kText;
}

void NiTextKey::RegisterStreamables(NiStream &stream) {
    stream.RegisterFixedString(m_kText);
}
