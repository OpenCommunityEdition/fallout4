#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiSkinData::BoneVertData::BoneVertData() : m_usVert(0), m_fWeight(0.0f) {}

namespace CreateNS_NiSkinData {

NiObject *Create() {
    return NiSkinData::CreateObject();
}

}  // namespace CreateNS_NiSkinData

void NiSkinData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiSkinData::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiObject::RegisterStreamables(kStream);
    return bResult != false;
}
