#pragma once
#include "havok/common/base/types/properties/hkrefcountedproperties.h"

inline hknpShape::hknpShape(hknpCollisionDispatchType::Enum dispatchType) {
    init(dispatchType);
}

inline hknpShape::MassConfig::MassConfig() {
    m_massOrNegativeDensity = -1.0f;
    m_inertiaFactor = 1.5f;
    m_quality = QUALITY_HIGH;
}

inline hknpShape::MassConfig::MassConfig(float massOrNegativeDensity, float inertiaFactor, Quality quality) {
    m_massOrNegativeDensity = massOrNegativeDensity;
    m_inertiaFactor = inertiaFactor;
    m_quality = quality;
}

inline hknpShape::MassConfig hknpShape::MassConfig::fromMass(float mass, float inertiaFactor, Quality quality) {
    return MassConfig(mass, inertiaFactor, quality);
}

inline hknpShape::MassConfig hknpShape::MassConfig::fromDensity(float density, float inertiaFactor, Quality quality) {
    return MassConfig(-density, inertiaFactor, quality);
}

inline float hknpShape::MassConfig::calcMassFromVolume(float volume) const {
    return m_massOrNegativeDensity >= 0.0f ? m_massOrNegativeDensity : -m_massOrNegativeDensity * volume;
}

inline void hknpShape::init(hknpCollisionDispatchType::Enum dispatchType) {
    m_dispatchType = dispatchType;
    m_properties = 0;
    m_numShapeKeyBits = 0;
    m_userData = 0;
    m_convexRadius = 0.0f;
    m_flags.clear();
}

inline void hknpShape::setFlags(hkFlags<FlagsEnum, unsigned short> flags) {
    m_flags = flags;
}

inline void hknpShape::setProperty(unsigned short propertyKey, hkReferencedObject *propertyObject) {
    if (!m_properties) {
        m_properties = new hkRefCountedProperties();
    }
    m_properties->addProperty(propertyKey, propertyObject);
}

inline void hknpShape::setMassProperties(const MassConfig &massConfig) {
    hkDiagonalizedMassProperties massProperties;
    buildMassProperties(massConfig, massProperties);
    setMassProperties(massProperties);
}

inline void hknpShape::setMassProperties(const hkDiagonalizedMassProperties &massProperties) {
    hknpShapeMassProperties *existing = static_cast<hknpShapeMassProperties *>(getProperty(hknpShapePropertyKeys::MASS_PROPERTIES));
    hknpShapeMassProperties *property = existing ? existing : new hknpShapeMassProperties();
    property->m_compressedMassProperties.pack(massProperties);
    setProperty(hknpShapePropertyKeys::MASS_PROPERTIES, property);
    if (!existing) {
        // now only the shape refers to it
        property->removeReference();
    }
}

inline hkResult hknpShape::getMassProperties(hkDiagonalizedMassProperties &massPropertiesOut) const {
    const hknpShapeMassProperties *massProperties = static_cast<const hknpShapeMassProperties *>(getProperty(hknpShapePropertyKeys::MASS_PROPERTIES));
    if (massProperties) {
        massProperties->m_compressedMassProperties.unpack(&massPropertiesOut);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

inline hkResult hknpShape::getMassProperties(hkMassProperties &massPropertiesOut) const {
    const hknpShapeMassProperties *massProperties = static_cast<const hknpShapeMassProperties *>(getProperty(hknpShapePropertyKeys::MASS_PROPERTIES));
    if (massProperties) {
        massProperties->m_compressedMassProperties.unpack(massPropertiesOut);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

inline hkReferencedObject *hknpShape::getProperty(unsigned short propertyKey) const {
    if (!m_properties) {
        return 0;
    }
    return m_properties->accessProperty(propertyKey);
}

inline bool hknpShape::isMutable() const {
    return const_cast<hknpShape *>(this)->getMutationSignals() != 0;
}
