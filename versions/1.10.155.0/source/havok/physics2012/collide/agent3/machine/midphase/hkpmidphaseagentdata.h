#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent3/machine/1n/hkpagent1ntrack.h"

struct hkpMidphaseAgentData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMidphaseAgentData);
    int m_numShapeKeys;
    hkpAgent1nTrack m_agent1nTrack;
};
