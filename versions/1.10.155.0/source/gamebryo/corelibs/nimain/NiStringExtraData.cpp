#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nistringextradata.h"

NiStringExtraData::NiStringExtraData(const BSFixedString &kString) {
    m_kString = kString;
}

void NiStringExtraData::SetValue(const BSFixedString &kString) {
    m_kString = kString;
}

namespace CreateNS_NiStringExtraData {

NiObject *Create() {
    return NiStringExtraData::CreateObject();
}

}  // namespace CreateNS_NiStringExtraData

void NiStringExtraData::LoadBinary(NiStream &stream) {
    NiExtraData::LoadBinary(stream);
    stream.LoadFixedString(m_kString);
}

void NiStringExtraData::LinkObject(NiStream &stream) {
    NiExtraData::LinkObject(stream);
}

void NiStringExtraData::SaveBinary(NiStream &stream) {
    NiExtraData::SaveBinary(stream);
    stream.SaveFixedString(m_kString);
}
