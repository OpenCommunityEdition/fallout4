#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

namespace hkAabbUtil { void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &); }
extern hkClass hknpCompoundShapeClass;

hknpCompoundShapeCinfo::hknpCompoundShapeCinfo() : m_instances(0), m_numInstances(0), m_capacity(0), m_isMutable(false), m_massConfig(0),
                                               m_instanceIdsOut(0) {}

hknpCompoundShapeCinfo::hknpCompoundShapeCinfo(const hknpShapeInstance *apHknpShapeInstance, int aiValue,
                                               const hknpShape::MassConfig *apMassConfig) : m_instances(apHknpShapeInstance),
                                               m_numInstances(aiValue), m_capacity(0), m_isMutable(false), m_massConfig(apMassConfig),
                                               m_instanceIdsOut(0) {}

void hknpCompoundShape::calcAabb(const hkTransformf &arTransformf, hkAabb &arAabb) const {
    hkAabbUtil::calcAabb(arTransformf, m_aabb, arAabb);
}

hknpShapeSignals *hknpCompoundShape::getMutationSignals() {
    if (m_isMutable)
        return &m_mutationSignals;
    return 0;
}

const hkClass *hknpCompoundShape::getClassType() const {
    return &hknpCompoundShapeClass;
}

void hknpCompoundShape::checkConsistency() const {}
