#include "gamebryo/corelibs/nicollision/niobbnode.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

NiOBBNode::~NiOBBNode() {
    if (m_pLeft) {
        delete m_pLeft;
        delete m_pRight;
    }
}

void NiOBBNode::Transform(const NiTransform &xform) {
    m_box.Transform(xform);
}
