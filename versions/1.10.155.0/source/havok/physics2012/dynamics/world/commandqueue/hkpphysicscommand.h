#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"

class hkpConstraintInstance;

struct hkpPhysicsCommand {
    enum TYPE {
        TYPE_ADD_CONSTRAINT_TO_LOCKED_ISLAND,
        TYPE_REMOVE_CONSTRAINT_FROM_LOCKED_ISLAND,
        TYPE_END,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPhysicsCommand);
    hkpPhysicsCommand(TYPE);
    hkEnum<TYPE, unsigned char> m_type;
};

struct hkpConstraintInfoExtended : public hkpConstraintInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintInfoExtended);
    hkpConstraintInstance *m_constraint;
};
