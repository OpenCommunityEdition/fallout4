#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"

namespace CreateNS_NiSwitchNode {

NiObject *Create() {
    return NiSwitchNode::CreateObject();
}

}  // namespace CreateNS_NiSwitchNode

void NiSwitchNode::LinkObject(NiStream &kStream) {
    NiNode::LinkObject(kStream);
}

bool NiSwitchNode::RegisterStreamables(NiStream &kStream) {
    return NiNode::RegisterStreamables(kStream);
}
