#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/combinetransforms/hkbcombinetransformsmodifier.h"
#include "havok/behavior/behavior/modifier/combinetransforms/hkbcombinetransformsmodifierutils.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbCombineTransformsModifier::hkbCombineTransformsModifier(const hkbCombineTransformsModifier &arHkbCombineTransformsModifier) :
                                                           hkbModifier(arHkbCombineTransformsModifier),
                                                           m_translationOut(arHkbCombineTransformsModifier.m_translationOut),
                                                           m_rotationOut(arHkbCombineTransformsModifier.m_rotationOut),
                                                           m_leftTranslation(arHkbCombineTransformsModifier.m_leftTranslation),
                                                           m_leftRotation(arHkbCombineTransformsModifier.m_leftRotation),
                                                           m_rightTranslation(arHkbCombineTransformsModifier.m_rightTranslation),
                                                           m_rightRotation(arHkbCombineTransformsModifier.m_rightRotation),
                                                           m_invertLeftTransform(arHkbCombineTransformsModifier.m_invertLeftTransform),
                                                           m_invertRightTransform(arHkbCombineTransformsModifier.m_invertRightTransform),
                                                           m_invertResult(arHkbCombineTransformsModifier.m_invertResult) {}

hkbNode *hkbCombineTransformsModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbCombineTransformsModifier(*this);
}

void hkbCombineTransformsModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbCombineTransformsModifierUtils::modifyInternal(*this);
}
