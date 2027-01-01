#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"

namespace CreateNS_NiNode {

NiObject *Create() {
    return NiNode::CreateObject();
}

}  // namespace CreateNS_NiNode
