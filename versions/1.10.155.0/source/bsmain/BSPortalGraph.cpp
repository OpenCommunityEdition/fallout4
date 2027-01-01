#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsportalgraph.local.h"
#include "bsmain/bsutilities.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

BSPortalGraphEntry::BSPortalGraphEntry() {
    pPortalGraph = 0;
    uiWorldID = 0;
    bVisibleUnboundSpace = true;
    bEnableAccumulation = true;
}

namespace {

BSReadWriteLock VisMapLock;

}  // namespace

BSContainer::ForEachResult DoClearVisibilityMap::operator()(const void *apBuffer, BSCompoundFrustum *apCompoundFrustum) {
    BSCompoundFrustum::Free(apCompoundFrustum);
    return BSContainer::Continue;
}

void BSPortalGraphEntry::SetPortalGraph(BSPortalGraph *apPortalGraph) {
    pPortalGraph = apPortalGraph;
    spMultiBoundRoomRoot = 0;
}

void BSPortalGraphEntry::SetRoomRoot(BSMultiBoundRoom *apRoom) {
    spMultiBoundRoomRoot = apRoom;
}

BSPortalGraph::BSPortalGraph() {
    spPortalNodeRoot = 0;
    uiWorldID = 0;
    kAttachAlwaysRenderQueue.SetAllocSize(100);
    kDetachAlwaysRenderQueue.SetAllocSize(500);
}

NiAVObject *BSPortalGraph::GetAlwaysRenderAt(unsigned int i) const {
    return m_kAlwaysRenderChildren[i];
}

unsigned int BSPortalGraph::GetAlwaysRenderArrayCount() const {
    return m_kAlwaysRenderChildren.QSize();
}

NiAVObject *BSPortalGraph::GetAlwaysRenderObjectByName(const BSFixedString &aName) {
    NiAVObject *pret = 0;
    unsigned int i = 0;
    while (i < m_kAlwaysRenderChildren.QSize()) {
        pret = BSUtilities::GetObjectByName(m_kAlwaysRenderChildren[i], aName);
        ++i;
        if (!pret)
            continue;
        return pret;
    }
    return pret;
}

bool BSPortalGraph::IsCompatibleEntry(BSPortalGraphEntry *apEntry) {
    if (this == apEntry->QPortalGraph() && uiWorldID == apEntry->QWorldID())
        return true;
    return false;
}
