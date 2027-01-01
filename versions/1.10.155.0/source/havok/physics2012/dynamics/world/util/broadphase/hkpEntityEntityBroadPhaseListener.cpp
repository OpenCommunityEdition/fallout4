#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/util/broadphase/hkpentityentitybroadphaselistener.h"

hkpEntityEntityBroadPhaseListener::hkpEntityEntityBroadPhaseListener(hkpWorld *apWorld) : m_world(apWorld) {}
