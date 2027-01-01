#include "havok/behavior/behavior/modifier/transformvector/hkbtransformvectormodifier.h"
#include "havok/behavior/behavior/modifier/transformvector/hkbtransformvectormodifierutils.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbTransformVectorModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbTransformVectorModifier(*this);
}

void hkbTransformVectorModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    if (m_computeOnModify)
        hkbTransformVectorModifierUtils::modifyInternal(*this);
}
