#include "bsanimation/bshkbgraphinspection.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

namespace {

hkbNode *GetNodeCloneDefaultNodeTemplate(const BShkbUtils::RecursionParameters &arParams, hkbBehaviorGraph *apRootBehavior, hkbNode *apNodeTemplate) {
    if (arParams.InactiveAndDepth <= 0 &&apRootBehavior)
        return apRootBehavior->getNodeClone(apNodeTemplate);
    return apNodeTemplate;
}

hkbNode *GetNodeTemplate(const BShkbUtils::RecursionParameters &arParams, hkbBehaviorGraph *apRootBehavior, hkbNode *apNodeClone) {
    if (arParams.InactiveAndDepth <= 0 &&apRootBehavior)
        return apRootBehavior->getNodeTemplate(apNodeClone);
    return apNodeClone;
}

}  // namespace
