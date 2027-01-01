#include "havok/physics2012/collide/boxbox/hkpboxboxcontactpoint.h"
#include "havok/physics2012/collide/boxbox/hkpboxboxmanifold.h"

hkpBoxBoxManifold::hkpBoxBoxManifold() {
    m_contactPoints[0].m_contactPointId = 0;
    m_contactPoints[1].m_contactPointId = 0;
    m_contactPoints[2].m_contactPointId = 0;
    m_contactPoints[3].m_contactPointId = 0;
    m_contactPoints[4].m_contactPointId = 0;
    m_contactPoints[5].m_contactPointId = 0;
    m_contactPoints[6].m_contactPointId = 0;
    m_contactPoints[7].m_contactPointId = 0;
    m_faceVertexFeatureCount = 0;
    m_numPoints = 0;
    m_isComplete = false;
}
