#pragma once
#include "havok/common/base/container/string/hkstring.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "havok/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"

inline void hknpGskCollisionCache::getLeafShapeKeysImpl(unsigned int *shapeKeyA, unsigned int *shapeKeyB) const {
    *shapeKeyB = getShapeKey();
}

inline void hknpGskCollisionCache::init() {
    hkString::memClear16(this, sizeof(hknpGskCollisionCache) >> 4);
    hknpCollisionCache::init(hknpCollisionCacheType::GSK, sizeof(hknpGskCollisionCache));
    m_gskCache.init();
    m_propertyKeysUsed = 0;
    m_propertyOffsets = 0;
}

// The manifold is added to the cache; its properties follow it.
template <class T>
inline T *hknpGskCollisionCache::promoteTo(int sizeOfT) {
    T *cache = reinterpret_cast<T *>(this);
    hkString::memClear16(this + 1, static_cast<int>((sizeOfT + 64 - sizeof(hknpGskCollisionCache)) >> 4));
    cache->m_maxImpulse.setMax();
    cache->m_fractionOfClippedImpulseToApply = 255;
    m_sizeDiv16 = static_cast<unsigned char>(sizeOfT >> 4);
    m_scratch.m_gsk.m_propertiesStartOffset = static_cast<unsigned char>(sizeOfT >> 4);
    m_propertyOffsets = 0xAAA00;
    return cache;
}

