#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkClass;
class hkClassEnum;
struct hkInternalClass;
struct hkInternalClassEnum;
struct hkInternalClassEnumItem;
struct hkInternalClassMember;
struct hkInternalCustomAttributes;

struct hkInternalCustomAttributes {
    struct Attribute {
        HK_DECLARE_PLACEMENT_ALLOCATOR();
        const char *m_name;
        const void *m_data;
        const hkClass *m_klass;
    };
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    const Attribute *m_attributes;
    int m_numAttributes;
};

struct hkInternalClassMember {
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    const char *m_name;
    const hkClass *m_class;
    const hkClassEnum *m_enum;
    unsigned char m_type;
    unsigned char m_subtype;
    unsigned short m_cArraySize;
    unsigned short m_flags;
    unsigned short m_offset;
    const hkInternalCustomAttributes *m_attributes;
};

struct hkInternalClassEnumItem {
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    int m_value;
    const char *m_name;
};

struct hkInternalClassEnum {
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    const char *m_name;
    const hkInternalClassEnumItem *m_items;
    int m_numItems;
    const hkInternalCustomAttributes *m_attributes;
    unsigned int m_flags;
};

struct hkInternalClass {
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    const char *m_name;
    const hkInternalClass *m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    const hkInternalClassEnum *m_declaredEnums;
    int m_numDeclaredEnums;
    const hkInternalClassMember *m_declaredMembers;
    int m_numDeclaredMembers;
    const void *m_defaults;
    const hkInternalCustomAttributes *m_attributes;
    int m_flags;
    int m_describedVersion;
};
