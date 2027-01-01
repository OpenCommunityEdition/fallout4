#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscolormodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

#undef BS_FILE
#define BS_FILE "NiPSysColorModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysColorModifier::NiPSysColorModifier() {
    m_spColorData = 0;
    m_fLoKeyTime = 0.0f;
    m_fHiKeyTime = 0.0f;
}

NiObject *NiPSysColorModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 99);
    NiPSysColorModifier *pkObject = new NiPSysColorModifier;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

namespace CreateNS_NiPSysColorModifier {

NiObject *Create() {
    return NiPSysColorModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysColorModifier

NiObject *NiPSysColorModifier::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysColorModifier;
}

void NiPSysColorModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    kStream.ReadLinkID();
}

bool NiPSysColorModifier::RegisterStreamables(NiStream &kStream) {
    if (!NiPSysModifier::RegisterStreamables(kStream))
        return false;
    if (m_spColorData)
        m_spColorData->RegisterStreamables(kStream);
    return true;
}

void NiPSysColorModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    kStream.SaveLinkID(m_spColorData);
}

bool NiPSysColorModifier::IsEqual(NiObject *pkObject) {
    if (!NiPSysModifier::IsEqual(pkObject))
        return false;
    if (!m_spColorData->IsEqual(static_cast<NiPSysColorModifier *>(pkObject)->m_spColorData))
        return false;
    return true;
}
