#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bspsysrecycleboundmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

#undef BS_FILE
#define BS_FILE "BSPSysRecycleBoundModifier.cpp"

const BSFixedString BSPSysRecycleBoundModifier::ModifierTagS("BSPSysRecycleBoundModifier");

BSPSysRecycleBoundModifier::BSPSysRecycleBoundModifier() : NiPSysModifier(ModifierTagS, 6500), BoundOffset(NiPoint3::ZERO),
    BoundExtents(NiPoint3::ZERO) {
    spBound = 0;
}

BSPSysRecycleBoundModifier::~BSPSysRecycleBoundModifier() {}

void BSPSysRecycleBoundModifier::SetBoundObject(NiAVObject *apBound) {
    spBound = apBound;
}

NiObject *BSPSysRecycleBoundModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 86);
    BSPSysRecycleBoundModifier *pkObject = new BSPSysRecycleBoundModifier;
    NiPSysModifier::CopyMembers(pkObject, kCloning);
    pkObject->BoundOffset = BoundOffset;
    pkObject->BoundExtents = BoundExtents;
    return pkObject;
}

void BSPSysRecycleBoundModifier::CopyMembers(BSPSysRecycleBoundModifier *apDest, NiCloningProcess &arCloning) {
    NiPSysModifier::CopyMembers(apDest, arCloning);
    apDest->BoundOffset = BoundOffset;
    apDest->BoundExtents = BoundExtents;
}

NiObject *BSPSysRecycleBoundModifier::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, BS_FILE, 116);
    return new BSPSysRecycleBoundModifier;
}

namespace CreateNS_BSPSysRecycleBoundModifier {

NiObject *Create() {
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

void BSPSysRecycleBoundModifier::LinkObject(NiStream &arStream) {
    NiPSysModifier::LinkObject(arStream);
    NiObject *pObjectFromLinkID = arStream.GetObjectFromLinkID();
    spBound = static_cast<NiAVObject *>(pObjectFromLinkID);
}

bool BSPSysRecycleBoundModifier::RegisterStreamables(NiStream &arStream) {
    bool bresult = NiPSysModifier::RegisterStreamables(arStream);
    if (bresult) {
        NiAVObject *obj = spBound;
        if (obj)
            obj->RegisterStreamables(arStream);
    }
    return bresult;
}

bool BSPSysRecycleBoundModifier::IsEqual(NiObject *apObject) {
    bool bequal = NiPSysModifier::IsEqual(apObject);
    if (bequal) {
        bequal &= static_cast<BSPSysRecycleBoundModifier *>(apObject)->BoundOffset == BoundOffset;
        bequal &= static_cast<BSPSysRecycleBoundModifier *>(apObject)->BoundExtents == BoundExtents;
    }
    return bequal;
}
