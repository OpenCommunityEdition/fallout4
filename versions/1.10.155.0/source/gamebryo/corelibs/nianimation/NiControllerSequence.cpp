#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiControllerSequence::ReplaceInterpolatorAt(NiInterpolator *pkInterp, unsigned int uiIndex) {
    m_pkInterpArray[uiIndex].m_spInterpolator = pkInterp;
}

void NiControllerSequence::RemoveNameControllerPair(unsigned int uiIndex) {
    RemoveInterpolator(uiIndex);
}

void NiControllerSequence::GetObjectNameAt(unsigned int uiIndex, char *pcObjectName) const {
    if (!pcObjectName)
        return;
    if (!m_pkInterpArray[uiIndex].m_spInterpolator) {
        *pcObjectName = '\0';
        return;
    }
    NiControllerSequence::IDTag *entry = &m_pkIDTagArray[uiIndex];
    unsigned __int64 uiStrLen = strlen(entry->GetAVObjectName().QString()) + 1;
    if (entry->GetPropertyType().QString()) {
        uiStrLen += static_cast<unsigned int>(strlen(entry->GetPropertyType().QString())) + 6;
        BSsprintf(pcObjectName, uiStrLen, "%s\n%s%s", entry->GetAVObjectName().QString(), "PROP\n", entry->GetPropertyType().QString());
    } else {
        BSstrcpy(pcObjectName, uiStrLen, entry->GetAVObjectName().QString());
    }
}

bool NiControllerSequence::VerifyDependencies(NiControllerSequence *pkSequence) {
    NiControllerSequence *pkPartnerSequence = pkSequence->m_pkPartnerSequence;
    while (pkPartnerSequence) {
        if (pkPartnerSequence == this)
            return false;
        pkPartnerSequence = pkPartnerSequence->m_pkPartnerSequence;
    }
    return true;
}

void NiControllerSequence::InterpArrayItem::SaveBinary(NiStream &kStream) {
    kStream.SaveLinkID(m_spInterpolator);
    kStream.SaveLinkID(m_spInterpCtlr);
    NiBinaryStream *pBinaryStream = &kStream.Ostr();
    pBinaryStream->Write(&m_ucPriority, 1);
}

void NiControllerSequence::IDTag::SaveBinary(NiStream &kStream) {
    kStream.SaveFixedString(m_kAVObjectName);
    kStream.SaveFixedString(m_kPropertyType);
    kStream.SaveFixedString(m_kCtlrType);
    kStream.SaveFixedString(m_kCtlrID);
    kStream.SaveFixedString(m_kInterpolatorID);
}

void NiControllerSequence::IDTag::LoadBinary(NiStream &kStream, void *&) {
    kStream.LoadFixedString(m_kAVObjectName);
    kStream.LoadFixedString(m_kPropertyType);
    kStream.LoadFixedString(m_kCtlrType);
    kStream.LoadFixedString(m_kCtlrID);
    kStream.LoadFixedString(m_kInterpolatorID);
}

bool NiControllerSequence::IDTag::IsEqual(const NiControllerSequence::IDTag &kDest) {
    return m_kAVObjectName == kDest.m_kAVObjectName && m_kPropertyType == kDest.m_kPropertyType && m_kCtlrType == kDest.m_kCtlrType && m_kCtlrID == kDest.m_kCtlrID && m_kInterpolatorID == kDest.m_kInterpolatorID;
}

namespace CreateNS_NiControllerSequence {

NiObject *Create() {
    return NiControllerSequence::CreateObject();
}

}  // namespace CreateNS_NiControllerSequence
