#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niblendboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibooltimelineinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierboolctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

NiPSysModifierBoolCtlr::NiPSysModifierBoolCtlr(const char *pcModifierName) : NiPSysModifierCtlr(BSFixedString(pcModifierName)) {
}

NiPSysModifierBoolCtlr::NiPSysModifierBoolCtlr() {
}

NiInterpolator *NiPSysModifierBoolCtlr::CreatePoseInterpolator(unsigned short usIndex) {
    bool bValue;
    GetTargetBoolValue(bValue);
    return new NiBoolInterpolator(bValue);
}

void NiPSysModifierBoolCtlr::SynchronizePoseInterpolator(NiInterpolator *pkInterp, unsigned short usIndex) {
    NiInterpolator *pInterpolator;
    bool auStackX_8[8];
    if (!pkInterp) {
        pInterpolator = 0;
    } else {
        bool bValue;
        for (const NiRTTI *pkTmp = pkInterp->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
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

NiBlendInterpolator *NiPSysModifierBoolCtlr::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool,
    float fWeightThreshold, unsigned char ucArraySize) const {
    return new NiBlendBoolInterpolator(bManagerControlled, fWeightThreshold, ucArraySize);
}

void NiPSysModifierBoolCtlr::Update(NiUpdateData &UpdateData) {
    unsigned char active = m_uFlags.QFlags() >> 5 & 1;
    if (active) {
        m_fScaledTime = INVALID_TIME;
    } else if (DontDoUpdate(UpdateData.fTime)) {
        NiInterpolator *obj = m_spInterpolator;
        if (!obj)
            return;
        if (!obj->AlwaysUpdate())
            return;
    }
    NiInterpolator *obj2 = m_spInterpolator;
    if (!obj2)
        return;
    bool bValue;
    if (obj2->Update(m_fScaledTime, m_pkTarget, bValue))
        SetTargetBoolValue(bValue);
}

bool NiPSysModifierBoolCtlr::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsBoolValueSupported();
}

void NiPSysModifierBoolCtlr::CopyMembers(NiPSysModifierBoolCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierCtlr::CopyMembers(pkDest, kCloning);
}

void NiPSysModifierBoolCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierCtlr::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 167837800) {
        kStream.ReadLinkID();
        return;
    }
}

void NiPSysModifierBoolCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierCtlr::LinkObject(kStream);
    if (kStream.GetFileVersion() < 0xA010068) {
        NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
        m_spInterpolator = new NiBoolTimelineInterpolator(static_cast<NiBoolData *>(pObjectFromLinkID));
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
