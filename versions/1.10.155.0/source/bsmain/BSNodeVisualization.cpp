#include "bsmain/bsnodevisualization.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/gamebryoenums.h"

namespace BSNodeVisualization {

const BSFixedString AxisObjectName("AXISARROW");

const BSFixedString BoneVisNodeName("BONEVISNODE");

BSVisit::BSVisitControl ToggleSceneGeometryVisibility::operator()(BSGeometry *apGeom) {
    apGeom->SetAppCulled(bHide);
    return BSVisit::Continue;
}

BSVisit::BSVisitControl Visualizer::operator()(NiNode *apNode) {
    if (TestNode(apNode)) {
        if (bBones)
            AddBones(apNode);
        else
            AddAxis(apNode);
    }
    return BSVisit::Continue;
}

Visualizer::~Visualizer() {}

bool AllNodeVisualizer::TestNode(NiNode *apNode) const {
    return true;
}

}  // namespace BSNodeVisualization
