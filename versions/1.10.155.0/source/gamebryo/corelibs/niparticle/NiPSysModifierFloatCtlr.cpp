#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niblendfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr(const char *pcModifierName) : NiPSysModifierCtlr(BSFixedString(pcModifierName)) {
}

NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr() {
}

NiInterpolator *NiPSysModifierFloatCtlr::CreatePoseInterpolator(unsigned short usIndex) {
    float fValue;
    GetTargetFloatValue(fValue);
    return new NiFloatInterpolator(fValue);
}

NiBlendInterpolator *NiPSysModifierFloatCtlr::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool,
    float fWeightThreshold, unsigned char ucArraySize) const {
    return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold, ucArraySize);
}

bool NiPSysModifierFloatCtlr::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsFloatValueSupported();
}

void NiPSysModifierFloatCtlr::CopyMembers(NiPSysModifierFloatCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierCtlr::CopyMembers(pkDest, kCloning);
}

void NiPSysModifierFloatCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierCtlr::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 167837800)
        kStream.ReadLinkID();
}

void NiPSysModifierFloatCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierCtlr::LinkObject(kStream);
    if (kStream.GetFileVersion() < 0xA010068) {
        NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiFloatInterpolator(static_cast<NiFloatData *>(pObjectFromLinkID));
    }
}

bool NiPSysModifierFloatCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierCtlr::RegisterStreamables(kStream);
}

void NiPSysModifierFloatCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierCtlr::SaveBinary(kStream);
}

bool NiPSysModifierFloatCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierCtlr::IsEqual(pkObject);
}
