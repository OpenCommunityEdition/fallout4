#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisiondata.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisionoutput.h"
#include "havok/physics2012/collide/boxbox/hkpboxboxcollisiondetection.h"
#include "havok/physics2012/collide/boxbox/hkpboxboxcontactpoint.h"
#include "havok/physics2012/collide/boxbox/hkpboxboxmanifold.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"

void hkpBoxBoxCollisionDetection::removePoint(hkpBoxBoxManifold &arBoxBoxManifold, int aiValue) const {
    if (arBoxBoxManifold.m_contactPoints[aiValue].m_featureIdA <= 6)
        --arBoxBoxManifold.m_faceVertexFeatureCount;
    m_contactMgr->removeContactPointImpl(arBoxBoxManifold.m_contactPoints[aiValue].m_contactPointId, *m_result->m_constraintOwner);
    arBoxBoxManifold.removePoint(aiValue);
}

void hkpBoxBoxCollisionDetection::edgeEdgeValidationDataFromFeatureId(hkpBoxBoxCollisionDetection::hkpFeaturePointCache &arFeaturePointCache, const hkpFeatureContactPoint &arFeatureContactPoint) const {
    arFeaturePointCache.m_featureIndexA = arFeatureContactPoint.m_featureIdA;
    arFeaturePointCache.m_featureIndexB = arFeatureContactPoint.m_featureIdB;
}
