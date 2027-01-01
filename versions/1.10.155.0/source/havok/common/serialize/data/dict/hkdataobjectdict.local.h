#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/serialize/data/dict/hkdataobjectdict.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

class hkBool;
class hkClass;
class hkDataArrayImpl;
class hkDataClassDict;
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkDataWorld;
class hkHalf;
class hkMemoryAllocator;
struct ArrayOfTuplesImplementation;
struct StructArrayImplementation;
struct _hkDataObject_MemberHandle;
struct hkDataClass_MemberInfo;
struct hkDataObject_Handle;
struct hkResult;
struct hkStridedBasicArray;
template <class T> struct BasicArrayImplementation;

namespace  {

struct InternedString {
    InternedString(const char *);
    InternedString();
    unsigned int operator==(const InternedString &) const;
    unsigned int operator!=(const InternedString &) const;
    const char *getString() const;
private:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(InternedString);
    const char *m_cachedString;
};

class InternedStringRefCounted : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(InternedStringRefCounted);
    InternedStringRefCounted(const InternedString &);
    InternedStringRefCounted();
    unsigned int operator==(const InternedStringRefCounted &) const;
    unsigned int operator!=(const InternedStringRefCounted &) const;
    const char *getString() const;
private:
    const char *m_cachedString;
};

struct InternedStringHandle {
    const char *getString() const;
    InternedStringHandle();
    unsigned int operator==(const InternedStringHandle &) const;
    unsigned int operator!=(const InternedStringHandle &) const;
    void clear();
private:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(InternedStringHandle);
    hkRefPtr<InternedStringRefCounted> m_cached;
};

union Union {
    static void clearArray(hkTypeManager::Type *, Union *, int, unsigned int);
    void clear(hkTypeManager::Type *, unsigned int);
    union {
        __int64 i;
        void *p;
        float r;
        char *s;
        hkDataObjectImpl *o;
        hkDataArrayImpl *a;
    };
};

}  // namespace

class hkDataClassDict : public hkDataClassImpl {
public:
    struct MemberInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberInfo);
        MemberInfo(const MemberInfo &);
        MemberInfo();
        void operator=(const MemberInfo &);
        void getMemberInfo(const hkDataClassImpl *, hkDataClass_MemberInfo &) const;
        InternedString m_name;
        Union m_default;
        hkTypeManager::Type *m_type;
        const void *m_valuePtr;
    };
    struct Enum {
        struct Item {
            InternedString name;
            int value;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Enum);
        InternedString m_name;
        hkArrayBase<Enum::Item> m_items;
    };
    hkMemoryAllocator &getAllocator() const;
    InternedString intern(const char *) const;
    InternedStringHandle internClassNameHandle(const char *) const;
    hkDataClassDict(hkDataWorldDict *, const hkClass &, hkDataClassDict *, int);
    hkDataClassDict(hkDataWorldDict *, const char *, int);
    virtual ~hkDataClassDict();
    virtual hkDataWorldDict *getWorld() const;
    virtual const char *getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl *getParent() const;
    virtual hkBool isSuperClass(const hkDataClassImpl *) const;
    virtual int getNumDeclaredMembers() const;
    virtual int getDeclaredMemberIndexByName(const char *) const;
    virtual void getDeclaredMemberInfo(int, hkDataClass_MemberInfo &) const;
    virtual int getNumMembers() const;
    virtual int getMemberIndexByName(const char *) const;
    virtual void getMemberInfo(int, hkDataClass_MemberInfo &) const;
    virtual void getAllMemberInfo(hkArrayBase<hkDataClass_MemberInfo> &) const;
    void _getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle *> &) const;
    void setVersion(int);
    static int _findDeclaredMemberByName(InternedString, hkArrayBase<MemberInfo> &);
    void addMember(InternedString, hkTypeManager::Type *, const void *);
    hkResult removeMember(InternedString);
    void showMember(InternedString);
    void hideMember(InternedString);
    void renameMember(InternedString, InternedString);
    void setMemberDefault(InternedString, const void *);
    const MemberInfo &getMemberInfoByIndex(int) const;
    const MemberInfo *getMemberInfoByName(InternedString) const;
    void setParent(hkDataClassDict *);
    void selfDestruct();
    hkDataWorldDict *m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum *> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;
};

