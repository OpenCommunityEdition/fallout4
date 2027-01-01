#include "havok/behavior/behavior/modifier/transformvector/hkbtransformvectormodifier.h"
#include "havok/behavior/behavior/modifier/transformvector/hkbtransformvectormodifierutils.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbTransformVectorModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    if (m_computeOnModify)
        hkbTransformVectorModifierUtils::modifyInternal(*this);
}
