#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nianimation/nistringpalette.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiStringPalette {

NiObject *Create() {
    return NiStringPalette::CreateObject();
}

}  // namespace CreateNS_NiStringPalette

NiObject *NiStringPalette::CreateObject() {
    AutoMemContext tempMemContext5(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    NiStringPalette *pkObject = new NiStringPalette;
    return pkObject;
}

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
        && static_cast<NiStringPalette *>(pkObject)->m_uiEndOfBuffer == m_uiEndOfBuffer && (!uiSize
        || !memcmp(static_cast<NiStringPalette *>(pkObject)->m_pcBuffer, m_pcBuffer, uiSize)))
        return true;
    return false;
}