class hkDataObjectDict : public hkDataObjectImpl {
public:
    struct MemberData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberData);
        InternedString m_memberName;
        Union m_value;
    };
    struct MemberAccess {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberAccess);
        MemberAccess(const hkDataClassDict::MemberInfo *, int);
        const hkDataClassDict::MemberInfo *info;
        int index;
    };
    hkMemoryAllocator &getAllocator();
    hkDataWorldDict *getInnerWorld() const;
    hkDataObjectDict(const hkDataClassDict *, bool);
    virtual ~hkDataObjectDict();
    virtual unsigned int createdDuringPatching() const;
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl *getClass() const;
    virtual void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle *> &) const;
    void selfDestruct();
    virtual void destroy();
    void removeMember(InternedString, bool);
    void renameMember(InternedString, InternedString);
    virtual int getMemberIterator() const;
    virtual unsigned int isValid(int) const;
    virtual int getNextMember(int) const;
    virtual const char *getMemberName(int) const;
    virtual const hkDataObject_Value getMemberValue(int) const;
    void clear(int, unsigned int);
    InternedString intern(const char *) const;
    MemberAccess _readAccess(const _hkDataObject_MemberHandle *, hkTypeManager::SubType);
    MemberAccess _writeAccess(const _hkDataObject_MemberHandle *, hkTypeManager::SubType);
    unsigned int _hasMember(InternedString) const;
    virtual unsigned int hasMember(const char *) const;
    virtual unsigned int isSet(const _hkDataObject_MemberHandle *);
    virtual hkDataObject_Value accessByName(const char *);
    virtual hkDataArrayImpl *asArray(const _hkDataObject_MemberHandle *);
    virtual const char *asString(const _hkDataObject_MemberHandle *);
    virtual __int64 asInt(const _hkDataObject_MemberHandle *);
    virtual hkDataObjectImpl *asObject(const _hkDataObject_MemberHandle *);
    virtual const float *asVec(const _hkDataObject_MemberHandle *, int);
    virtual float asReal(const _hkDataObject_MemberHandle *);
    virtual void assign(const _hkDataObject_MemberHandle *, int);
    virtual void assign(const _hkDataObject_MemberHandle *, __int64);
    virtual void assign(const _hkDataObject_MemberHandle *, const float *, int);
    virtual void assign(const _hkDataObject_MemberHandle *, hkHalf);
    virtual void assign(const _hkDataObject_MemberHandle *, float);
    virtual void assign(const _hkDataObject_MemberHandle *, const char *);
    virtual void assign(const _hkDataObject_MemberHandle *, hkDataArrayImpl *);
    virtual void assign(const _hkDataObject_MemberHandle *, hkDataObjectImpl *);
    virtual void assign(const _hkDataObject_MemberHandle *, const hkDataObject_Value &);
    virtual void getMemberInfo(const _hkDataObject_MemberHandle *, hkDataClass_MemberInfo &);
    virtual void destroyMember(const char *);
    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    unsigned int m_createdDuringPatching;
};

template <class T>
struct BasicArrayImplementation : public hkDataArrayImpl {
    BasicArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual ~BasicArrayImplementation();
    hkMemoryAllocator &getAllocator() const;
    virtual hkTypeManager::Type *getType() const;
    virtual hkDataWorld *getWorld() const;
    virtual const hkDataClassImpl *getClass() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    hkArrayBase<T> m_data;
    hkDataWorldDict *m_world;
    hkTypeManager::Type *m_type;
};

struct VariableIntArrayImplementation : public hkDataArrayImpl {
    virtual int getIntType();
    VariableIntArrayImplementation(hkDataWorldDict *);
    virtual ~VariableIntArrayImplementation();
    virtual hkTypeManager::Type *getType() const;
    virtual int getUnderlyingIntegerSize() const;
    virtual void clear();
    virtual hkDataWorld *getWorld() const;
    virtual void reserve(int);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual int asInt(int) const;
    virtual __int64 asInt64(int) const;
    virtual void setHalf(int, hkHalf);
    virtual hkHalf asHalf(int) const;
    virtual void setInt(int, int);
    void _reallocateArray();
    virtual void setInt64(int, __int64);
    virtual void setAll(const unsigned short *, int);
    virtual void setAll(const short *, int);
    virtual void setAll(const unsigned int *, int);
    virtual void setAll(const int *, int);
    virtual void setAll(const unsigned __int64 *, int);
    virtual void setAll(const __int64 *, int);
    virtual const hkDataClassImpl *getClass() const;
protected:
    hkMemoryAllocator &_getAllocator() const;
    hkDataWorldDict *m_world;
    int m_arrayType;
    hkArrayBase<int> m_int32Array;
    hkArrayBase<__int64> m_int64Array;
    hkBool m_assigned;
};

