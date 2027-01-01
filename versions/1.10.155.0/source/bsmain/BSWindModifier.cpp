#include "bscore/memorymanager.h"
#include "bsmain/bswindmodifier.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSWindModifier::BSWindModifier() : fStrength(1.0f) {
    m_uiOrder = 4000;
}

NiObject *BSWindModifier::CreateClone(NiCloningProcess &arCloneData) {
    BSWindModifier *pWindModifier = new BSWindModifier;
    NiPSysModifier::CopyMembers(pWindModifier, arCloneData);
    pWindModifier->fStrength = fStrength;
    return pWindModifier;
}

void BSWindModifier::CopyMembers(BSWindModifier *apDest, NiCloningProcess &arCloneData) {
    NiPSysModifier::CopyMembers(apDest, arCloneData);
    apDest->fStrength = fStrength;
}

NiObject *BSWindModifier::CreateObject() {
    return new BSWindModifier;
}

namespace CreateNS_BSWindModifier {

NiObject *Create() {
    return BSWindModifier::CreateObject();
}

}  // namespace CreateNS_BSWindModifier

void BSWindModifier::LoadBinary(NiStream &arStream) {
    NiPSysModifier::LoadBinary(arStream);
    NiStreamLoadBinary(arStream, fStrength);
}

void BSWindModifier::LinkObject(NiStream &arStream) {
    NiPSysModifier::LinkObject(arStream);
}

bool BSWindModifier::RegisterStreamables(NiStream &arStream) {
    return NiPSysModifier::RegisterStreamables(arStream);
}

void BSWindModifier::SaveBinary(NiStream &arStream) {
    NiPSysModifier::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, fStrength);
}

bool BSWindModifier::IsEqual(NiObject *apObject) {
    bool bres = NiPSysModifier::IsEqual(apObject);
    if (bres)
        bres = fStrength == static_cast<BSWindModifier *>(apObject)->fStrength;
    return bres;
}
