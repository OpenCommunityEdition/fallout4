#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkpCdBody;
class hkpContactMgr;
struct hkpProcessCollisionInput;

struct hkpAgentEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentEntry);
    unsigned char m_streamCommand;
    unsigned char m_agentType;
    unsigned char m_numContactPoints;
    unsigned char m_size;
};

struct hkpAgent3Input {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgent3Input);
    hkpAgent3Input() { m_overrideBodyA = 0; }
    hkPadSpu<const hkpCdBody *> m_bodyA;
    hkPadSpu<const hkpCdBody *> m_bodyB;
    hkPadSpu<const hkpCdBody *> m_overrideBodyA;
    hkPadSpu<const hkpProcessCollisionInput *> m_input;
    hkPadSpu<hkpContactMgr *> m_contactMgr;
    hkTransformf m_aTb;
};

struct hkpAgent3ProcessInput : public hkpAgent3Input {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgent3ProcessInput);
    hkPadSpu<float> m_distAtT1;
    hkVector4f m_linearTimInfo;
};

namespace hkAgent3 {

enum StreamCommand {
    STREAM_NULL,
    STREAM_END,
    STREAM_CALL,
    STREAM_CALL_FLIPPED,
    STREAM_CALL_WITH_TIM,
    STREAM_CALL_WITH_TIM_FLIPPED,
    STREAM_CALL_AGENT,
    TRANSFORM_FLAG = 8,
    STREAM_CALL_WITH_TRANSFORM = 10,
    STREAM_CALL_FLIPPED_WITH_TRANSFORM,
    STREAM_CALL_WITH_TIM_WITH_TRANSFORM,
    STREAM_CALL_WITH_TIM_FLIPPED_WITH_TRANSFORM,
    STREAM_CALL_AGENT_WITH_TRANSFORM,
};

enum Symmetric {
    IS_SYMMETRIC,
    IS_NOT_SYMMETRIC,
    IS_NOT_SYMMETRIC_AND_FLIPPED,
};

}  // namespace hkAgent3
