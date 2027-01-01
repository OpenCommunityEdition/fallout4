#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent3/machine/1n/hkpagent1ntrack.h"
#include "havok/physics2012/internal/collide/gjk/gskmanifold/hkpgskmanifold.h"
#include "havok/physics2012/internal/collide/gjk/hkpgskcache.h"

struct hkConvexListAgent3Data {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkConvexListAgent3Data);
    short m_inStreamModeCounter;
    hkpAgent1nTrack m_agentTrack;
};

struct hkPredGskAgent3Data {
    hkpGskCache m_gskCache;
    hkpGskManifold m_gskManifold;
};
