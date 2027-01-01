#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicledata.h"
#include "havok/physics/physics/extensions/vehicle/tyremarks/hknptyremarksinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

const hknpTyremarkPoint &hknpTyremarksWheel::getTyremarkPoint(int aiValue) const {
    return m_tyremarkPoints[(m_currentPosition + aiValue) % m_numPoints];
}

float hknpTyremarkPoint::getTyremarkStrength() const {
    return m_pointRight.m_quad.m128_f32[3];
}

hknpTyremarksInfo::hknpTyremarksInfo(const hknpVehicleData &data, int num_points) {
    m_minTyremarkEnergy = 0.0f;
    m_maxTyremarkEnergy = 0.0f;
    m_tyremarksWheel.setSize(data.m_numWheels);
    for (int i = 0; i < m_tyremarksWheel.getSize(); ++i) {
        hknpTyremarksWheel *tyremarksWheel = new hknpTyremarksWheel;
        tyremarksWheel->setNumPoints(num_points);
        m_tyremarksWheel[i] = tyremarksWheel;
    }
}

hknpTyremarksInfo::~hknpTyremarksInfo() {
    for (int i = 0; i < m_tyremarksWheel.getSize(); ++i)
        m_tyremarksWheel[i]->removeReference();
}
