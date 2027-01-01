#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsportalgraph.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

BSPortalGraphEntry::BSPortalGraphEntry() {
    pPortalGraph = 0;
    uiWorldID = 0;
    bVisibleUnboundSpace = true;
    bEnableAccumulation = true;
}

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

NiAVObject *BSPortalGraph::GetAlwaysRenderAt(unsigned int i) const {
    return m_kAlwaysRenderChildren[i];
}

unsigned int BSPortalGraph::GetAlwaysRenderArrayCount() const {
    return m_kAlwaysRenderChildren.QSize();
}

bool BSPortalGraph::IsCompatibleEntry(BSPortalGraphEntry *apEntry) {
    if (this == apEntry->QPortalGraph() && uiWorldID == apEntry->QWorldID())
        return true;
    return false;
}
