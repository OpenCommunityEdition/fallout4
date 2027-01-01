#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nidefaultavobjectpalette.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiDefaultAVObjectPalette::CopyMembers(NiDefaultAVObjectPalette *pDest, NiCloningProcess &kCloning) {
    NiAVObjectPalette::CopyMembers(pDest, kCloning);
}

namespace CreateNS_NiDefaultAVObjectPalette {

NiObject *Create() {
    return NiDefaultAVObjectPalette::CreateObject();
}

}  // namespace CreateNS_NiDefaultAVObjectPalette

bool NiDefaultAVObjectPalette::RegisterStreamables(NiStream &stream) {
    return NiAVObjectPalette::RegisterStreamables(stream);
}

unsigned int NiDefaultAVObjectPalette::GetObjectCount() {
    return m_kHash.QSize();
}
