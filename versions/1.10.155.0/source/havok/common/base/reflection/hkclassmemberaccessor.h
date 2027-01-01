#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkBool;
class hkClass;
class hkClassAccessor;
class hkClassMember;
class hkClassMemberAccessor;
class hkHalf;
class hkStringPtr;
struct hkVariant;

class hkClassMemberAccessor {
public:
    struct SimpleArray {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void * data;  // 0x0
        int size;  // 0x8
    };
    struct HomogeneousArray {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkClass * klass;  // 0x0
        void * data;  // 0x8
        int size;  // 0x10
    };
    struct Vector4 {
        void setCross(const hkClassMemberAccessor::Vector4 &, const hkClassMemberAccessor::Vector4 &);
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        float r[4];  // 0x0
    };
    struct Matrix3 {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkClassMemberAccessor::Vector4 v[3];  // 0x0
    };
    struct Transform {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkClassMemberAccessor::Vector4 r[3];  // 0x0
        hkClassMemberAccessor::Vector4 t;  // 0x30
    };
    typedef void * Pointer;
    typedef char * Cstring;
    typedef hkClassMemberAccessor::Matrix3 Rotation;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkClassMemberAccessor();
    hkClassMemberAccessor(void *, const hkClass &, const char *);
    hkClassMemberAccessor(const hkVariant &, const char *);
    hkClassMemberAccessor(void *, const hkClassMember *);
    hkBool isOk() const;
    const hkClassMember & getClassMember() const;
    void * asRaw() const;
    void * getAddress() const;
    void *& asPointer(int) const;
    char *& asCstring(int) const;
    hkStringPtr & asStringPtr(int) const;
    hkBool & asBool(int) const;
    float & asReal(int) const;
    hkHalf & asHalf(int) const;
    int & asInt32(int) const;
    unsigned int & asUint32(int) const;
    __int64 & asInt64(int) const;
    unsigned __int64 & asUint64(int) const;
    unsigned __int64 & asUlong(int) const;
    short & asInt16(int) const;
    unsigned short & asUint16(int) const;
    signed char & asInt8(int) const;
    unsigned char & asUint8(int) const;
    hkClassMemberAccessor::SimpleArray & asSimpleArray(int) const;
    hkClassMemberAccessor::HomogeneousArray & asHomogeneousArray(int) const;
    hkVariant & asVariant(int) const;
    hkClassMemberAccessor::Vector4 & asVector4(int) const;
    hkClassMemberAccessor::Matrix3 & asMatrix3(int) const;
    hkClassMemberAccessor::Transform & asTransform(int) const;
    hkClassMemberAccessor::Matrix3 & asRotation(int) const;
    hkClassMemberAccessor member(const char *) const;
    hkClassAccessor object() const;
private:
    void connect(void *, const hkClass &, const char *);
    void connect(void *, const hkClassMember *);
    void * m_address;  // 0x0
    const hkClassMember * m_member;  // 0x8
};

class hkClassAccessor {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkClassAccessor(hkVariant &);
    hkClassAccessor(void *, const hkClass *);
    hkClassMemberAccessor member(const hkClassMember *) const;
    hkClassMemberAccessor member(const char *) const;
    const hkClass & getClass() const;
    void * getAddress() const;
private:
    hkVariant m_variant;  // 0x0
};
