#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiExtraDataContainer::CheckLargeSize() const {
}

NiExtraData::NiExtraData() {
}

NiExtraData::NiExtraData(const BSFixedString &kName) {
    m_kName = kName;
}

NiExtraData::~NiExtraData() {
}

const BSFixedString & NiExtraData::GetName() const {
    return m_kName;
}

void NiExtraData::SetName(const BSFixedString &kName) {
    m_kName = kName;
}

bool NiExtraData::IsCloneable() const {
    return true;
}

bool NiExtraData::IsStreamable() const {
    return true;
}

namespace CreateNS_NiExtraData {

NiObject * Create() {
    return NiExtraData::CreateObject();
}

}  // namespace CreateNS_NiExtraData

void NiExtraData::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
    kStream.LoadFixedString(m_kName);
}

void NiExtraData::LinkObject(NiStream &__formal) {
}

void NiExtraData::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    kStream.SaveFixedString(m_kName);
}
