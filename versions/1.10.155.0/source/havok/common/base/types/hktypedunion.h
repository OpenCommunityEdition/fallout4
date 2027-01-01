#pragma once
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkClassEnum;
struct hkResult;

class hkTypedUnion {
public:
    struct EnumVariant {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int m_value;  // 0x0
        const hkClassEnum * m_enum;  // 0x8
    };
    union Storage {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        union {
            bool m_bool;  // 0x0
            char m_char;  // 0x0
            signed char m_int8;  // 0x0
            unsigned char m_uint8;  // 0x0
            short m_int16;  // 0x0
            unsigned short m_uint16;  // 0x0
            int m_int32;  // 0x0
            unsigned int m_uint32;  // 0x0
            __int64 m_int64;  // 0x0
            unsigned __int64 m_uint64;  // 0x0
            float m_float;  // 0x0
            float m_float4[4];  // 0x0
            float m_float12[12];  // 0x0
            float m_float16[16];  // 0x0
            hkVariant m_variant;  // 0x0
            hkTypedUnion::EnumVariant m_enumVariant;  // 0x0
            unsigned __int64 m_ulong;  // 0x0
            int m_maxSize[16];  // 0x0
        };
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTypedUnion();
    void setObject(const void *, const hkClass *);
    void setEnum(int, const hkClassEnum *);
    hkResult setSimple(const void *, const hkClassMember::Type);
    hkClassMember::Type getType() const;
    const hkTypedUnion::Storage & getStorage() const;
private:
    hkEnum<hkClassMember::Type, int> m_type;  // 0x0
    hkTypedUnion::Storage m_elem;  // 0x10
};
