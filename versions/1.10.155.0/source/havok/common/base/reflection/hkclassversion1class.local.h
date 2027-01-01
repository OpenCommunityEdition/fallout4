#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkClassEnum;
class hkClassEnumVersion1;
class hkClassMember;
class hkCustomAttributes;
struct hkInternalClassMember;

class hkClassVersion1 {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClassVersion1);
    static const hkClass &staticClass();
    hkClassVersion1();
    static const hkInternalClassMember Members[];
protected:
    const char *m_name;
    const hkClass *m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    const hkClassEnumVersion1 *m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember *m_declaredMembers;
    int m_numDeclaredMembers;
    hkBool m_hasVtable;
    char m_padToSizeOfClass[7];
};

class hkClassVersion2 {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClassVersion2);
    static const hkClass &staticClass();
    hkClassVersion2();
    static const hkInternalClassMember Members[];
protected:
    const char *m_name;
    const hkClass *m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    const hkClassEnumVersion1 *m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember *m_declaredMembers;
    int m_numDeclaredMembers;
    void *m_defaults;
};

class hkClassMemberVersion1 {
public:
    enum Type {
        TYPE_VOID,
        TYPE_BOOL,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_INT64,
        TYPE_UINT64,
        TYPE_REAL,
        TYPE_VECTOR4,
        TYPE_QUATERNION,
        TYPE_MATRIX3,
        TYPE_ROTATION,
        TYPE_QSTRANSFORM,
        TYPE_MATRIX4,
        TYPE_TRANSFORM,
        TYPE_ZERO,
        TYPE_POINTER,
        TYPE_FUNCTIONPOINTER,
        TYPE_ARRAY,
        TYPE_INPLACEARRAY,
        TYPE_ENUM,
        TYPE_STRUCT,
        TYPE_SIMPLEARRAY,
        TYPE_HOMOGENEOUSARRAY,
        TYPE_VARIANT,
        TYPE_CSTRING,
        TYPE_ULONG,
        TYPE_FLAGS,
        TYPE_MAX,
    };
    enum Flags {
        POINTER_OPTIONAL = 1,
        POINTER_VOIDSTAR,
        ENUM_8 = 8,
        ENUM_16 = 16,
        ENUM_32 = 32,
        ARRAY_RAWDATA = 64,
    };
    enum Range {
        INVALID,
        DEFAULT,
        ABS_MIN,
        ABS_MAX = 4,
        SOFT_MIN = 8,
        SOFT_MAX = 16,
        RANGE_MAX = 32,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClassMemberVersion1);
    static const hkClass &staticClass();
    hkClassMemberVersion1();
    static const hkInternalClassMember Members[];
    const char *m_name;
    const hkClass *m_class;
    const hkClassEnumVersion1 *m_enum;
    hkEnum<Type, unsigned char> m_type;
    hkEnum<Type, unsigned char> m_subtype;
    short m_cArraySize;
    unsigned short m_flags;
    unsigned short m_offset;
};

class hkClassEnumVersion1 {
public:
    class Item {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Item);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        int m_value;
        const char *m_name;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClassEnumVersion1);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
    const char *m_name;
    const Item *m_items;
    int m_numItems;
};

class hkClassMemberVersion3 {
public:
    enum Type {
        TYPE_VOID,
        TYPE_BOOL,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_INT64,
        TYPE_UINT64,
        TYPE_REAL,
        TYPE_VECTOR4,
        TYPE_QUATERNION,
        TYPE_MATRIX3,
        TYPE_ROTATION,
        TYPE_QSTRANSFORM,
        TYPE_MATRIX4,
        TYPE_TRANSFORM,
        TYPE_ZERO,
        TYPE_POINTER,
        TYPE_FUNCTIONPOINTER,
        TYPE_ARRAY,
        TYPE_INPLACEARRAY,
        TYPE_ENUM,
        TYPE_STRUCT,
        TYPE_SIMPLEARRAY,
        TYPE_HOMOGENEOUSARRAY,
        TYPE_VARIANT,
        TYPE_CSTRING,
        TYPE_ULONG,
        TYPE_FLAGS,
        TYPE_HALF,
        TYPE_STRINGPTR,
        TYPE_MAX,
    };
    enum FlagValues {
        FLAGS_NONE,
        ALIGN_8 = 128,
        ALIGN_16 = 256,
        NOT_OWNED = 512,
        SERIALIZE_IGNORED = 0x400,
    };
    enum DeprecatedFlagValues {
        DEPRECATED_SIZE_8 = 8,
        DEPRECATED_ENUM_8 = 8,
        DEPRECATED_SIZE_16 = 16,
        DEPRECATED_ENUM_16 = 16,
        DEPRECATED_SIZE_32 = 32,
        DEPRECATED_ENUM_32 = 32,
    };
    struct TypeProperties {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TypeProperties);
        hkEnum<hkClassMember::Type, unsigned char> m_type;
        const char *m_name;
        short m_size;
        short m_align;
    };
    typedef hkFlags<FlagValues, unsigned short> Flags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClassMemberVersion3);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
private:
    const char *m_name;
    const hkClass *m_class;
    const hkClassEnum *m_enum;
    hkEnum<Type, unsigned char> m_type;
    hkEnum<Type, unsigned char> m_subtype;
    short m_cArraySize;
    hkFlags<FlagValues, unsigned short> m_flags;
    unsigned short m_offset;
    const hkCustomAttributes *m_attributes;
};

class hkClassVersion3 {
public:
    enum SignatureFlags {
        SIGNATURE_LOCAL = 1,
    };
    enum FlagValues {
        FLAGS_NONE,
        FLAGS_NOT_SERIALIZABLE,
    };
    typedef hkFlags<FlagValues, unsigned int> Flags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClassVersion3);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
protected:
    const char *m_name;
    const hkClass *m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    const hkClassEnum *m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember *m_declaredMembers;
    int m_numDeclaredMembers;
    const void *m_defaults;
    const hkCustomAttributes *m_attributes;
    hkFlags<FlagValues, unsigned int> m_flags;
    int m_describedVersion;
};
