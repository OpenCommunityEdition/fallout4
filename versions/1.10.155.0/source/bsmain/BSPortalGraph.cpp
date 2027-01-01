#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsportalgraph.local.h"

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

unsigned int BSPortalGraph::GetAlwaysRenderArrayCount() const {
    return m_kAlwaysRenderChildren.QSize();
}

bool BSPortalGraph::IsCompatibleEntry(BSPortalGraphEntry *apEntry) {
    if (this == apEntry->QPortalGraph() && uiWorldID == apEntry->QWorldID())
        return true;
    return false;
}
