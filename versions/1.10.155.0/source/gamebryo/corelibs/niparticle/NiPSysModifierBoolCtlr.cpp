#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierboolctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

NiPSysModifierBoolCtlr::NiPSysModifierBoolCtlr(const char *pcModifierName) : NiPSysModifierCtlr(BSFixedString(pcModifierName)) {
}

NiPSysModifierBoolCtlr::NiPSysModifierBoolCtlr() {
}

void NiPSysModifierBoolCtlr::SynchronizePoseInterpolator(NiInterpolator *pkInterp, unsigned short usIndex) {
    NiInterpolator * pInterpolator;
    bool auStackX_8[8];
    if (!pkInterp) {
        pInterpolator = 0;
    } else {
        bool bValue;
        for (const NiRTTI * pkTmp = pkInterp->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
            if (pkTmp == &NiBoolInterpolator::ms_RTTI) {
                bValue = true;
                goto finish;
            }
        }
        bValue = false;
    finish:
        pInterpolator = 0;
        if (bValue)
            pInterpolator = pkInterp;
    }
    GetTargetBoolValue(auStackX_8[0]);
    static_cast<NiBoolInterpolator *>(pInterpolator)->SetPoseValue(auStackX_8[0]);
}

void NiPSysModifierBoolCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierCtlr::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 167837800) {
        kStream.ReadLinkID();
        return;
    }
}

bool NiPSysModifierBoolCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierCtlr::RegisterStreamables(kStream);
}

void NiPSysModifierBoolCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierCtlr::SaveBinary(kStream);
}

bool NiPSysModifierBoolCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierCtlr::IsEqual(pkObject);
}
