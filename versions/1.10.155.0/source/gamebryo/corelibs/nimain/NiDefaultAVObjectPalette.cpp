#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nidefaultavobjectpalette.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_NiDefaultAVObjectPalette {

NiObject * Create() {
    return NiDefaultAVObjectPalette::CreateObject();
}

}  // namespace CreateNS_NiDefaultAVObjectPalette

bool NiDefaultAVObjectPalette::RegisterStreamables(NiStream &stream) {
    return NiAVObjectPalette::RegisterStreamables(stream);
}
