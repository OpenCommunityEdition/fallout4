#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPointLight.cpp"

NiPointLight::NiPointLight() : m_fAtten0(0.0f), m_fAtten1(1.0f), m_fAtten2(2.0f) {}

void NiPointLight::CopyMembers(NiPointLight *pDest, NiCloningProcess &kCloning) {
    NiLight::CopyMembers(pDest, kCloning);
    pDest->m_fAtten0 = m_fAtten0;
    pDest->m_fAtten1 = m_fAtten1;
    pDest->m_fAtten2 = m_fAtten2;
}

namespace CreateNS_NiPointLight {

NiObject *Create() {
    return NiPointLight::CreateObject();
}

}  // namespace CreateNS_NiPointLight

NiObject *NiPointLight::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 54);
    NiPointLight *pkObject = new NiPointLight;
    return pkObject;
}

void NiPointLight::LoadBinary(NiStream &stream) {
    NiLight::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fAtten0);
    NiStreamLoadBinary(stream, m_fAtten1);
    NiStreamLoadBinary(stream, m_fAtten2);
}

void NiPointLight::LinkObject(NiStream &stream) {
    NiLight::LinkObject(stream);
}

bool NiPointLight::RegisterStreamables(NiStream &stream) {
    return NiLight::RegisterStreamables(stream);
}

void NiPointLight::SaveBinary(NiStream &stream) {
    NiLight::SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fAtten0);
    NiStreamSaveBinary(stream, m_fAtten1);
    NiStreamSaveBinary(stream, m_fAtten2);
}

bool NiPointLight::IsEqual(NiObject *pObject) {
    if (!NiLight::IsEqual(pObject))
        return false;
    if (m_fAtten0 != static_cast<NiPointLight *>(pObject)->m_fAtten0 || m_fAtten1 != static_cast<NiPointLight *>(pObject)->m_fAtten1
        || m_fAtten2 != static_cast<NiPointLight *>(pObject)->m_fAtten2)
        return false;
    return true;
}
