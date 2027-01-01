#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nitextkey.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiTextKey::NiTextKey(float fTime, const BSFixedString &kText) {
    m_fTime = fTime;
    m_kText = kText;
}

NiTextKey::~NiTextKey() {
}

void NiTextKey::SetText(const BSFixedString &kText) {
    m_kText = kText;
}

NiTextKey *NiTextKey::Copy() {
    NiTextKey *pCopy = new NiTextKey;
    pCopy->SetTime(m_fTime);
    pCopy->m_kText = m_kText;
    return pCopy;
}

void NiTextKey::LoadBinary(NiStream &stream) {
    NiBinaryStream *reader = &stream.Istr();
    reader->Read(this, 4);
    stream.LoadFixedString(m_kText);
}

void NiTextKey::SaveBinary(NiStream &stream) {
    NiBinaryStream *accumulator = &stream.Ostr();
    unsigned __int64 written = accumulator->Write(this, 4);
    stream.SaveFixedString(m_kText);
}

void NiTextKey::RegisterStreamables(NiStream &stream) {
    stream.RegisterFixedString(m_kText);
}
