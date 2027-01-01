#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bspsysrecycleboundmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

void BSPSysRecycleBoundModifier::SetBoundObject(NiAVObject *apBound) {
    spBound = apBound;
}

namespace CreateNS_BSPSysRecycleBoundModifier {

NiObject * Create() {
    return BSPSysRecycleBoundModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysRecycleBoundModifier

void BSPSysRecycleBoundModifier::SaveBinary(NiStream &arStream) {
    NiPSysModifier::SaveBinary(arStream);
    BoundOffset.SaveBinary(arStream);
    BoundExtents.SaveBinary(arStream);
    arStream.SaveLinkID(spBound);
}

void BSPSysRecycleBoundModifier::LoadBinary(NiStream &arStream) {
    NiPSysModifier::LoadBinary(arStream);
    BoundOffset.LoadBinary(arStream);
    BoundExtents.LoadBinary(arStream);
    arStream.ReadLinkID();
}

bool BSPSysRecycleBoundModifier::IsEqual(NiObject *apObject) {
    bool bequal = NiPSysModifier::IsEqual(apObject);
    if (bequal) {
        bequal &= static_cast<BSPSysRecycleBoundModifier *>(apObject)->BoundOffset.x == BoundOffset.x
            && static_cast<BSPSysRecycleBoundModifier *>(apObject)->BoundOffset.y == BoundOffset.y
                && static_cast<BSPSysRecycleBoundModifier *>(apObject)->BoundOffset.z == BoundOffset.z;
        bequal &= static_cast<BSPSysRecycleBoundModifier *>(apObject)->BoundExtents.x == BoundExtents.x
            && static_cast<BSPSysRecycleBoundModifier *>(apObject)->BoundExtents.y == BoundExtents.y
                && static_cast<BSPSysRecycleBoundModifier *>(apObject)->BoundExtents.z == BoundExtents.z;
    }
    return bequal;
}
