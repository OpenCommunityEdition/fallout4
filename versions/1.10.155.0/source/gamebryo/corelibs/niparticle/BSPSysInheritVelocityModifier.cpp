#include <float.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bspsysinheritvelocitymodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSPSysInheritVelocityModifier::~BSPSysInheritVelocityModifier() {}

void BSPSysInheritVelocityModifier::SetEmitter(NiAVObject *apEmitter) {
    pEmitter = apEmitter;
}

void BSPSysInheritVelocityModifier::HandleReset() {
    fPreviousUpdateTime = FLT_MAX;
    CurrentVelocity.x = NiPoint3::ZERO.x;
    CurrentVelocity.y = NiPoint3::ZERO.y;
    float fValue = NiPoint3::ZERO.z;
    CurrentVelocity.z = fValue;
}

void BSPSysInheritVelocityModifier::CopyMembers(BSPSysInheritVelocityModifier *apDest, NiCloningProcess &arCloning) {
    NiPSysModifier::CopyMembers(apDest, arCloning);
    apDest->fChanceToInherit = fChanceToInherit;
    apDest->fVelocityMultiplier = fVelocityMultiplier;
    float fValue = fVelocityVariation;
    apDest->fVelocityVariation = fValue;
}

NiObject *BSPSysInheritVelocityModifier::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    return new BSPSysInheritVelocityModifier;
}

namespace CreateNS_BSPSysInheritVelocityModifier {

NiObject *Create() {
    return BSPSysInheritVelocityModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysInheritVelocityModifier

void BSPSysInheritVelocityModifier::LoadBinary(NiStream &arStream) {
    NiPSysModifier::LoadBinary(arStream);
    arStream.ReadLinkID();
    NiBinaryStream *pBinaryStream = &arStream.Istr();
    pBinaryStream->Read(&fChanceToInherit, 4);
    NiBinaryStream *pBinaryStream2 = &arStream.Istr();
    pBinaryStream2->Read(&fVelocityMultiplier, 4);
    NiBinaryStream *pBinaryStream3 = &arStream.Istr();
    pBinaryStream3->Read(&fVelocityVariation, 4);
}

bool BSPSysInheritVelocityModifier::RegisterStreamables(NiStream &arStream) {
    return NiPSysModifier::RegisterStreamables(arStream);
}

bool BSPSysInheritVelocityModifier::IsEqual(NiObject *apObject) {
    bool bequal = NiPSysModifier::IsEqual(apObject);
    if (bequal) {
        bequal &= PreviousPosition == static_cast<BSPSysInheritVelocityModifier *>(apObject)->PreviousPosition;
        bequal &= CurrentVelocity == static_cast<BSPSysInheritVelocityModifier *>(apObject)->CurrentVelocity;
        bequal &= fPreviousUpdateTime == static_cast<BSPSysInheritVelocityModifier *>(apObject)->fPreviousUpdateTime;
        bequal &= fChanceToInherit == static_cast<BSPSysInheritVelocityModifier *>(apObject)->fChanceToInherit;
        bequal &= fVelocityMultiplier == static_cast<BSPSysInheritVelocityModifier *>(apObject)->fVelocityMultiplier;
        bequal &= fVelocityVariation == static_cast<BSPSysInheritVelocityModifier *>(apObject)->fVelocityVariation;
    }
    return bequal;
}
