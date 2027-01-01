#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

class hkpJacobianSchema;
struct hkpConstraintRuntime;

class hkpConstraintQueryOut {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;  // 0x0
    hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;  // 0x8
    hkPadSpu<void *> m_constraintRuntimeInMainMemory;  // 0x10
};
