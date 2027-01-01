#include "bsmain/bsbehaviorgraphextradata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

const BSFixedString BSBehaviorGraphExtraData::TagS("BGED");

BSBehaviorGraphExtraData::~BSBehaviorGraphExtraData() {}

NiObject *BSBehaviorGraphExtraData::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSBehaviorGraphExtraData::CopyMembers(BSBehaviorGraphExtraData *apBehaviorGraphExtraData, NiCloningProcess &arCloningProcess) {}

void BSBehaviorGraphExtraData::LoadBinary(NiStream &arStream) {
    NiExtraData::LoadBinary(arStream);
    arStream.LoadFixedString(GraphPath);
    NiStreamLoadBinary(arStream, bCtrlBaseSkel);
}

void BSBehaviorGraphExtraData::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSBehaviorGraphExtraData::RegisterStreamables(NiStream &arStream) {
    bool bRegisterStreamables = NiExtraData::RegisterStreamables(arStream);
    if (bRegisterStreamables)
        arStream.RegisterFixedString(GraphPath);
    return bRegisterStreamables;
}

void BSBehaviorGraphExtraData::SaveBinary(NiStream &arStream) {
    NiExtraData::SaveBinary(arStream);
    arStream.SaveFixedString(GraphPath);
    NiStreamSaveBinary(arStream, bCtrlBaseSkel);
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
