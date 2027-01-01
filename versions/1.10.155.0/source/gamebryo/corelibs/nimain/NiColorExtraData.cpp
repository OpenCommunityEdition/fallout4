#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nicolorextradata.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "NiColorExtraData.cpp"

NiColorExtraData::NiColorExtraData(NiColorA kColorA) {
    memset(&m_kColorA, 0, 16);
    m_kColorA.r = kColorA.r;
    m_kColorA.g = kColorA.g;
    m_kColorA.b = kColorA.b;
    m_kColorA.a = kColorA.a;
}

void NiColorExtraData::SetValue(NiColorA kColorA) {
    m_kColorA = kColorA;
}

void NiColorExtraData::SetValue(NiColor kColorA) {
    m_kColorA.r = kColorA.r;
    m_kColorA.g = kColorA.g;
    m_kColorA.b = kColorA.b;
}

void NiColorExtraData::CopyMembers(NiColorExtraData *pDest, NiCloningProcess &kCloning) {
    NiExtraData::CopyMembers(pDest, kCloning);
    pDest->m_kColorA = m_kColorA;
}

namespace CreateNS_NiColorExtraData {

NiObject *Create() {
    return NiColorExtraData::CreateObject();
}

}  // namespace CreateNS_NiColorExtraData

NiObject *NiColorExtraData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_EXTRADATA, true, BS_FILE, 64);
    return new NiColorExtraData;
}

void NiColorExtraData::LoadBinary(NiStream &kStream) {
    NiExtraData::LoadBinary(kStream);
    m_kColorA.LoadBinary(kStream);
}

void NiColorExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiColorExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

void NiColorExtraData::SaveBinary(NiStream &kStream) {
    NiExtraData::SaveBinary(kStream);
    m_kColorA.SaveBinary(kStream);
}

bool NiColorExtraData::IsEqual(NiObject *pObject) {
    if (pObject && m_kColorA.r == static_cast<NiColorExtraData *>(pObject)->m_kColorA.r
        && m_kColorA.g == static_cast<NiColorExtraData *>(pObject)->m_kColorA.g
        && m_kColorA.b == static_cast<NiColorExtraData *>(pObject)->m_kColorA.b
        && m_kColorA.a == static_cast<NiColorExtraData *>(pObject)->m_kColorA.a)
        return true;
    return false;
}
