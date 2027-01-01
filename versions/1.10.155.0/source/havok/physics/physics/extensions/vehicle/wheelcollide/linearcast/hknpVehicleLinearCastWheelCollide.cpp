#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicledata.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpvehiclelinearcastwheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

namespace { hknpConvexShape *createCylinderShape(float, float, int, const hkVector4f &); }

void hknpVehicleLinearCastWheelCollide::setWheelShapes(const hknpVehicleInstance *vehicle, const hkArray<hknpShape *,
    hkContainerHeapAllocator> &shapes) {
    int numWheels = static_cast<unsigned char>(vehicle->m_data->m_numWheels);
    m_wheelStates.setSize(numWheels);
    for (unsigned char i = 0; i < numWheels; ++i) {
        m_wheelStates[i].m_shape = shapes[i];
        shapes[i]->addReference();
    }
}

hknpConvexShape *hknpVehicleLinearCastWheelCollide::createWheelShape(float width, float radius) {
    hkVector4f up;
    up.set(0.0f, 0.0f, 1.0f, 0.0f);
    return createCylinderShape(width * 0.5f, radius, 32, up);
}

void hknpVehicleLinearCastWheelCollide::updateBeforeCollisionDetection(const hknpVehicleInstance *apHknpVehicleInstance) {
    int iSize = m_wheelStates.getSize();
    for (unsigned char i = 0; i < iSize; ++i)
        updateWheelState(apHknpVehicleInstance, i);
}

void hknpVehicleLinearCastWheelCollide::addToWorld(hknpWorld *apHknpWorld) {}

void hknpVehicleLinearCastWheelCollide::removeFromWorld() {}

void hknpVehicleLinearCastWheelCollide::setCollisionFilterInfo(unsigned int auiValue) {}

void hknpVehicleLinearCastWheelCollide::wheelCollideCallback(const hknpVehicleInstance *apHknpVehicleInstance, unsigned char aucValue,
                                                             hknpVehicleWheelCollide::CollisionDetectionWheelOutput &arCollisionDetectionWheelOutput) {
    centerWheelContactPoint(apHknpVehicleInstance, aucValue, arCollisionDetectionWheelOutput);
}
