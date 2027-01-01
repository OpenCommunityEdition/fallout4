#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundroom.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

BSMultiBoundRoom::BSMultiBoundRoom() {
    m_uFlags = m_uFlags | 0x800;
}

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
