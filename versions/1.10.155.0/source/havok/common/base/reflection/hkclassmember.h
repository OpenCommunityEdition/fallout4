#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

class hkBool;
class hkClass;
class hkClassEnum;
class hkCustomAttributes;
struct hkInternalClassMember;
struct hkVariant;

class hkClassMember {
public:
    enum DeprecatedFlagValues {
        DEPRECATED_SIZE_8 = 8,
        DEPRECATED_ENUM_8 = 8,
        DEPRECATED_SIZE_16 = 16,
        DEPRECATED_ENUM_16 = 16,
        DEPRECATED_SIZE_32 = 32,
        DEPRECATED_ENUM_32 = 32,
    };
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
        TYPE_RELARRAY,
        TYPE_MAX,
    };
    enum FlagValues {
        FLAGS_NONE,
        ALIGN_8 = 128,
        ALIGN_16 = 256,
        NOT_OWNED = 512,
        SERIALIZE_IGNORED = 0x400,
        ALIGN_32 = 0x800,
        ALIGN_REAL = 256,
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
    typedef hkFlags<hkClassMember::FlagValues, unsigned short> Flags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    const char * getName() const;
    hkClassMember::Type getType() const;
    void setType(hkClassMember::Type);
    hkClassMember::Type getSubType() const;
    void setSubType(hkClassMember::Type);
    hkClassMember::Type getArrayType() const;
    int getSizeInBytes() const;
    int getAlignment() const;
    hkBool isNotOwner() const;
    int getTypeName(char *, int) const;
    int getArrayMemberSize() const;
    hkBool hasClass() const;
    const hkClass & getStructClass() const;
    const hkClass * getClass() const;
    hkBool hasEnumClass() const;
    const hkClassEnum & getEnumClass() const;
    int getCstyleArraySize() const;
    const hkClassEnum & getEnumType() const;
    int getEnumValue(const void *) const;
    void setEnumValue(void *, int) const;
    int getOffset() const;
    void setOffset(int);
    hkFlags<hkClassMember::FlagValues, unsigned short> & getFlags();
    const hkFlags<hkClassMember::FlagValues, unsigned short> & getFlags() const;
    const hkVariant * getAttribute(const char *) const;
    static hkClassMember::Type getTypeOf(const char *);
    static hkClassMember::Type getSubtypeOf(const char *);
    static const hkClassMember::TypeProperties & getClassMemberTypeProperties(hkClassMember::Type);
    static const hkInternalClassMember Members[0];
private:
    const char * m_name;  // 0x0
    const hkClass * m_class;  // 0x8
    const hkClassEnum * m_enum;  // 0x10
    hkEnum<hkClassMember::Type, unsigned char> m_type;  // 0x18
    hkEnum<hkClassMember::Type, unsigned char> m_subtype;  // 0x19
    short m_cArraySize;  // 0x1a
    hkFlags<hkClassMember::FlagValues, unsigned short> m_flags;  // 0x1c
    unsigned short m_offset;  // 0x1e
    const hkCustomAttributes * m_attributes;  // 0x20
};
