#include "bsmain/bsnodevisualization.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/gamebryoenums.h"

namespace BSNodeVisualization { extern BSFixedString AxisObjectName; }
namespace BSNodeVisualization { extern BSFixedString BoneVisNodeName; }
const char *BSstristr(const char *, const char *);

namespace BSNodeVisualization {

const BSFixedString AxisObjectName("AXISARROW");

const BSFixedString BoneVisNodeName("BONEVISNODE");

BSVisit::BSVisitControl Devisualizer::operator()(NiAVObject *apObj) {
    if (apObj->GetName() != AxisObjectName) {
        if (apObj->GetName() == BoneVisNodeName && apObj->GetParent())
            apObj->GetParent()->DetachChild(apObj);
    } else if (apObj->GetParent())
        apObj->GetParent()->DetachChild(apObj);
    return BSVisit::Continue;
}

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

bool AllBoneVisualizer::TestNode(NiNode *apNode) const {
    return !BSstristr(apNode->GetName().QString(), "_skin") && apNode->GetName() != BoneVisNodeName;
}

}  // namespace BSNodeVisualization
