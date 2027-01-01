#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bspsysinheritvelocitymodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

BSPSysInheritVelocityModifier::~BSPSysInheritVelocityModifier() {}

void BSPSysInheritVelocityModifier::SetEmitter(NiAVObject *apEmitter) {
    pEmitter = apEmitter;
}

namespace CreateNS_BSPSysInheritVelocityModifier {

NiObject * Create() {
    return BSPSysInheritVelocityModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysInheritVelocityModifier

bool BSPSysInheritVelocityModifier::RegisterStreamables(NiStream &arStream) {
    return NiPSysModifier::RegisterStreamables(arStream);
}

bool BSPSysInheritVelocityModifier::IsEqual(NiObject *apObject) {
    bool bequal = NiPSysModifier::IsEqual(apObject);
    if (bequal) {
        bequal &= PreviousPosition.x == static_cast<BSPSysInheritVelocityModifier *>(apObject)->PreviousPosition.x
            && PreviousPosition.y == static_cast<BSPSysInheritVelocityModifier *>(apObject)->PreviousPosition.y
                && PreviousPosition.z == static_cast<BSPSysInheritVelocityModifier *>(apObject)->PreviousPosition.z;
        bequal &= CurrentVelocity.x == static_cast<BSPSysInheritVelocityModifier *>(apObject)->CurrentVelocity.x
            && CurrentVelocity.y == static_cast<BSPSysInheritVelocityModifier *>(apObject)->CurrentVelocity.y
                && CurrentVelocity.z == static_cast<BSPSysInheritVelocityModifier *>(apObject)->CurrentVelocity.z;
        bequal &= fPreviousUpdateTime == static_cast<BSPSysInheritVelocityModifier *>(apObject)->fPreviousUpdateTime;
        bequal &= fChanceToInherit == static_cast<BSPSysInheritVelocityModifier *>(apObject)->fChanceToInherit;
        bequal &= fVelocityMultiplier == static_cast<BSPSysInheritVelocityModifier *>(apObject)->fVelocityMultiplier;
        bequal &= fVelocityVariation == static_cast<BSPSysInheritVelocityModifier *>(apObject)->fVelocityVariation;
    }
    return bequal;
}
