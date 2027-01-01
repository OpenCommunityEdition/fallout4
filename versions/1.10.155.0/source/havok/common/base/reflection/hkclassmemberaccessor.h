#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SimpleArray);
        void *data;
        int size;
    };
    struct HomogeneousArray {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HomogeneousArray);
        hkClass *klass;
        void *data;
        int size;
    };
    struct Vector4 {
        void setCross(const Vector4 &, const Vector4 &);
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vector4);
        float r[4];
    };
    struct Matrix3 {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Matrix3);
        Vector4 v[3];
    };
    struct Transform {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Transform);
        Vector4 r[3];
        Vector4 t;
    };
    typedef void *Pointer;
    typedef char *Cstring;
    typedef Matrix3 Rotation;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClassMemberAccessor);
    hkClassMemberAccessor() {}
    hkClassMemberAccessor(void *, const hkClass &, const char *);
    hkClassMemberAccessor(const hkVariant &, const char *);
    hkClassMemberAccessor(void *, const hkClassMember *);
    hkBool isOk() const;
    const hkClassMember &getClassMember() const;
    void *asRaw() const;
    void *getAddress() const;
    void *&asPointer(int) const;
    char *&asCstring(int) const;
    hkStringPtr &asStringPtr(int) const;
    hkBool &asBool(int) const;
    float &asReal(int) const;
    hkHalf &asHalf(int) const;
    int &asInt32(int) const;
    unsigned int &asUint32(int) const;
    __int64 &asInt64(int) const;
    unsigned __int64 &asUint64(int) const;
    unsigned __int64 &asUlong(int) const;
    short &asInt16(int) const;
    unsigned short &asUint16(int) const;
    signed char &asInt8(int) const;
    unsigned char &asUint8(int) const;
    SimpleArray &asSimpleArray(int) const;
    HomogeneousArray &asHomogeneousArray(int) const;
    hkVariant &asVariant(int) const;
    Vector4 &asVector4(int) const;
    Matrix3 &asMatrix3(int) const;
    Transform &asTransform(int) const;
    Matrix3 &asRotation(int) const;
    hkClassMemberAccessor member(const char *) const;
    hkClassAccessor object() const;
private:
    void connect(void *, const hkClass &, const char *);
    void connect(void *, const hkClassMember *);
    void *m_address;
    const hkClassMember *m_member;
};

class hkClassAccessor {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClassAccessor);
    hkClassAccessor(hkVariant &);
    hkClassAccessor(void *, const hkClass *);
    hkClassMemberAccessor member(const hkClassMember *apClassMember) const {
        return hkClassMemberAccessor(m_variant.m_object, apClassMember);
    }
    hkClassMemberAccessor member(const char *apString) const { return hkClassMemberAccessor(m_variant, apString); }
    const hkClass &getClass() const { return *m_variant.m_class; }
    void *getAddress() const { return m_variant.m_object; }
private:
    hkVariant m_variant;
};
