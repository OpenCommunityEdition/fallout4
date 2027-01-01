#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

NiObjectNET::NiObjectNET() {
    m_spControllers = 0;
    pExtra = 0;
}

void NiObjectNET::SetName(const BSFixedString &strName) {
    m_kName = strName;
}

void NiObjectNET::DeleteExtraData(unsigned short usExtraDataIndex) {
    if (pExtra)
        pExtra->Remove(usExtraDataIndex);
}

NiExtraData *NiObjectNET::GetExtraData(const BSFixedString &kKey) const {
    if (kKey.QLength() != 0 &&pExtra)
        return pExtra->FindExtra(kKey);
    return 0;
}

NiTimeController * NiObjectNET::GetController(const NiRTTI *pkRTTI) const {
    for (NiTimeController * pkCtrl = m_spControllers; pkCtrl; pkCtrl = pkCtrl->GetNext()) {
        for (const NiRTTI * pkTmp = pkCtrl->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
            if (pkTmp == pkRTTI)
                return pkCtrl;
        }
    }
    return 0;
}

void NiObjectNET::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
    kStream.LoadFixedString(m_kName);
    kStream.ReadMultipleLinkIDs();
    kStream.ReadLinkID();
}

void NiObjectNET::PostLinkObject(NiStream &kStream) {
    NiObject::PostLinkObject(kStream);
}
