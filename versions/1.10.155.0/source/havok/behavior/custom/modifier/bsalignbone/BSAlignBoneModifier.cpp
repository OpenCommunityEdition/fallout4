#include <xmmintrin.h>
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bsalignbone/bsalignbonemodifier.h"
#include "havok/source/common/base/types/hkbasetypes.h"

BSAlignBoneModifier::BSAlignBoneModifier(const BSAlignBoneModifier &arAlignBoneModifier) : hkbModifier(arAlignBoneModifier),
                                         m_context(arAlignBoneModifier.m_context), m_boneIndex(arAlignBoneModifier.m_boneIndex),
                                         m_targetName(arAlignBoneModifier.m_targetName), m_rotation(arAlignBoneModifier.m_rotation),
                                         m_translation(arAlignBoneModifier.m_translation), m_mirrored(arAlignBoneModifier.m_mirrored),
                                         m_weaponBoneIndex(arAlignBoneModifier.m_weaponBoneIndex),
                                         m_weaponMirroredBoneIndex(arAlignBoneModifier.m_weaponMirroredBoneIndex),
                                         m_debugVisuals(arAlignBoneModifier.m_debugVisuals), m_debugMode(arAlignBoneModifier.m_debugMode),
                                         m_debugTargetLocation(arAlignBoneModifier.m_debugTargetLocation),
                                         m_debugTargetRotation(arAlignBoneModifier.m_debugTargetRotation),
                                         m_hasTarget(arAlignBoneModifier.m_hasTarget), m_targetMS(arAlignBoneModifier.m_targetMS) {}

hkbNode *BSAlignBoneModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSAlignBoneModifier(*this);
}
