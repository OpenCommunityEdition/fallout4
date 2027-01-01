#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkpJacobianSchema;
struct hkpConstraintRuntime;

class hkpConstraintQueryOut {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintQueryOut);
    hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
    hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;
    hkPadSpu<void *> m_constraintRuntimeInMainMemory;
};
