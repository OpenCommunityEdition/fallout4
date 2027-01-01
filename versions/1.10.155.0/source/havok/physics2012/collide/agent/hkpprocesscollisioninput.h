#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/hkstepinfo.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"

struct hkpAgent1nSector;
struct hkpCollisionAgentConfig;
struct hkpCollisionQualityInfo;

struct hkpProcessCollisionInput : public hkpCollisionInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpProcessCollisionInput);
    hkpProcessCollisionInput(const hkpProcessCollisionInput &);
    hkpProcessCollisionInput();
    ~hkpProcessCollisionInput();
    hkpProcessCollisionInput &operator=(const hkpProcessCollisionInput &);
    hkStepInfo m_stepInfo;
    hkPadSpu<hkpCollisionQualityInfo *> m_collisionQualityInfo;
    hkpAgent1nSector *m_spareAgentSector;
    void *m_dynamicsInfo;
    hkBool m_enableDeprecatedWelding;
    hkBool m_allowToSkipConfirmedCallbacks;
    hkpCollisionAgentConfig *m_config;
};
