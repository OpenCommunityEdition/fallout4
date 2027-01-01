#include "gamebryo/corelibs/nicollision/niobbnode.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

void NiOBBNode::Transform(const NiTransform &xform) {
    m_box.Transform(xform);
}
