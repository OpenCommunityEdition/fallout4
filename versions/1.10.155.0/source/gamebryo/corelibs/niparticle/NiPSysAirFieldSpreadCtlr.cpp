#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldspreadctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysAirFieldSpreadCtlr::NiPSysAirFieldSpreadCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysAirFieldSpreadCtlr::NiPSysAirFieldSpreadCtlr() {
}

void NiPSysAirFieldSpreadCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysAirFieldModifier *>(m_pkModifier)->GetSpread();
}

NiObject *NiPSysAirFieldSpreadCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysAirFieldSpreadCtlr *pPSysAirFieldSpreadCtlr = new NiPSysAirFieldSpreadCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysAirFieldSpreadCtlr, kCloning);
    return pPSysAirFieldSpreadCtlr;
}

void NiPSysAirFieldSpreadCtlr::CopyMembers(NiPSysAirFieldSpreadCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysAirFieldSpreadCtlr {

NiObject *Create() {
    return NiPSysAirFieldSpreadCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysAirFieldSpreadCtlr

NiObject *NiPSysAirFieldSpreadCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysAirFieldSpreadCtlr;
    return pObject;
}

void NiPSysAirFieldSpreadCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysAirFieldSpreadCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysAirFieldSpreadCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysAirFieldSpreadCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysAirFieldSpreadCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
