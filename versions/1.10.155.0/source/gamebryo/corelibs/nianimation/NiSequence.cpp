#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nisequence.h"
#include "gamebryo/corelibs/nianimation/nitextkeyextradata.h"
#include "gamebryo/corelibs/nianimation/nitransformcontroller.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

NiSequence::~NiSequence() {
    _NiFree(m_pcName);
    for (unsigned int i = 0; i < m_kCtrl.GetSize(); ++i) {
        m_kCtrl.RemoveAt(i);
        char *element = m_kObjectName.RemoveAt(i);
        _NiFree(element);
    }
}

NiSequence *NiSequence::ConvertSequence(const NiStream &kStream, unsigned int uiIndex, const char *pcSequenceName) {
    return 0;
}

bool NiSequence::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

void NiSequence::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
}

NiObject *NiSequence::CreateObject() {
    return new NiSequence(0, 12, 12);
}

bool NiSequence::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject);
}
