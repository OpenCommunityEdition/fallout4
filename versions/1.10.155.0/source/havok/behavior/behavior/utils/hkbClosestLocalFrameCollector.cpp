#include "havok/behavior/behavior/utils/hkbclosestlocalframecollector.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"

void hkbClosestLocalFrameCollector::setRigidBody(hkReferencedObject *apReferencedObject) {
    m_defaultHandle.m_frame = 0;
    m_defaultHandle.m_rigidBody = 0;
    m_defaultHandle.m_character = 0;
    m_defaultHandle.m_animationBoneIndex = -1;
    m_defaultHandle.m_rigidBody = apReferencedObject;
}

void hkbClosestLocalFrameCollector::setMinimumDistance(float afValue) {
    m_minDistance = afValue;
}

void hkbClosestLocalFrameCollector::setGroup(const hkLocalFrameGroup *apLocalFrameGroup) {
    m_group = apLocalFrameGroup;
}
