#pragma once
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkClassEnum;
class hkClassEnumVersion1;
class hkClassMember;
class hkCustomAttributes;
struct hkInternalClassMember;

class hkClassVersion1 {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkClassVersion1();
    static const hkInternalClassMember Members[0];
protected:
    const char * m_name;  // 0x0
    const hkClass * m_parent;  // 0x8
    int m_objectSize;  // 0x10
    int m_numImplementedInterfaces;  // 0x14
    const hkClassEnumVersion1 * m_declaredEnums;  // 0x18
    int m_numDeclaredEnums;  // 0x20
    const hkClassMember * m_declaredMembers;  // 0x28
    int m_numDeclaredMembers;  // 0x30
    hkBool m_hasVtable;  // 0x34
    char m_padToSizeOfClass[7];  // 0x35
};

class hkClassVersion2 {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkClassVersion2();
    static const hkInternalClassMember Members[0];
protected:
    const char * m_name;  // 0x0
    const hkClass * m_parent;  // 0x8
    int m_objectSize;  // 0x10
    int m_numImplementedInterfaces;  // 0x14
    const hkClassEnumVersion1 * m_declaredEnums;  // 0x18
    int m_numDeclaredEnums;  // 0x20
    const hkClassMember * m_declaredMembers;  // 0x28
    int m_numDeclaredMembers;  // 0x30
    void * m_defaults;  // 0x38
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkClassMemberVersion1();
    static const hkInternalClassMember Members[0];
    const char * m_name;  // 0x0
    const hkClass * m_class;  // 0x8
    const hkClassEnumVersion1 * m_enum;  // 0x10
    hkEnum<hkClassMemberVersion1::Type, unsigned char> m_type;  // 0x18
    hkEnum<hkClassMemberVersion1::Type, unsigned char> m_subtype;  // 0x19
    short m_cArraySize;  // 0x1a
    unsigned short m_flags;  // 0x1c
    unsigned short m_offset;  // 0x1e
};

class hkClassEnumVersion1 {
public:
    class Item {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        int m_value;  // 0x0
        const char * m_name;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
    const char * m_name;  // 0x0
    const hkClassEnumVersion1::Item * m_items;  // 0x8
    int m_numItems;  // 0x10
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkEnum<hkClassMember::Type, unsigned char> m_type;  // 0x0
        const char * m_name;  // 0x8
        short m_size;  // 0x10
        short m_align;  // 0x12
    };
    typedef hkFlags<hkClassMemberVersion3::FlagValues, unsigned short> Flags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
private:
    const char * m_name;  // 0x0
    const hkClass * m_class;  // 0x8
    const hkClassEnum * m_enum;  // 0x10
    hkEnum<hkClassMemberVersion3::Type, unsigned char> m_type;  // 0x18
    hkEnum<hkClassMemberVersion3::Type, unsigned char> m_subtype;  // 0x19
    short m_cArraySize;  // 0x1a
    hkFlags<hkClassMemberVersion3::FlagValues, unsigned short> m_flags;  // 0x1c
    unsigned short m_offset;  // 0x1e
    const hkCustomAttributes * m_attributes;  // 0x20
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
    typedef hkFlags<hkClassVersion3::FlagValues, unsigned int> Flags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
protected:
    const char * m_name;  // 0x0
    const hkClass * m_parent;  // 0x8
    int m_objectSize;  // 0x10
    int m_numImplementedInterfaces;  // 0x14
    const hkClassEnum * m_declaredEnums;  // 0x18
    int m_numDeclaredEnums;  // 0x20
    const hkClassMember * m_declaredMembers;  // 0x28
    int m_numDeclaredMembers;  // 0x30
    const void * m_defaults;  // 0x38
    const hkCustomAttributes * m_attributes;  // 0x40
    hkFlags<hkClassVersion3::FlagValues, unsigned int> m_flags;  // 0x48
    int m_describedVersion;  // 0x4c
};