// The flags that the body with the higher priority asks for and the other one supports.
inline void hknpGskCollisionCache::setQuality(const hknpSolverInfo &solverInfo, const hknpBody &bodyA, const hknpBodyQuality *qualityA, const hknpMaterial &materialA, const hknpShape &shapeA, const hknpBody &bodyB, const hknpBodyQuality *qualityB, const hknpMaterial &materialB, const hknpShape &shapeB) {
    int flags;
    if (qualityA->m_priority >= qualityB->m_priority) {
        flags = qualityA->m_requestedFlags.get() & qualityB->m_supportedFlags.get();
    } else {
        flags = qualityA->m_supportedFlags.get() & qualityB->m_requestedFlags.get();
    }
    if (((materialA.m_flags.get() | materialB.m_flags.get()) & hknpCollisionFlags::ENABLE_TRIGGER_MODIFIER) | ((shapeA.getFlags().get() | shapeB.getFlags().get()) & hknpShape::USE_SINGLE_POINT_MANIFOLD)) {
        flags |= hknpBodyQuality::FORCE_GSK_SINGLE_POINT_MANIFOLD;
    }
    m_qualityFlagsOrTriggerFlags = static_cast<unsigned short>(flags);

    if (bodyA.m_flags.get() & bodyB.m_flags.get() & hknpCollisionFlags::TEMP_DROP_NEW_CVX_CVX_COLLISIONS) {
        hkSimdFloat32 contactDistanceA;
        contactDistanceA.setFromUint16(bodyA.m_maxContactDistance);
        hkSimdFloat32 contactDistanceB;
        contactDistanceB.setFromUint16(bodyB.m_maxContactDistance);
        hkSimdFloat32 distanceA;
        distanceA.load<1>(&materialA.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
        hkSimdFloat32 distanceB;
        distanceB.load<1>(&materialB.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
        hkSimdFloat32 tim;
        tim.setMax(distanceA, distanceB);
        tim = tim * solverInfo.m_distanceToLinearTim + (contactDistanceA + contactDistanceB);
        tim.storeSaturateUint16(&m_linearTim);
    }
}

inline void hknpGskCollisionCache::_destructCollisionCacheImpl(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, hknpJacobianConsumer *jacConsumer, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, hknpCollisionCacheDestructReason::Enum reason) const {
    if (hasManifoldData()) {
        hknpManifoldCollisionCache *manifoldCache = const_cast<hknpManifoldCollisionCache *>(static_cast<const hknpManifoldCollisionCache *>(this));
        manifoldCache->fireManifoldDestroyed(tl, sharedData, cdBodyA, cdBodyB, reason);
        if (manifoldCache->m_contactJacobianBlock) {
            jacConsumer->consume(manifoldCache->m_contactJacobianBlock, manifoldCache->m_contactJacobianOffset);
        }
    }
}

inline hknpContactPointSolverProperties *hknpManifoldCollisionCache::getSolverProperties() const {
    return reinterpret_cast<hknpContactPointSolverProperties *>(hkAddByteOffset(const_cast<hknpManifoldCollisionCache *>(this), getSolverPropertiesBufferOffset()));
}

inline float *hknpManifoldCollisionCache::getImpulsesApplied() const {
    return getSolverProperties()->getImpulsesApplied();
}

inline float *hknpManifoldCollisionCache::getDistanceOffsets() const {
    return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
}

inline float *hknpManifoldCollisionCache::getPreviousFrameRhs() const {
    return getSolverProperties()->getPrevFrameRhs(m_numContactPoints);
}

inline void hknpManifoldCollisionCache::demoteToCvxCvxCache() {
    m_propertyKeysUsed = 0;
    m_propertyOffsets = 0;
    m_scratch.m_gsk.m_propertiesStartOffset = 0;
    m_sizeDiv16 = sizeof(hknpGskCollisionCache) >> 4;
}

inline void hknpManifoldCollisionCache::_fireManifoldDestroyed(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, hknpCollisionCacheDestructReason::Enum reason) {
    const hknpCollisionFlags flags = m_collisionFlags;
    const hknpModifierManager::ModifierEntries &modifiers = tl.m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_MANIFOLD_CREATED_OR_DESTROYED];
    if (modifiers.m_allEnablingFlags & flags.get()) {
        for (int i = 0; i < modifiers.m_numModifiers; ++i) {
            if (modifiers.m_entries[i].m_enablingFlags.get() & flags.get()) {
                modifiers.m_entries[i].m_modifier->manifoldDestroyedCallback(tl, sharedData, cdBodyA, cdBodyB, this, reason);
            }
        }
    }
}

inline void hknpManifoldCollisionCache::setNumContactPoints(int numContactPoints, bool keepImpulses) {
    if (keepImpulses) {
        const int oldNumContactPoints = m_numContactPoints;
        m_numContactPoints = static_cast<unsigned char>(numContactPoints);
        if (numContactPoints > oldNumContactPoints) {
            hkString::memSet4(getImpulsesApplied() + oldNumContactPoints, 0, numContactPoints - oldNumContactPoints);
        }
        hkString::memClear16(getDistanceOffsets(), (2 * ((numContactPoints + 3) & ~3) * static_cast<int>(sizeof(float))) >> 4);
    } else {
        m_numContactPoints = static_cast<unsigned char>(numContactPoints);
        clearSolverProperties();
    }
    m_sizeDiv16 = static_cast<unsigned char>(static_cast<unsigned int>(getSolverPropertiesBufferOffset() + getSolverPropertiesSize()) >> 4);
}

inline void hknpManifoldCollisionCache::setContactJacobian(hknpCsContactJacWriter *jacobianWriter, void *jacobianStart) {
    hkBlockStreamBase::Block *block = jacobianWriter->getCurrentBlock();
    const __int64 offset = hkGetByteOffset(block, jacobianStart);
    m_contactJacobianBlock = block;
    m_contactJacobianOffset = static_cast<unsigned short>(offset);
}

inline hknpContactJacobian *hknpManifoldCollisionCache::getContactJacobian() const {
    return reinterpret_cast<hknpContactJacobian *>(reinterpret_cast<char *>(m_contactJacobianBlock) + m_contactJacobianOffset);
}

inline void hknpManifoldCollisionCache::copySolverProperties(void *dst) {
    hkString::memCpy16NonEmpty(dst, getSolverProperties(), getSolverPropertiesSize() >> 4);
}

inline void hknpManifoldCollisionCache::clearSolverProperties() {
    getSolverProperties()->clear(m_numContactPoints);
}

// Offsets are kept in units of four bytes, four bits for each property.
inline int hknpManifoldCollisionCache::getPropertyOffset(unsigned char key) const {
    const int index = key * 4;
    return ((m_propertyOffsets >> index) & 0xF) * 4;
}

inline void hknpManifoldCollisionCache::setPropertyOffset(unsigned char key, unsigned int offset) {
    const int index = key * 4;
    m_propertyOffsets = (m_propertyOffsets & ~(0xF << index)) | ((offset >> 2) << index);
}

inline int hknpManifoldCollisionCache::getPropertiesBufferOffset() const {
    return m_scratch.m_gsk.m_propertiesStartOffset << 4;
}

inline int hknpManifoldCollisionCache::getSolverPropertiesSize() const {
    return hknpContactPointSolverProperties::getTotalSize(m_numContactPoints);
}

inline int hknpManifoldCollisionCache::getModifierPropertiesOffset() const {
    return getPropertiesBufferOffset();
}

inline int hknpManifoldCollisionCache::getSolverPropertiesBufferOffset() const {
    return getPropertiesBufferOffset() + getModifierPropertiesSize();
}

// The place of the property 0 is the size so far; if that property is used, all 64 bytes are taken.
inline int hknpManifoldCollisionCache::getModifierPropertiesSize() const {
    const int sizeIfNotFull = (getPropertyOffset(BUFFER_SIZE_PROPERTY) + 15) & ~15;
    const int isFull = m_propertyKeysUsed & 1;
    return sizeIfNotFull * (1 - isFull) + isFull * 64;
}

namespace hknpCollisionCachePropertyUtils {

static inline bool _isPropertyUsed(unsigned char key, unsigned char propertyKeysUsed) {
    return (propertyKeysUsed & (1 << key)) != 0;
}

}  // namespace hknpCollisionCachePropertyUtils

template <class T>
inline T *hknpManifoldCollisionCache::accessProperty(PropertyKey key) const {
    if (hknpCollisionCachePropertyUtils::_isPropertyUsed(static_cast<unsigned char>(key), m_propertyKeysUsed)) {
        return reinterpret_cast<T *>(hkAddByteOffset(const_cast<hknpManifoldCollisionCache *>(this), getPropertiesBufferOffset() + getPropertyOffset(static_cast<unsigned char>(key))));
    }
    return 0;
}

template <class T>
inline T *hknpManifoldCollisionCache::allocateProperty(PropertyKey key, unsigned int alignment) {
    return static_cast<T *>(allocateProperty(key, sizeof(T), alignment));
}

inline float *hknpContactPointSolverProperties::getDistanceOffsets(int numContactPoints) {
    return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numContactPoints));
}

inline float *hknpContactPointSolverProperties::getPrevFrameRhs(int numContactPoints) {
    return hkAddByteOffset(m_impulsesAppliedBuffer, 2 * getSizeOfBuffer(numContactPoints));
}

inline int hknpContactPointSolverProperties::getSizeOfBuffer(int numContactPoints) {
    return static_cast<int>(((numContactPoints + 3) & ~3) * sizeof(float));
}

inline void hknpContactPointSolverProperties::clear(int numContactPoints) {
    hkString::memClear16(this, getTotalSize(numContactPoints) >> 4);
}

// Three values for each point.
inline int hknpContactPointSolverProperties::getTotalSize(int numContactPoints) {
    return 3 * ((numContactPoints + 3) & ~3) * static_cast<int>(sizeof(float));
}
