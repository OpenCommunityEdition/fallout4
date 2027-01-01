#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysgrowfademodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysGrowFadeModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysGrowFadeModifier::NiPSysGrowFadeModifier() {
    m_fGrowTime = 0.0f;
    m_usGrowGeneration = 0;
    m_fFadeTime = 0.0f;
    m_usFadeGeneration = 0;
    m_fBaseScale = 0.0f;
}

NiObject *NiPSysGrowFadeModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 95);
    NiPSysGrowFadeModifier *pkObject = new NiPSysGrowFadeModifier;
    NiPSysModifier::CopyMembers(pkObject, kCloning);
    pkObject->m_fGrowTime = m_fGrowTime;
    pkObject->m_usGrowGeneration = m_usGrowGeneration;
    pkObject->m_fFadeTime = m_fFadeTime;
    pkObject->m_usFadeGeneration = m_usFadeGeneration;
    pkObject->m_fBaseScale = m_fBaseScale;
    return pkObject;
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

NiObject *NiPSysGrowFadeModifier::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysGrowFadeModifier;
}

void NiPSysGrowFadeModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fGrowTime);
    NiStreamLoadBinary(kStream, m_usGrowGeneration);
    NiStreamLoadBinary(kStream, m_fFadeTime);
    NiStreamLoadBinary(kStream, m_usFadeGeneration);
    NiStreamLoadBinary(kStream, m_fBaseScale);
}

void NiPSysGrowFadeModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool NiPSysGrowFadeModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void NiPSysGrowFadeModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fGrowTime);
    NiStreamSaveBinary(kStream, m_usGrowGeneration);
    NiStreamSaveBinary(kStream, m_fFadeTime);
    NiStreamSaveBinary(kStream, m_usFadeGeneration);
    NiStreamSaveBinary(kStream, m_fBaseScale);
}

bool NiPSysGrowFadeModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject) && m_fGrowTime == static_cast<NiPSysGrowFadeModifier *>(pkObject)->m_fGrowTime
        && m_usGrowGeneration == static_cast<NiPSysGrowFadeModifier *>(pkObject)->m_usGrowGeneration
        && m_fFadeTime == static_cast<NiPSysGrowFadeModifier *>(pkObject)->m_fFadeTime
        && m_fBaseScale == static_cast<NiPSysGrowFadeModifier *>(pkObject)->m_fBaseScale
        && m_usFadeGeneration == static_cast<NiPSysGrowFadeModifier *>(pkObject)->m_usFadeGeneration;
}
