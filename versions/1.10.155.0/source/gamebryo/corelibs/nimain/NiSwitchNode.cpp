#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace CreateNS_NiSwitchNode {

NiObject *Create() {
    return NiSwitchNode::CreateObject();
}

}  // namespace CreateNS_NiSwitchNode

void NiSwitchNode::LoadBinary(NiStream &kStream) {
    NiNode::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uFlags);
    NiStreamLoadBinary(kStream, m_iIndex);
    m_uFlags.SetBit(true, 2);
}

void NiSwitchNode::LinkObject(NiStream &kStream) {
    NiNode::LinkObject(kStream);
}

bool NiSwitchNode::RegisterStreamables(NiStream &kStream) {
    return NiNode::RegisterStreamables(kStream);
}

void NiSwitchNode::SaveBinary(NiStream &kStream) {
    NiNode::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveBinary(kStream, m_iIndex);
}
