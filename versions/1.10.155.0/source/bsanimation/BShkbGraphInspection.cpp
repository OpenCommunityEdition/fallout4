#include "bsanimation/bshkbgraphinspection.h"
#include "bscore/bsassert.h"
#include "bscore/bsscraparray.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"

#undef BS_FILE
#define BS_FILE "BShkbGraphInspection.cpp"

namespace {

hkbNode *GetNodeCloneDefaultNodeTemplate(const BShkbUtils::RecursionParameters &arParams, hkbBehaviorGraph *apRootBehavior,
                                         hkbNode *apNodeTemplate) {
    if (arParams.InactiveAndDepth <= 0 && apRootBehavior)
        return apRootBehavior->getNodeClone(apNodeTemplate);
    return apNodeTemplate;
}

hkbNode *GetNodeTemplate(const BShkbUtils::RecursionParameters &arParams, hkbBehaviorGraph *apRootBehavior, hkbNode *apNodeClone) {
    if (arParams.InactiveAndDepth <= 0 && apRootBehavior)
        return apRootBehavior->getNodeTemplate(apNodeClone);
    return apNodeClone;
}

}  // namespace

namespace BShkbUtils {

bool GraphInspectionFunctor::operator()(const hkbContext &arHkbContext, hkbStateMachine &arHkbStateMachine,
                                      RecursionParameters &arRecursionParameters, BSScrapArray<StateRecursionData> &arScrapArray) {
    return false;
}

bool GraphInspectionFunctor::operator()(const hkbContext &arHkbContext, float afValue, hkbClipGenerator &arHkbClipGenerator,
                                      RecursionParameters &arRecursionParameters) {
    return true;
}

bool GraphInspectionFunctor::operator()(const hkbContext &arHkbContext, hkbModifier &arHkbModifier,
                                      RecursionParameters &arRecursionParameters) {
    return true;
}

void GraphInspectionFunctor::operator()(const hkbContext &arHkbContext, hkbGenerator &arHkbGenerator,
                                      RecursionParameters &arRecursionParameters) {}

void GraphInspectionFunctor::ActivateBlenderGeneratorChild(const hkbContext &arHkbContext, hkbBlenderGenerator &arHkbBlenderGenerator,
                                                           const RecursionParameters &arRecursionParameters, int aiValue,
                                                           RecursionParameters &arRecursionParameters2) {
    BSASSERT(502, false,
        "Precondition: If you are using 'bActivateWhileRecursing' configuration parameter, you need to implement this function.");
}

}  // namespace BShkbUtils
