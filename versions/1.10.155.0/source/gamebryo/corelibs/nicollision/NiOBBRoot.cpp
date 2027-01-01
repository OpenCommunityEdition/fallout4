#include "gamebryo/corelibs/nicollision/niobbnode.h"
#include "gamebryo/corelibs/nicollision/niobbroot.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

NiOBBRoot::~NiOBBRoot() {
    delete m_pTree;
}

bool NiOBBRoot::TestCollision(NiOBBRoot *pTestRoot, NiAVObject *pThisObj, NiAVObject *pOtherObj, int iMaxDepth, int iTestMaxDepth) {
    if (this == pTestRoot || !pTestRoot)
        return false;
    return m_pTree->TestCollision(pTestRoot->m_pTree, pThisObj, pOtherObj, iMaxDepth, iTestMaxDepth, m_uiChangeStamp,
        pTestRoot->m_uiChangeStamp);
}

int NiOBBRoot::FindCollisions(NiOBBRoot *pTestRoot, NiAVObject *pThisRoot, NiAVObject *pOtherRoot, NiAVObject *pThisObj,
    NiAVObject *pOtherObj, int iMaxDepth, int iTestMaxDepth, bool &bCollision) {
    if (this == pTestRoot || !pTestRoot)
        return 0;
    unsigned int uiTestStamp = pTestRoot->m_uiChangeStamp;
    return m_pTree->FindCollisions(pTestRoot->m_pTree, pThisRoot, pOtherRoot, pThisObj, pOtherObj, iMaxDepth, iTestMaxDepth,
        m_uiChangeStamp, uiTestStamp, bCollision);
}

int NiOBBRoot::FindIntersections(const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick, bool &bIntersects, NiAVObject *pObj,
    unsigned int uiChangeStamp) {
    return m_pTree->FindIntersections(origin, dir, pick, bIntersects, pObj, uiChangeStamp);
}
