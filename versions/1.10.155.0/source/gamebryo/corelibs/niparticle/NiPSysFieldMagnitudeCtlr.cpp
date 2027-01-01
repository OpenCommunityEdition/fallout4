#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmagnitudectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysFieldMagnitudeCtlr::NiPSysFieldMagnitudeCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysFieldMagnitudeCtlr::NiPSysFieldMagnitudeCtlr() {
}

void NiPSysFieldMagnitudeCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysFieldModifier *>(m_pkModifier)->GetMagnitude();
}

void NiPSysFieldMagnitudeCtlr::SetTargetFloatValue(float fValue) {
    static_cast<NiPSysFieldModifier *>(m_pkModifier)->SetMagnitude(fValue);
}

NiObject *NiPSysFieldMagnitudeCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysFieldMagnitudeCtlr *pPSysFieldMagnitudeCtlr = new NiPSysFieldMagnitudeCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysFieldMagnitudeCtlr, kCloning);
    return pPSysFieldMagnitudeCtlr;
}

void NiPSysFieldMagnitudeCtlr::CopyMembers(NiPSysFieldMagnitudeCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysFieldMagnitudeCtlr {

NiObject *Create() {
    return NiPSysFieldMagnitudeCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysFieldMagnitudeCtlr

NiObject *NiPSysFieldMagnitudeCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysFieldMagnitudeCtlr;
    return pObject;
}

void NiPSysFieldMagnitudeCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysFieldMagnitudeCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysFieldMagnitudeCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysFieldMagnitudeCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysFieldMagnitudeCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
