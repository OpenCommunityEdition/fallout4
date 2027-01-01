#include "gamebryo/corelibs/nicollision/niobbnode.h"
#include "gamebryo/corelibs/nicollision/niobbox.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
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

int NiOBBNode::FindIntersections(const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick, bool &bIntersects, NiAVObject *pObj,
    unsigned int uiChangeStamp) {
    if (uiChangeStamp != m_uiChangeStamp) {
        m_box.Transform(pObj->GetWorldTransform());
        m_uiChangeStamp = uiChangeStamp;
    }
    if (!m_box.TestIntersection(origin, dir))
        return 0;
    int ret;
    if (m_pLeft) {
        ret = m_pLeft->FindIntersections(origin, dir, pick, bIntersects, pObj, uiChangeStamp);
        if (ret >= 1)
            return ret;
    }
    if (m_pRight) {
        ret = m_pRight->FindIntersections(origin, dir, pick, bIntersects, pObj, uiChangeStamp);
        if (ret >= 1)
            return ret;
    }
    return 0;
}
