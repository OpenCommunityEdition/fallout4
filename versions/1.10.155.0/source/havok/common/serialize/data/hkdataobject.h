#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

class hkBool;
class hkDataArray;
class hkDataArrayImpl;
class hkDataArray_Value;
class hkDataClass;
class hkDataClassImpl;
class hkDataObject;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkDataWorld;
class hkHalf;
class hkMatrix3f;
class hkMatrix4f;
class hkQsTransformf;
class hkQuaternionf;
class hkRotationf;
class hkTransformf;
class hkVector4f;
struct _hkDataObject_MemberHandle;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkDataClass_MemberInfo;
struct hkDataObject_Handle;
struct hkResult;
struct hkStridedBasicArray;
template <class ENUM, class STORAGE> class hkEnum;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

class hkDataObject_Value {
public:
    typedef const _hkDataObject_MemberHandle *MemberHandle;
    typedef hkTypeManager::Type *Type;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataObject_Value);
    void operator=(const hkTransformf &);
    void operator=(const hkMatrix4f &);
    void operator=(const hkQsTransformf &);
    void operator=(const hkRotationf &);
    void operator=(const hkMatrix3f &);
    void operator=(const hkQuaternionf &);
    void operator=(const hkVector4f &);
    void operator=(const hkDataObjectImpl *);
    void operator=(const hkDataObject &);
    void operator=(const hkDataArray &);
    void operator=(const char *);
    void operator=(hkHalf);
    void operator=(bool);
    void operator=(float);
    void operator=(__int64);
    void operator=(int);
    void operator=(const hkDataObject_Value &);
    void setNull();
    int asInt() const;
    __int64 asInt64() const;
    float asReal() const;
    const char *asString() const;
    hkDataArray asArray() const;
    hkDataObject asObject() const;
    const float *asVec(int) const;
    unsigned int isSet() const;
    unsigned int isValid() const { return m_impl != 0; }
    hkTypeManager::Type *getType() const;
    void getMemberInfo(hkDataClass_MemberInfo &) const;
    void setVec(const float *, int);
    const hkVector4f &asVector4() const;
    const hkQuaternionf &asQuaternion() const;
    const hkMatrix3f &asMatrix3() const;
    const hkRotationf &asRotation() const;
    const hkQsTransformf &asQsTransform() const;
    const hkMatrix4f &asMatrix4() const;
    const hkTransformf &asTransform() const;
    hkDataObject_Value(hkDataObjectImpl *, const _hkDataObject_MemberHandle *);
    hkDataObjectImpl *m_impl;
    const _hkDataObject_MemberHandle *m_handle;
};

class hkDataObject {
public:
    typedef hkTypeManager::Type *Type;
    typedef const _hkDataObject_MemberHandle *MemberHandle;
    typedef int Iterator;
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Handle Handle;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataObject);
    hkDataObject(const hkDataObject &);
    hkDataObject(hkDataObjectImpl *);
    hkDataObject();
    void operator=(const hkDataObject &);
    bool operator==(const hkDataObject &);
    bool operator!=(const hkDataObject &);
    ~hkDataObject();
    const hkDataObject_Value operator[](const char *) const;
    hkDataObject_Value operator[](const char *);
    hkDataObject_Handle getHandle() const;
    const hkDataObjectImpl *getImplementation() const;
    hkDataObjectImpl *getImplementation();
    const hkDataClass getClass() const;
    unsigned int isNull() const { return m_impl == 0; }
    int getMemberIterator() const;
    unsigned int isValid(int) const;
    int getNextMember(int) const;
    const hkDataObject_Value getMemberValue(int) const;
    const char *getMemberName(int) const;
    unsigned int hasMember(const char *) const;
    void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle *> &) const;
    void destroy();
    void destroyMember(const char *);
private:
    hkDataObjectImpl *m_impl;
};

class hkDataArray_Value {
public:
    typedef hkTypeManager::Type *Type;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataArray_Value);
    void operator=(const hkTransformf &);
    void operator=(const hkMatrix4f &);
    void operator=(const hkQsTransformf &);
    void operator=(const hkRotationf &);
    void operator=(const hkMatrix3f &);
    void operator=(const hkQuaternionf &);
    void operator=(const hkVector4f &);
    void operator=(const char *);
    void operator=(const hkDataObject &);
    void operator=(const hkDataArray &);
    void operator=(hkHalf);
    void operator=(float);
    void operator=(__int64);
    void operator=(int);
    void operator=(const hkDataArray_Value &);
    void operator=(const hkDataObject_Value &);
    void setNull();
    int asInt() const;
    __int64 asInt64() const;
    float asReal() const;
    hkDataObject asObject() const;
    hkDataArray asArray() const;
    const char *asString() const;
    const float *asVec(int) const;
    void clear();
    hkTypeManager::Type *getType() const;
    void setVec(const float *, int);
    const hkVector4f &asVector4() const;
    const hkQuaternionf &asQuaternion() const;
    const hkMatrix3f &asMatrix3() const;
    const hkRotationf &asRotation() const;
    const hkQsTransformf &asQsTransform() const;
    const hkMatrix4f &asMatrix4() const;
    const hkTransformf &asTransform() const;
