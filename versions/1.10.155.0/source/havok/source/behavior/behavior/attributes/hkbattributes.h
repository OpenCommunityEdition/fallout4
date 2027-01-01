#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

struct hkbRoleAttribute {
    enum Role {
        ROLE_DEFAULT,
        ROLE_FILE_NAME,
        ROLE_BONE_INDEX,
        ROLE_EVENT_ID,
        ROLE_VARIABLE_INDEX,
        ROLE_ATTRIBUTE_INDEX,
        ROLE_TIME,
        ROLE_SCRIPT,
        ROLE_LOCAL_FRAME,
        ROLE_BONE_ATTACHMENT,
    };
    enum RoleFlags {
        FLAG_NONE,
        FLAG_RAGDOLL,
        FLAG_NORMALIZED,
        FLAG_NOT_VARIABLE = 4,
        FLAG_HIDDEN = 8,
        FLAG_OUTPUT = 16,
        FLAG_NOT_CHARACTER_PROPERTY = 32,
        FLAG_CHAIN = 64,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbRoleAttribute);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
    hkEnum<hkbRoleAttribute::Role, short> m_role;  // 0x0
    hkFlags<hkbRoleAttribute::RoleFlags, short> m_flags;  // 0x2
};
