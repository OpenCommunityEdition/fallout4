#include "gamebryo/corelibs/nianimation/nisequence.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiSequence *NiSequence::ConvertSequence(const NiStream &kStream, unsigned int uiIndex, const char *pcSequenceName) {
    return 0;
}

bool NiSequence::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

void NiSequence::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
}

bool NiSequence::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject);
}
