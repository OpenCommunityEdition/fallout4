#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hkpConstraintModifier;
class hkpConstraintMotor;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpGenericConstraintDataScheme {
public:
    struct ConstraintInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintInfo);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        int m_maxSizeOfSchema;
        int m_sizeOfSchemas;
        int m_numSolverResults;
        int m_numSolverElemTemps;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpGenericConstraintDataScheme);
    static const hkClass &staticClass();
    hkpGenericConstraintDataScheme(hkFinishLoadedObjectFlag);
    hkpGenericConstraintDataScheme();
    static const hkInternalClassMember Members[];
    hkpConstraintInfo m_info;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_data;
    hkArray<int, hkContainerHeapAllocator> m_commands;
    hkArray<hkpConstraintModifier *, hkContainerHeapAllocator> m_modifiers;
    hkArray<hkpConstraintMotor *, hkContainerHeapAllocator> m_motors;
};