struct ByteArrayImplementation : public BasicArrayImplementation<unsigned char> {
    ByteArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual int asInt(int) const;
    virtual __int64 asInt64(int) const;
    virtual void setInt(int, int);
    virtual void setInt64(int, __int64);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    virtual void setAll(const unsigned char *, int);
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl {
    struct View : public hkDataArrayImpl {
        View(ArrayOfTuplesImplementation *, int);
        virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
        virtual hkTypeManager::Type *getType() const;
        virtual hkDataWorld *getWorld() const;
        virtual hkDataClassImpl *getClass() const;
        virtual void clear();
        virtual void reserve(int);
        virtual void setSize(int);
        virtual int getSize() const;
        virtual void setAll(const int *, int);
        virtual void setAll(const float *, int);
        virtual void setAll(const unsigned char *, int);
        virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
        virtual const float *asVec(int) const;
        virtual void setVec(int, const float *);
        virtual const char *asString(int) const;
        virtual void setString(int, const char *);
        virtual float asReal(int) const;
        virtual void setReal(int, float);
        virtual int asInt(int) const;
        virtual void setInt(int, int);
        virtual __int64 asInt64(int) const;
        virtual void setInt64(int, __int64);
        virtual hkDataObjectImpl *asObject(int) const;
        virtual void setObject(int, hkDataObjectImpl *);
        virtual hkDataArrayImpl *asArray(int) const;
        virtual void setArray(int, hkDataArrayImpl *);
    private:
        ArrayOfTuplesImplementation *m_owner;
        int m_baseIndex;
    };
    ArrayOfTuplesImplementation(hkDataWorldDict *, hkDataArrayImpl *, int);
    virtual ~ArrayOfTuplesImplementation();
    void setImpl(hkDataArrayImpl *);
    virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
    virtual hkTypeManager::Type *getType() const;
    virtual hkDataWorld *getWorld() const;
    virtual hkDataClassImpl *getClass() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual hkDataArrayImpl *asArray(int) const;
    virtual void setArray(int, hkDataArrayImpl *);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    hkDataWorldDict *m_world;
    hkDataArrayImpl *m_impl;
    int m_tupleCount;
    ArrayOfTuplesImplementation *m_swizzle;
};

struct RealArrayImplementation : public BasicArrayImplementation<float> {
    RealArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual float asReal(int) const;
    virtual void setReal(int, float);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    virtual void setAll(const float *, int);
};

struct RealArrayView : public hkDataArrayImpl {
    RealArrayView(hkDataWorldDict *, float *, int);
    virtual float asReal(int) const;
    virtual void setReal(int, float);
    virtual hkTypeManager::Type *getType() const;
    virtual hkDataWorld *getWorld() const;
    virtual int getSize() const;
    virtual const hkDataClassImpl *getClass() const;
    virtual void reserve(int);
    virtual void setSize(int);
    virtual void clear();
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    virtual void setAll(const float *, int);
    hkDataWorldDict *m_world;
    float *m_data;
    int m_size;
};

struct VecArrayImplementation : public hkDataArrayImpl {
    VecArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual ~VecArrayImplementation();
    hkMemoryAllocator &getAllocator() const;
    virtual const float *asVec(int) const;
    virtual void setVec(int, const float *);
    virtual hkTypeManager::Type *getType() const;
    virtual hkDataWorld *getWorld() const;
    virtual const hkDataClassImpl *getClass() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual hkDataArrayImpl *asArray(int) const;
    virtual void setAll(const hkHalf *, int);
    virtual void setAll(const unsigned __int64 *, int);
    virtual void setAll(const __int64 *, int);
    virtual void setAll(const unsigned int *, int);
    virtual void setAll(const int *, int);
    virtual void setAll(const unsigned short *, int);
    virtual void setAll(const short *, int);
    virtual void setAll(const unsigned char *, int);
    virtual void setAll(const signed char *, int);
    virtual void setAll(const char *, int);
    virtual void setAll(const hkBool *, int);
    virtual void setAll(const float *, int);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    int _getNumReal() const;
    hkArrayBase<float> m_data;
    hkDataWorldDict *m_world;
    hkTypeManager::Type *m_type;
};

struct PointerArrayImplementation : public BasicArrayImplementation<hkDataObjectImpl *> {
    PointerArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual ~PointerArrayImplementation();
    virtual hkDataObjectImpl *asObject(int) const;
    virtual void setObject(int, hkDataObjectImpl *);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
};

struct CstringArrayImplementation : public BasicArrayImplementation<char *> {
    CstringArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual ~CstringArrayImplementation();
    virtual const char *asString(int) const;
    virtual void setString(int, const char *);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
};

struct ArrayArrayImplementation : public BasicArrayImplementation<hkDataArrayImpl *> {
    typedef BasicArrayImplementation<hkDataArrayImpl *> Parent;
    ArrayArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual ~ArrayArrayImplementation();
    virtual void clear();
    virtual void setArray(int, hkDataArrayImpl *);
    virtual void setSize(int);
    virtual hkDataArrayImpl *asArray(int) const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
};

struct StructArrayImplementation : public hkDataArrayImpl {
    struct MemberData {
        InternedString m_memberName;
        hkDataArrayImpl *m_values;
    };
    struct Object : public hkDataObjectImpl {
        virtual InternedString intern(const char *) const;
        virtual void selfDestruct();
        virtual hkHalf asHalf(const _hkDataObject_MemberHandle *);
        virtual void assign(const _hkDataObject_MemberHandle *, signed char);
        virtual void assign(const _hkDataObject_MemberHandle *, short);
        Object(StructArrayImplementation *, int);
        virtual const hkDataClassImpl *getClass() const;
        virtual hkDataObject_Value accessByName(const char *);
        virtual unsigned int hasMember(const char *) const;
        virtual unsigned int isSet(const _hkDataObject_MemberHandle *);
        virtual hkDataObject_Handle getHandle() const;
        virtual int getMemberIterator() const;
        virtual unsigned int isValid(int) const;
        virtual int getNextMember(int) const;
        virtual const char *getMemberName(int) const;
        virtual const hkDataObject_Value getMemberValue(int) const;
        virtual void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle *> &) const;
        virtual void destroy();
        virtual const float *asVec(const _hkDataObject_MemberHandle *, int);
        virtual const char *asString(const _hkDataObject_MemberHandle *);
        virtual hkDataArrayImpl *asArray(const _hkDataObject_MemberHandle *);
        virtual __int64 asInt(const _hkDataObject_MemberHandle *);
        virtual float asReal(const _hkDataObject_MemberHandle *);
        virtual hkDataObjectImpl *asObject(const _hkDataObject_MemberHandle *);
        virtual void assign(const _hkDataObject_MemberHandle *, __int64);
        virtual void assign(const _hkDataObject_MemberHandle *, int);
        virtual void assign(const _hkDataObject_MemberHandle *, const float *, int);
        virtual void assign(const _hkDataObject_MemberHandle *, hkHalf);
        virtual void assign(const _hkDataObject_MemberHandle *, float);
        virtual void assign(const _hkDataObject_MemberHandle *, const char *);
        virtual void assign(const _hkDataObject_MemberHandle *, hkDataArrayImpl *);
        virtual void assign(const _hkDataObject_MemberHandle *, hkDataObjectImpl *);
        virtual void assign(const _hkDataObject_MemberHandle *, const hkDataObject_Value &);
        virtual void getMemberInfo(const _hkDataObject_MemberHandle *, hkDataClass_MemberInfo &);
        virtual unsigned int createdDuringPatching() const;
        virtual void destroyMember(const char *);
        StructArrayImplementation *m_impl;
        int m_index;
    };
    typedef const _hkDataObject_MemberHandle *MemberHandle;
    hkMemoryAllocator &getAllocator();
    InternedString intern(const char *) const;
    int _find(const char *) const;
    int _find(const _hkDataObject_MemberHandle *) const;
    int _find(InternedString) const;
    int _addMember(const hkDataClassDict::MemberInfo &, int);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    int addMember(const _hkDataObject_MemberHandle *);
    int _findOrAdd(const _hkDataObject_MemberHandle *);
    void removeMember(InternedString);
    void renameMember(InternedString, InternedString);
    StructArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *, const hkDataClassDict *, int);
    virtual ~StructArrayImplementation();
    virtual const hkDataClassImpl *getClass() const;
    virtual hkDataObjectImpl *asObject(int) const;
    virtual void setObject(int, hkDataObjectImpl *);
    virtual hkTypeManager::Type *getType() const;
    virtual hkDataWorld *getWorld() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
    hkArrayBase<MemberData> m_memberData;
    hkRefPtr<const hkDataClassDict> m_class;
    hkTypeManager::Type *m_type;
    int m_size;
    hkDataWorldDict *m_world;
};
