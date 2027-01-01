#include "bsmain/bsbehaviorgraphextradata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSBehaviorGraphExtraData::~BSBehaviorGraphExtraData() {}

NiObject *BSBehaviorGraphExtraData::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSBehaviorGraphExtraData::CopyMembers(BSBehaviorGraphExtraData *apBehaviorGraphExtraData, NiCloningProcess &arCloningProcess) {}

void BSBehaviorGraphExtraData::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSBehaviorGraphExtraData::RegisterStreamables(NiStream &arStream) {
    bool bRegisterStreamables = NiExtraData::RegisterStreamables(arStream);
    if (bRegisterStreamables)
        arStream.RegisterFixedString(GraphPath);
    return bRegisterStreamables;
}

bool BSBehaviorGraphExtraData::IsEqual(NiObject *apObject) {
    return NiExtraData::IsEqual(apObject);
}

namespace CreateNS_BSBehaviorGraphExtraData {

NiObject *Create() {
    return BSBehaviorGraphExtraData::CreateObject();
}

}  // namespace CreateNS_BSBehaviorGraphExtraData

void BSBehaviorGraphExtraData::Init() {
    SetName(TagS);
}
