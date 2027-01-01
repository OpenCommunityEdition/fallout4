#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifieractivectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierboolctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr(const char *pcModifierName) : NiPSysModifierBoolCtlr(pcModifierName) {
}

NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr() {
}

void NiPSysModifierActiveCtlr::GetTargetBoolValue(bool &bValue) {
    bValue = m_pkModifier->GetActive();
}

void NiPSysModifierActiveCtlr::SetTargetBoolValue(bool bValue) {
    if (m_pkModifier->GetActive() != bValue)
        m_pkModifier->SetActive(bValue);
}

NiObject *NiPSysModifierActiveCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysModifierActiveCtlr *pPSysModifierActiveCtlr = new NiPSysModifierActiveCtlr;
    NiPSysModifierBoolCtlr::CopyMembers(pPSysModifierActiveCtlr, kCloning);
    return pPSysModifierActiveCtlr;
}

void NiPSysModifierActiveCtlr::CopyMembers(NiPSysModifierActiveCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierBoolCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysModifierActiveCtlr {

NiObject *Create() {
    return NiPSysModifierActiveCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysModifierActiveCtlr

NiObject *NiPSysModifierActiveCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysModifierActiveCtlr;
    return pObject;
}

void NiPSysModifierActiveCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierBoolCtlr::LoadBinary(kStream);
}

void NiPSysModifierActiveCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierBoolCtlr::LinkObject(kStream);
}

bool NiPSysModifierActiveCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierBoolCtlr::RegisterStreamables(kStream);
}

void NiPSysModifierActiveCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierBoolCtlr::SaveBinary(kStream);
}

bool NiPSysModifierActiveCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierBoolCtlr::IsEqual(pkObject);
}