private:
    hkDataArray_Value(hkDataArrayImpl *, int);
    hkDataArrayImpl *m_impl;
    int m_index;
};

class hkDataArray {
public:
    typedef hkTypeManager::Type *Type;
    typedef hkDataArray_Value Value;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataArray);
    hkDataArray(const hkDataArray &);
    hkDataArray(hkDataArrayImpl *);
    void operator=(const hkDataArray &);
    ~hkDataArray();
    hkResult asStridedBasicArray(hkStridedBasicArray &) const;
    void clear();
    int getSize() const;
    void reserve(int);
    void setSize(int);
    int getUnderlyingIntegerSize() const;
    const hkDataArray_Value operator[](int) const;
    hkDataArray_Value operator[](int);
    hkTypeManager::Type *getType() const;
    hkDataClass getClass() const;
    hkDataArray swizzleObjectMember(const char *) const;
    void setAll(const hkHalf *, int);
    void setAll(const float *, int);
    void setAll(const unsigned __int64 *, int);
    void setAll(const __int64 *, int);
    void setAll(const unsigned int *, int);
    void setAll(const int *, int);
    void setAll(const unsigned short *, int);
    void setAll(const short *, int);
    void setAll(const unsigned char *, int);
    void setAll(const signed char *, int);
    void setAll(const char *, int);
    void setAll(const hkBool *, int);
    hkDataWorld *getWorld() const;
    const hkDataArrayImpl *getImplementation() const;
    hkDataArrayImpl *getImplementation();
private:
    hkDataArrayImpl *m_impl;
};

class hkDataClass {
public:
    struct Cinfo {
        struct Member {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Member);
            void set(const char *, hkTypeManager::Type *);
            const char *name;
            hkTypeManager::Type *type;
            const void *valuePtr;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Cinfo);
        const char *name;
        int version;
        const char *parent;
        hkArray<Cinfo::Member, hkContainerHeapAllocator> members;
    };
    typedef hkDataClass_MemberInfo MemberInfo;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataClass);
    hkDataClass(hkDataClassImpl *);
    ~hkDataClass();
    unsigned int isNull() const { return m_impl == 0; }
    const char *getName() const;
    int getVersion() const;
    hkDataClass getParent() const;
    const hkDataWorld *getWorld() const;
    hkBool isSuperClass(const hkDataClass &) const;
    int getNumDeclaredMembers() const;
    void getDeclaredMemberInfo(int, hkDataClass_MemberInfo &) const;
    int getDeclaredMemberIndexByName(const char *) const;
    void getAllDeclaredMemberInfo(hkArrayBase<hkDataClass_MemberInfo> &) const;
    int getNumMembers() const;
    void getMemberInfo(int, hkDataClass_MemberInfo &) const;
    int getMemberIndexByName(const char *) const;
    void getAllMemberInfo(hkArrayBase<hkDataClass_MemberInfo> &) const;
    hkDataClassImpl *getImplementation();
    const hkDataClassImpl *getImplementation() const;
    void getCinfo(Cinfo &) const;
private:
    hkDataClassImpl *m_impl;
};

class hkDataWorld : public hkReferencedObject {
public:
    enum DataWorldType {
        TYPE_NATIVE,
        TYPE_DICTIONARY,
    };
    virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &) = 0;
    virtual hkDataObjectImpl *newObject(const hkDataClass &, bool) const = 0;
    virtual hkDataArrayImpl *newArray(hkDataObject &, const _hkDataObject_MemberHandle *, const hkDataClass_MemberInfo &) const = 0;
    virtual hkEnum<DataWorldType, int> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void findAllClasses(hkArray<hkDataClassImpl *, hkContainerTempAllocator> &) const = 0;
    virtual hkDataClassImpl *findClass(const char *) const = 0;
    virtual hkDataObject findObject(const hkDataObject_Handle &) const = 0;
    virtual hkTypeManager &getTypeManager() = 0;
    virtual void renameClass(hkDataClass &, const char *);
    virtual void removeClass(hkDataClass &);
    virtual void setClassVersion(hkDataClass &, int);
    virtual void setClassParent(hkDataClass &, hkDataClass &);
    virtual void addClassMember(hkDataClass &, const char *, hkTypeManager::Type *, const void *);
    virtual void setClassMemberDefault(hkDataClass &, const char *, const void *);
    virtual void renameClassMember(hkDataClass &, const char *, const char *);
    virtual void removeClassMember(hkDataClass &, const char *);
    virtual void findObjectsByBaseClass(const char *, hkArray<hkDataObjectImpl *, hkContainerTempAllocator> &) const;
    virtual void findObjectsByExactClass(const char *, hkArray<hkDataObjectImpl *, hkContainerTempAllocator> &) const;
    virtual void castObject(hkDataObject &, const hkDataClass &);
    virtual hkDataClassImpl *copyClassFromWorld(const char *, const hkDataWorld &);
    HK_DECLARE_CLASS_ALLOCATOR(hkDataWorld);
    void addClassMemberTypeExpression(hkDataClass &, const char *, const char *, const char *, const void *);
};
