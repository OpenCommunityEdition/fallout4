#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiPointLight::NiPointLight() {
    m_fAtten0 = 0.0f;
    m_fAtten1 = 1.0f;
    m_fAtten2 = 2.0f;
}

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

void NiPointLight::LinkObject(NiStream &stream) {
    NiLight::LinkObject(stream);
}

bool NiPointLight::RegisterStreamables(NiStream &stream) {
    return NiLight::RegisterStreamables(stream);
}
