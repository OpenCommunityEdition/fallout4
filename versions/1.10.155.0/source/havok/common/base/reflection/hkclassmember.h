#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TypeProperties);
        hkEnum<Type, unsigned char> m_type;
        const char *m_name;
        short m_size;
        short m_align;
    };
    typedef hkFlags<FlagValues, unsigned short> Flags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClassMember);
    static const hkClass &staticClass();
    const char *getName() const { return m_name; }
    Type getType() const { return m_type; }
    void setType(Type t) { m_type = t; }
    Type getSubType() const { return m_subtype; }
    void setSubType(Type t) { m_subtype = t; }
    Type getArrayType() const;
    int getSizeInBytes() const;
    int getAlignment() const;
    hkBool isNotOwner() const;
    int getTypeName(char *, int) const;
    int getArrayMemberSize() const;
    hkBool hasClass() const { return hkBool(m_class != 0); }
    const hkClass &getStructClass() const;
    const hkClass *getClass() const;
    hkBool hasEnumClass() const { return hkBool(m_enum != 0); }
    const hkClassEnum &getEnumClass() const;
    int getCstyleArraySize() const;
    const hkClassEnum &getEnumType() const;
    int getEnumValue(const void *) const;
    void setEnumValue(void *, int) const;
    int getOffset() const { return m_offset; }
    void setOffset(int aiValue) { m_offset = static_cast<unsigned short>(aiValue); }
    hkFlags<FlagValues, unsigned short> &getFlags() { return m_flags; }
    const hkFlags<FlagValues, unsigned short> &getFlags() const { return m_flags; }
    const hkVariant *getAttribute(const char *) const;
    static Type getTypeOf(const char *);
    static Type getSubtypeOf(const char *);
    static const TypeProperties &getClassMemberTypeProperties(Type);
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
