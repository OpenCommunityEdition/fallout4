#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"

struct hkpCollisionAgentConfig;
struct hkpProcessCollisionInput;

struct hkpLinearCastCollisionInput : public hkpCollisionInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpLinearCastCollisionInput);
    hkpLinearCastCollisionInput();
    void set(const hkpProcessCollisionInput &);
    void setPathAndTolerance(const hkVector4f &, float);
    hkVector4f m_path;
    float m_maxExtraPenetration;
    float m_cachedPathLength;
    hkpCollisionAgentConfig *m_config;
};
