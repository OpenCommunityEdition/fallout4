#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent3/machine/nn/hkpagentnntrack.h"

struct hkpAgentNnMachinePaddedEntry : public hkpAgentNnEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentNnMachinePaddedEntry);
    unsigned int m_padOutTo16BytesAlignment[2];
};

struct hkpAgentNnMachineTimEntry : public hkpAgentNnEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAgentNnMachineTimEntry);
    float m_timeOfSeparatingNormal;
    hkVector4f m_separatingNormal;
};
