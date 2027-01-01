#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"

bool hkbHandle::areHandlesSame(const hkbHandle &arHkbHandle, const hkbHandle &arHkbHandle2) {
    return arHkbHandle.m_frame == arHkbHandle2.m_frame && arHkbHandle.m_rigidBody == arHkbHandle2.m_rigidBody &&
        arHkbHandle.m_character == arHkbHandle2.m_character && arHkbHandle.m_animationBoneIndex == arHkbHandle2.m_animationBoneIndex;
}
