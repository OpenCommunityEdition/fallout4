#include <string.h>
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

int BSsprintf(char * apDest, unsigned __int64 auiSize, const char * apFormat, ...);

void NiControllerSequence::GetObjectNameAt(unsigned int uiIndex, char *pcObjectName) const {
    if (!pcObjectName)
        return;
    if (!m_pkInterpArray[uiIndex].m_spInterpolator) {
        *pcObjectName = '\0';
        return;
    }
    NiControllerSequence::IDTag * entry = &m_pkIDTagArray[uiIndex];
    unsigned __int64 uiStrLen = strlen(entry->GetAVObjectName().QString()) + 1;
    if (entry->GetPropertyType().QString()) {
        uiStrLen += static_cast<unsigned int>(strlen(entry->GetPropertyType().QString())) + 6;
        BSsprintf(pcObjectName, uiStrLen, "%s\n%s%s", entry->GetAVObjectName().QString(), "PROP\n", entry->GetPropertyType().QString());
    } else {
        strcpy_s(pcObjectName, uiStrLen, entry->GetAVObjectName().QString());
    }
}

bool NiControllerSequence::VerifyDependencies(NiControllerSequence *pkSequence) {
    NiControllerSequence * pkPartnerSequence = pkSequence->m_pkPartnerSequence;
    while (pkPartnerSequence) {
        if (pkPartnerSequence == this)
            return false;
        pkPartnerSequence = pkPartnerSequence->m_pkPartnerSequence;
    }
    return true;
}

void NiControllerSequence::IDTag::SaveBinary(NiStream &kStream) {
    kStream.SaveFixedString(m_kAVObjectName);
    kStream.SaveFixedString(m_kPropertyType);
    kStream.SaveFixedString(m_kCtlrType);
    kStream.SaveFixedString(m_kCtlrID);
    kStream.SaveFixedString(m_kInterpolatorID);
}

void NiControllerSequence::IDTag::LoadBinary(NiStream &kStream, void *&__formal) {
    kStream.LoadFixedString(m_kAVObjectName);
    kStream.LoadFixedString(m_kPropertyType);
    kStream.LoadFixedString(m_kCtlrType);
    kStream.LoadFixedString(m_kCtlrID);
    kStream.LoadFixedString(m_kInterpolatorID);
}

namespace CreateNS_NiControllerSequence {

NiObject * Create() {
    return NiControllerSequence::CreateObject();
}

}  // namespace CreateNS_NiControllerSequence
