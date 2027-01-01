#include "bsmain/bsdamagestage.h"
#include "bsmain/bsninode.h"
#include "bsmain/bsrangenode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void BSDamageStage::CopyMembers(BSDamageStage *pDest, NiCloningProcess &arCloneData) {
    BSRangeNode::CopyMembers(pDest, arCloneData);
}

void BSDamageStage::LoadBinary(NiStream &arStream) {
    BSRangeNode::LoadBinary(arStream);
}

void BSDamageStage::LinkObject(NiStream &arStream) {
    BSRangeNode::LinkObject(arStream);
}

void BSDamageStage::SaveBinary(NiStream &arStream) {
    BSRangeNode::SaveBinary(arStream);
}

bool BSDamageStage::IsEqual(NiObject *apObject) {
    return BSRangeNode::IsEqual(apObject);
}

namespace CreateNS_BSDamageStage {

NiObject *Create() {
    return BSDamageStage::CreateObject();
}

}  // namespace CreateNS_BSDamageStage

void BSDamageStage::UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags) {
    if ((m_uFlags.QFlags() & 1) == 0)
        NiNode::UpdateDownwardPass(UpdateData, uFlags);
}

void BSDamageStage::UpdateSelectedDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags) {
    if ((m_uFlags.QFlags() & 1) == 0)
        NiNode::UpdateSelectedDownwardPass(UpdateData, uFlags);
}

void BSDamageStage::UpdateRigidDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags) {
    if ((m_uFlags.QFlags() & 1) == 0)
        NiNode::UpdateRigidDownwardPass(UpdateData, uFlags);
}
