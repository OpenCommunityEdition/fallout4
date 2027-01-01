#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmaxdistancectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysFieldMaxDistanceCtlr::NiPSysFieldMaxDistanceCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysFieldMaxDistanceCtlr::NiPSysFieldMaxDistanceCtlr() {
}

void NiPSysFieldMaxDistanceCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysFieldModifier *>(m_pkModifier)->GetMaxDistance();
}

void NiPSysFieldMaxDistanceCtlr::SetTargetFloatValue(float fValue) {
    NiPSysModifier *pPSysModifier = m_pkModifier;
    static_cast<NiPSysFieldModifier *>(pPSysModifier)->SetMaxDistance(fValue);
}

NiObject *NiPSysFieldMaxDistanceCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysFieldMaxDistanceCtlr *pPSysFieldMaxDistanceCtlr = new NiPSysFieldMaxDistanceCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysFieldMaxDistanceCtlr, kCloning);
    return pPSysFieldMaxDistanceCtlr;
}

void NiPSysFieldMaxDistanceCtlr::CopyMembers(NiPSysFieldMaxDistanceCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysFieldMaxDistanceCtlr {

NiObject *Create() {
    return NiPSysFieldMaxDistanceCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysFieldMaxDistanceCtlr

NiObject *NiPSysFieldMaxDistanceCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysFieldMaxDistanceCtlr;
    return pObject;
}

void NiPSysFieldMaxDistanceCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysFieldMaxDistanceCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysFieldMaxDistanceCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysFieldMaxDistanceCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysFieldMaxDistanceCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
