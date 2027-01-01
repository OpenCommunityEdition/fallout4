#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"

void NiSwitchNode::LinkObject(NiStream &kStream) {
    NiNode::LinkObject(kStream);
}

bool NiSwitchNode::RegisterStreamables(NiStream &kStream) {
    return NiNode::RegisterStreamables(kStream);
}
