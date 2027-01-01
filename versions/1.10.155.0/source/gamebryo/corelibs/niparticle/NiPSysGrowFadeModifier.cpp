#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysgrowfademodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiPSysGrowFadeModifier::NiPSysGrowFadeModifier() {
    m_fGrowTime = 0.0f;
    m_usGrowGeneration = 0;
    m_fFadeTime = 0.0f;
    m_usFadeGeneration = 0;
    m_fBaseScale = 0.0f;
}

void NiPSysGrowFadeModifier::CopyMembers(NiPSysGrowFadeModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_fGrowTime = m_fGrowTime;
    pkDest->m_usGrowGeneration = m_usGrowGeneration;
    pkDest->m_fFadeTime = m_fFadeTime;
    pkDest->m_usFadeGeneration = m_usFadeGeneration;
    pkDest->m_fBaseScale = m_fBaseScale;
}

namespace CreateNS_NiPSysGrowFadeModifier {

NiObject *Create() {
    return NiPSysGrowFadeModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysGrowFadeModifier

void NiPSysGrowFadeModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_fGrowTime, 4);
    NiBinaryStream *s2 = &kStream.Istr();
    s2->Read(&m_usGrowGeneration, 2);
    NiBinaryStream *s3 = &kStream.Istr();
    s3->Read(&m_fFadeTime, 4);
    NiBinaryStream *s4 = &kStream.Istr();
    s4->Read(&m_usFadeGeneration, 2);
    NiBinaryStream *s5 = &kStream.Istr();
    s5->Read(&m_fBaseScale, 4);
}

void NiPSysGrowFadeModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool NiPSysGrowFadeModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

bool NiPSysGrowFadeModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject) && m_fGrowTime == static_cast<NiPSysGrowFadeModifier *>(pkObject)->m_fGrowTime
        && m_usGrowGeneration == static_cast<NiPSysGrowFadeModifier *>(pkObject)->m_usGrowGeneration
        && m_fFadeTime == static_cast<NiPSysGrowFadeModifier *>(pkObject)->m_fFadeTime
        && m_fBaseScale == static_cast<NiPSysGrowFadeModifier *>(pkObject)->m_fBaseScale
        && m_usFadeGeneration == static_cast<NiPSysGrowFadeModifier *>(pkObject)->m_usFadeGeneration;
}
