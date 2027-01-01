#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkClassEnum;
struct hkResult;

class hkTypedUnion {
public:
    struct EnumVariant {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(EnumVariant);
        int m_value;
        const hkClassEnum *m_enum;
    };
    union __declspec(align(16)) Storage {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Storage);
        union {
            bool m_bool;
            char m_char;
            signed char m_int8;
            unsigned char m_uint8;
            short m_int16;
            unsigned short m_uint16;
            int m_int32;
            unsigned int m_uint32;
            __int64 m_int64;
            unsigned __int64 m_uint64;
            float m_float;
            float m_float4[4];
            float m_float12[12];
            float m_float16[16];
            hkVariant m_variant;
            EnumVariant m_enumVariant;
            unsigned __int64 m_ulong;
            int m_maxSize[16];
        };
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTypedUnion);
    hkTypedUnion();
    void setObject(const void *, const hkClass *);
    void setEnum(int aiValue, const hkClassEnum *apClassEnum) {
        m_type = hkClassMember::TYPE_ENUM;
        m_elem.m_int32 = aiValue;
        m_elem.m_variant.m_class = reinterpret_cast<const hkClass *>(apClassEnum);
    }
    hkResult setSimple(const void *, const hkClassMember::Type);
    hkClassMember::Type getType() const;
    const Storage &getStorage() const;
private:
    hkEnum<hkClassMember::Type, int> m_type;
    Storage m_elem;
};
