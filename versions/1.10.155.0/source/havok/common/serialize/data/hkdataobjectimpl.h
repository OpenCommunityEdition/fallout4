#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkDataWorld;
struct _hkDataObject_MemberHandle;
struct hkDataClass_MemberInfo;
struct hkDataObject_Handle;
struct hkResult;
struct hkStridedBasicArray;
template <class T> class hkArrayBase;

// Counts the references from the handles outside (hkDataObject and the like) on their own as well.
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataRefCounted);
    hkDataRefCounted() : m_memSizeAndExternalCount(0xffff0000), m_count(0) {}
    void addReference() const { ++m_count; }

    void removeReference() const {
        if (--m_count == 0) {
            delete this;
        }
    }

    int getReferenceCount() const { return m_count; }

    void addExternalReference() const {
        ++externalCount();
        ++m_count;
    }

    void removeExternalReference() const {
        --externalCount();
        if (--m_count == 0) {
            delete this;
        }
    }

    int getExternalReferenceCount() const { return externalCount(); }
    // the count is in the lower half
    mutable unsigned int m_memSizeAndExternalCount;
    mutable int m_count;
private:
    __forceinline unsigned short &externalCount() const { return reinterpret_cast<unsigned short &>(m_memSizeAndExternalCount); }
};

class hkDataArrayImpl : public hkDataRefCounted {
public:
    typedef hkTypeManager::Type *Type;
    virtual hkTypeManager::Type *getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int) = 0;
    virtual void setSize(int) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl *getClass() const = 0;
    virtual hkDataWorld *getWorld() const = 0;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &) = 0;
    virtual int getUnderlyingIntegerSize() const { return 0; }
    virtual hkDataArrayImpl *swizzleObjectMember(const char *) const { return 0; }
    virtual const float *asVec(int) const { return 0; }
    virtual void setVec(int, const float *) {}
    virtual const char *asString(int) const { return 0; }
    virtual void setString(int, const char *) {}
    virtual float asReal(int) const { return 0.0f; }
    virtual void setReal(int, float) {}
    virtual int asInt(int) const { return 0; }
    virtual void setInt(int, int) {}
    virtual __int64 asInt64(int) const { return 0; }
    virtual void setInt64(int, __int64) {}
    virtual hkDataObjectImpl *asObject(int) const { return 0; }
    virtual void setObject(int, hkDataObjectImpl *) {}
    virtual hkDataArrayImpl *asArray(int) const { return 0; }
    virtual void setArray(int, hkDataArrayImpl *) {}
    virtual hkHalf asHalf(int) const {
        hkHalf h;
        return h;
    }

    virtual void setHalf(int, hkHalf) {}
    virtual void setAll(const hkBool *, int) {}
    virtual void setAll(const char *, int) {}
    virtual void setAll(const signed char *, int) {}
    virtual void setAll(const unsigned char *, int) {}
    virtual void setAll(const short *, int) {}
    virtual void setAll(const unsigned short *, int) {}
    virtual void setAll(const int *, int) {}
    virtual void setAll(const unsigned int *, int) {}
    virtual void setAll(const __int64 *, int) {}
    virtual void setAll(const unsigned __int64 *, int) {}
    virtual void setAll(const float *, int) {}
    virtual void setAll(const hkHalf *, int) {}
    void set(int, const hkDataObject_Value &);
};

class hkDataClassImpl : public hkDataRefCounted {
public:
    typedef hkDataClass_MemberInfo MemberInfo;
    virtual const hkDataWorld *getWorld() const = 0;
    virtual const char *getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl *getParent() const = 0;
    virtual hkBool isSuperClass(const hkDataClassImpl *) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int, hkDataClass_MemberInfo &) const = 0;
    virtual int getDeclaredMemberIndexByName(const char *) const = 0;
    virtual int getNumMembers() const = 0;
    virtual void getMemberInfo(int, hkDataClass_MemberInfo &) const = 0;
    virtual int getMemberIndexByName(const char *) const = 0;
    virtual void getAllMemberInfo(hkArrayBase<hkDataClass_MemberInfo> &) const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    typedef int Iterator;
    typedef const _hkDataObject_MemberHandle *MemberHandle;
    typedef hkDataObject_Handle Handle;
    typedef hkDataObject_Value Value;
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl *getClass() const = 0;
    virtual hkDataObject_Value accessByName(const char *) = 0;
    virtual unsigned int hasMember(const char *) const = 0;
    virtual int getMemberIterator() const = 0;
    virtual unsigned int isValid(int) const = 0;
    virtual int getNextMember(int) const = 0;
    virtual const char *getMemberName(int) const = 0;
    virtual const hkDataObject_Value getMemberValue(int) const = 0;
    virtual hkDataArrayImpl *asArray(const _hkDataObject_MemberHandle *) = 0;
    virtual const char *asString(const _hkDataObject_MemberHandle *) = 0;
    virtual __int64 asInt(const _hkDataObject_MemberHandle *) = 0;
    virtual hkDataObjectImpl *asObject(const _hkDataObject_MemberHandle *) = 0;
    virtual const float *asVec(const _hkDataObject_MemberHandle *, int) = 0;
    virtual float asReal(const _hkDataObject_MemberHandle *) = 0;
    virtual void assign(const _hkDataObject_MemberHandle *, const hkDataObject_Value &) = 0;
    virtual void assign(const _hkDataObject_MemberHandle *, hkDataObjectImpl *) = 0;
    virtual void assign(const _hkDataObject_MemberHandle *, hkDataArrayImpl *) = 0;
    virtual void assign(const _hkDataObject_MemberHandle *, const char *) = 0;
    virtual void assign(const _hkDataObject_MemberHandle *, float) = 0;
    virtual void assign(const _hkDataObject_MemberHandle *, hkHalf) = 0;
    virtual void assign(const _hkDataObject_MemberHandle *, const float *, int) = 0;
    virtual void assign(const _hkDataObject_MemberHandle *, int) = 0;
    virtual void assign(const _hkDataObject_MemberHandle *, __int64) = 0;
    virtual void getMemberInfo(const _hkDataObject_MemberHandle *, hkDataClass_MemberInfo &) = 0;
    virtual unsigned int isSet(const _hkDataObject_MemberHandle *) = 0;
    virtual unsigned int createdDuringPatching() const = 0;
    virtual void destroy() = 0;
    virtual void destroyMember(const char *) = 0;
    virtual void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle *> &) const = 0;
    static void assignValueImpl(hkDataObjectImpl *, const _hkDataObject_MemberHandle *, const hkDataObject_Value &);
};
