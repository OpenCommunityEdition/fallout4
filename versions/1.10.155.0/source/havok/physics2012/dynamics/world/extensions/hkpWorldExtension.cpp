#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/world/extensions/hkpworldextension.h"

hkpWorldExtension::hkpWorldExtension(int aiValue) : m_world(0), m_id(aiValue), m_attachmentCount(0) {}
