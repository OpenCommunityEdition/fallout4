#include <string.h>
#include "gamebryo/corelibs/nianimation/nistringpalette.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiStringPalette {

NiObject * Create() {
    return NiStringPalette::CreateObject();
}

}  // namespace CreateNS_NiStringPalette

bool NiStringPalette::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

void NiStringPalette::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiStringPalette::IsEqual(NiObject *pkObject) {
    if (!NiObject::IsEqual(pkObject))
        return false;
    unsigned int uiSize = m_uiAllocatedSize;
    if (static_cast<NiStringPalette *>(pkObject)->m_uiAllocatedSize == uiSize
        && static_cast<NiStringPalette *>(pkObject)->m_uiEndOfBuffer == m_uiEndOfBuffer && (uiSize == 0
            || memcmp(static_cast<NiStringPalette *>(pkObject)->m_pcBuffer, m_pcBuffer, uiSize) == 0))
        return true;
    return false;
}
