#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nistringextradata.h"

#undef BS_FILE
#define BS_FILE "NiStringExtraData.cpp"

NiStringExtraData::NiStringExtraData(const BSFixedString &kString) {
    m_kString = kString;
}

void NiStringExtraData::SetValue(const BSFixedString &kString) {
    m_kString = kString;
}

NiObject *NiStringExtraData::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_EXTRADATA, true, BS_FILE, 36);
    NiStringExtraData *pkObject = new NiStringExtraData;
    NiExtraData::CopyMembers(pkObject, kCloning);
    pkObject->m_kString = m_kString;
    return pkObject;
}

void NiStringExtraData::CopyMembers(NiStringExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    pDest->m_kString = m_kString;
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

bool NiStringExtraData::RegisterStreamables(NiStream &stream) {
    if (!NiExtraData::RegisterStreamables(stream))
        return false;
    stream.RegisterFixedString(m_kString);
    return true;
}

void NiStringExtraData::SaveBinary(NiStream &stream) {
    NiExtraData::SaveBinary(stream);
    stream.SaveFixedString(m_kString);
}

bool NiStringExtraData::IsEqual(NiObject *pObject) {
    if (!pObject)
        return false;
    if (operator!=(m_kString, static_cast<NiStringExtraData *>(pObject)->m_kString))
        return false;
    return true;
}
