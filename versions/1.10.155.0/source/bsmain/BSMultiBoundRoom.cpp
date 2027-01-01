#include "bsmain/bsmultiboundroom.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSMultiBoundRoom *BSMultiBoundRoom::GetMultiBoundRoom() {
    return this;
}

void BSMultiBoundRoom::UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags) {
    NiNode::UpdateDownwardPass(UpdateData, uFlags);
}

NiObject *BSMultiBoundRoom::CreateClone(NiCloningProcess &arCloningProcess) {
    return 0;
}

bool BSMultiBoundRoom::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject);
}

void BSMultiBoundRoom::LinkObject(NiStream &arStream) {}

void BSMultiBoundRoom::LoadBinary(NiStream &arStream) {}

void BSMultiBoundRoom::SaveBinary(NiStream &arStream) {}

bool BSMultiBoundRoom::RegisterStreamables(NiStream &arStream) {
    return true;
}
