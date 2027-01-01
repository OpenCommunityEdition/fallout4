#pragma once

class hkClass;
class hkClassEnum;
struct hkInternalClass;
struct hkInternalClassEnum;
struct hkInternalClassEnumItem;
struct hkInternalClassMember;
struct hkInternalCustomAttributes;

struct hkInternalCustomAttributes {
    struct Attribute {
        static void * operator new(unsigned __int64, void *);
        static void operator delete(void *, unsigned __int64);
        static void operator delete(void *, void *);
        const char * m_name;  // 0x0
        const void * m_data;  // 0x8
        const hkClass * m_klass;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    const hkInternalCustomAttributes::Attribute * m_attributes;  // 0x0
    int m_numAttributes;  // 0x8
};

struct hkInternalClassMember {
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    const char * m_name;  // 0x0
    const hkClass * m_class;  // 0x8
    const hkClassEnum * m_enum;  // 0x10
    unsigned char m_type;  // 0x18
    unsigned char m_subtype;  // 0x19
    unsigned short m_cArraySize;  // 0x1a
    unsigned short m_flags;  // 0x1c
    unsigned short m_offset;  // 0x1e
    const hkInternalCustomAttributes * m_attributes;  // 0x20
};

struct hkInternalClassEnumItem {
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    int m_value;  // 0x0
    const char * m_name;  // 0x8
};

struct hkInternalClassEnum {
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    const char * m_name;  // 0x0
    const hkInternalClassEnumItem * m_items;  // 0x8
    int m_numItems;  // 0x10
    const hkInternalCustomAttributes * m_attributes;  // 0x18
    unsigned int m_flags;  // 0x20
};

struct hkInternalClass {
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    const char * m_name;  // 0x0
    const hkInternalClass * m_parent;  // 0x8
    int m_objectSize;  // 0x10
    int m_numImplementedInterfaces;  // 0x14
    const hkInternalClassEnum * m_declaredEnums;  // 0x18
    int m_numDeclaredEnums;  // 0x20
    const hkInternalClassMember * m_declaredMembers;  // 0x28
    int m_numDeclaredMembers;  // 0x30
    const void * m_defaults;  // 0x38
    const hkInternalCustomAttributes * m_attributes;  // 0x40
    int m_flags;  // 0x48
    int m_describedVersion;  // 0x4c
};
