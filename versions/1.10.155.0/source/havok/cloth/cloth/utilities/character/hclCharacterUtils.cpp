#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/utilities/character/hclcharacterutils.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hclCharacterUtils::repositionPerInstanceCollidables(hclClothInstance *apHclClothInstance) {
    for (int i = 0; i < apHclClothInstance->m_simClothInstances.getSize(); ++i) {
        if (apHclClothInstance->m_simClothInstances[i]->m_simClothData->m_collidableTransformMap.m_transformSetIndex >= 0)
            repositionPerInstanceCollidables(apHclClothInstance, apHclClothInstance->m_simClothInstances[i]);
    }
}

void hclCharacterUtils::_transferMotion(hclSimClothInstance *apHclSimClothInstance, hkQsTransformf &arQsTransformf) {
    int iSize = apHclSimClothInstance->m_simClothData->m_particleDatas.getSize();
    for (unsigned int i = 0; i < iSize; ++i) {
        apHclSimClothInstance->m_particlePositions[static_cast<int>(i)].setTransformedPos(arQsTransformf,
            apHclSimClothInstance->m_particlePositions[static_cast<int>(i)]);
        apHclSimClothInstance->m_particlePositionsPrevious[static_cast<int>(i)].setTransformedPos(arQsTransformf,
            apHclSimClothInstance->m_particlePositionsPrevious[static_cast<int>(i)]);
    }
}

void hclCharacterUtils::transferMotion(hclClothInstance *apHclClothInstance, hkQsTransformf &arQsTransformf,
                                       hkQsTransformf &arQsTransformf2, float afValue, float afValue2) {
    hkQsTransformf kQsTransformf;
    _calculateWorldDelta(arQsTransformf, arQsTransformf2, afValue, afValue2, kQsTransformf);
    for (int i = 0; i < apHclClothInstance->m_simClothInstances.getSize(); ++i)
        _transferMotion(apHclClothInstance->m_simClothInstances[i], kQsTransformf);
}

void hclCharacterUtils::transferMotion(hclSimClothInstance *apHclSimClothInstance, hkQsTransformf &arQsTransformf,
                                       hkQsTransformf &arQsTransformf2, float afValue, float afValue2) {
    hkQsTransformf kQsTransformf;
    _calculateWorldDelta(arQsTransformf, arQsTransformf2, afValue, afValue2, kQsTransformf);
    _transferMotion(apHclSimClothInstance, kQsTransformf);
}

void hclCharacterUtils::transferMotionPrevBufferOnly(hclSimClothInstance *apHclSimClothInstance, hkQsTransformf &arQsTransformf,
                                                     hkQsTransformf &arQsTransformf2, float afValue, float afValue2) {
    hkQsTransformf kQsTransformf;
    _calculateWorldDelta(arQsTransformf, arQsTransformf2, afValue, afValue2, kQsTransformf);
    int iSize = apHclSimClothInstance->m_simClothData->m_particleDatas.getSize();
    for (unsigned int i = 0; i < iSize; ++i)
        apHclSimClothInstance->m_particlePositionsPrevious[static_cast<int>(i)].setTransformedPos(kQsTransformf,
            apHclSimClothInstance->m_particlePositionsPrevious[static_cast<int>(i)]);
}

void hclCharacterUtils::_calculateWorldDelta(const hkQsTransformf &worldFromOldModelTransform,
    const hkQsTransformf &worldFromNewModelTransform, hkQsTransformf &worldDeltaOut) {
    hkQsTransformf oldModelFromWorld;
    oldModelFromWorld.setInverse(worldFromOldModelTransform);
    worldDeltaOut.setMul(worldFromNewModelTransform, oldModelFromWorld);
}

void hclCharacterUtils::teleport(hclClothInstance *apHclClothInstance, const hkQsTransformf &arQsTransformf,
                                 const hkQsTransformf &arQsTransformf2, hkQsTransformf &arQsTransformf3, hkBool aBool) {
    _calculateWorldDelta(arQsTransformf, arQsTransformf2, arQsTransformf3);
    for (int i = 0; i < apHclClothInstance->m_simClothInstances.getSize(); ++i)
        _teleport(apHclClothInstance->m_simClothInstances[i], arQsTransformf3, aBool);
}

void hclCharacterUtils::teleport(hclSimClothInstance *apHclSimClothInstance, const hkQsTransformf &arQsTransformf,
                                 const hkQsTransformf &arQsTransformf2, hkBool aBool) {
    hkQsTransformf kQsTransformf;
    _calculateWorldDelta(arQsTransformf, arQsTransformf2, kQsTransformf);
    _teleport(apHclSimClothInstance, kQsTransformf, aBool);
}
