#include "havok/behavior/behavior/modifier/jiggler/hkbjigglergroup.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/jiggler/hkbjigglermodifier.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

void hkbJigglerModifier::activate(const hkbContext &context) {
    int numBones = 0;
    for (int i = 0; i < m_jigglerGroups.getSize(); ++i) {
        hkbBoneIndexArray *boneIndices = m_jigglerGroups[i]->m_boneIndices.val();
        numBones += !boneIndices ? 0 : boneIndices->m_boneIndices.getSize();
    }
    m_currentVelocitiesWS.setSize(0);
    m_currentVelocitiesWS.reserveExactly(numBones);
    m_currentVelocitiesWS.setSize(numBones, hkVector4f::getZero());
    m_currentPositions.reserveExactly(numBones);
    m_currentPositions.setSize(numBones);
    m_timeStep = 0.0f;
    m_initNextModify = true;
}

void hkbJigglerModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    predictiveModify(arHkbContext, arHkbGeneratorOutput, 0.0f);
}

void hkbJigglerModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_timeStep = afValue + m_timeStep;
}

hkbNode *hkbJigglerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbJigglerModifier(*this);
}

void hkbJigglerModifier::addJigglerGroup(hkbJigglerGroup *apHkbJigglerGroup) {
    m_jigglerGroups.pushBack(apHkbJigglerGroup);
    apHkbJigglerGroup->addReference();
}

void hkbJigglerModifier::computeJiggleBoneOrientation(const hkQsTransformf &modelFromParent, const hkQsTransformf &modelFromBone,
    const hkQsTransformf &initialChild, const hkQsTransformf &jiggleChild, hkQuaternionf &orientation) {
    hkQsTransformf initialModel;
    hkQsTransformf jiggleModel;
    initialModel.setMul(modelFromParent, initialChild);
    jiggleModel.setMul(modelFromParent, jiggleChild);
    hkQuaternionf delta;
    computeRotation(modelFromBone.m_translation, initialModel.m_translation, jiggleModel.m_translation, delta);
    orientation.setMul(delta, modelFromBone.m_rotation);
}

void hkbJigglerModifier::computeJiggleBoneTransformIgnoreSiblings(const hkQsTransformf &worldFromModel,
    const hkbJigglerGroup &jigglerGroup, const hkQuaternionf &rotationWS, bool hasChildBones, hkQsTransformf &modelFromBone,
    bool &propagetOrNot) {
    hkQsTransformf worldFromBone;
    worldFromBone.setMul(worldFromModel, modelFromBone);
    if (!jigglerGroup.m_propagateToChildren && !hasChildBones) {
        worldFromBone.m_rotation.setMul(rotationWS, worldFromBone.m_rotation);
        propagetOrNot = false;
    } else {
        worldFromBone.m_rotation.setMul(rotationWS, worldFromBone.m_rotation);
        propagetOrNot = true;
    }
    modelFromBone.setMulInverseMul(worldFromModel, worldFromBone);
}

void hkbJigglerModifier::rotateModelFromBone(const hkQuaternionf &rotation, const hkQsTransformf &modelFromParent,
    hkQsTransformf &parentFromBone) {
    hkQsTransformf modelFromBone;
    modelFromBone.setMul(modelFromParent, parentFromBone);
    hkQuaternionf rotated;
    rotated.setMul(rotation, modelFromBone.m_rotation);
    modelFromBone.m_rotation = rotated;
    parentFromBone.setMulInverseMul(modelFromParent, modelFromBone);
}
