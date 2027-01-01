#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

class hkbVariableInfo {
public:
    enum VariableType {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL,
        VARIABLE_TYPE_INT8,
        VARIABLE_TYPE_INT16,
        VARIABLE_TYPE_INT32,
        VARIABLE_TYPE_REAL,
        VARIABLE_TYPE_POINTER,
        VARIABLE_TYPE_VECTOR3,
        VARIABLE_TYPE_VECTOR4,
        VARIABLE_TYPE_QUATERNION,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbVariableInfo);
    static const hkClass & staticClass();
    bool isWord() const { return static_cast<unsigned char>(m_type.val()) <= 4; }
    bool isQuad() const { return static_cast<unsigned char>(m_type.val() - 6) <= 2; }
    static const hkInternalClassMember Members[0];
    hkbRoleAttribute m_role;  // 0x0
    hkEnum<hkbVariableInfo::VariableType, signed char> m_type;  // 0x4
};
