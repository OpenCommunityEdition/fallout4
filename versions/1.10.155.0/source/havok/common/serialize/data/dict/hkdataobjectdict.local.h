#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkClass;
class hkDataArrayImpl;
class hkDataClassDict;
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkDataWorld;
class hkDataWorldDict;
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

namespace `anonymous-namespace' {

struct InternedString {
    InternedString(const char *);
    InternedString();
    unsigned int operator==(const `anonymous-namespace'::InternedString &) const;
    unsigned int operator!=(const `anonymous-namespace'::InternedString &) const;
    const char * getString() const;
private:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    const char * m_cachedString;  // 0x0
};

class InternedStringRefCounted : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    InternedStringRefCounted(const `anonymous-namespace'::InternedString &);
    InternedStringRefCounted();
    unsigned int operator==(const `anonymous-namespace'::InternedStringRefCounted &) const;
    unsigned int operator!=(const `anonymous-namespace'::InternedStringRefCounted &) const;
    const char * getString() const;
private:
    const char * m_cachedString;  // 0x10
};

struct InternedStringHandle {
    const char * getString() const;
    InternedStringHandle();
    unsigned int operator==(const `anonymous-namespace'::InternedStringHandle &) const;
    unsigned int operator!=(const `anonymous-namespace'::InternedStringHandle &) const;
    void clear();
private:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkRefPtr<InternedStringRefCounted> m_cached;  // 0x0
};

union Union {
    static void clearArray(hkTypeManager::Type *, `anonymous-namespace'::Union *, int, unsigned int);
    void clear(hkTypeManager::Type *, unsigned int);
    union {
        __int64 i;  // 0x0
        void * p;  // 0x0
        float r;  // 0x0
        char * s;  // 0x0
        hkDataObjectImpl * o;  // 0x0
        hkDataArrayImpl * a;  // 0x0
    };
};

}  // namespace `anonymous-namespace'

class hkDataClassDict : public hkDataClassImpl {
public:
    struct MemberInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MemberInfo(const hkDataClassDict::MemberInfo &);
        MemberInfo();
        void operator=(const hkDataClassDict::MemberInfo &);
        void getMemberInfo(const hkDataClassImpl *, hkDataClass_MemberInfo &) const;
        `anonymous-namespace'::InternedString m_name;  // 0x0
        `anonymous-namespace'::Union m_default;  // 0x8
        hkTypeManager::Type * m_type;  // 0x10
        const void * m_valuePtr;  // 0x18
    };
    struct Enum {
        struct Item {
            `anonymous-namespace'::InternedString name;  // 0x0
            int value;  // 0x8
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        `anonymous-namespace'::InternedString m_name;  // 0x0
        hkArrayBase<hkDataClassDict::Enum::Item> m_items;  // 0x8
    };
    hkMemoryAllocator & getAllocator() const;
    `anonymous-namespace'::InternedString intern(const char *) const;
    `anonymous-namespace'::InternedStringHandle internClassNameHandle(const char *) const;
    hkDataClassDict(hkDataWorldDict *, const hkClass &, hkDataClassDict *, int);
    hkDataClassDict(hkDataWorldDict *, const char *, int);
    virtual ~hkDataClassDict();
    virtual hkDataWorldDict * getWorld() const;
    virtual const char * getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl * getParent() const;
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
    static int _findDeclaredMemberByName(`anonymous-namespace'::InternedString, hkArrayBase<hkDataClassDict::MemberInfo> &);
    void addMember(`anonymous-namespace'::InternedString, hkTypeManager::Type *, const void *);
    hkResult removeMember(`anonymous-namespace'::InternedString);
    void showMember(`anonymous-namespace'::InternedString);
    void hideMember(`anonymous-namespace'::InternedString);
    void renameMember(`anonymous-namespace'::InternedString, `anonymous-namespace'::InternedString);
    void setMemberDefault(`anonymous-namespace'::InternedString, const void *);
    const hkDataClassDict::MemberInfo & getMemberInfoByIndex(int) const;
    const hkDataClassDict::MemberInfo * getMemberInfoByName(`anonymous-namespace'::InternedString) const;
    void setParent(hkDataClassDict *);
    void selfDestruct();
    hkDataWorldDict * m_world;  // 0x10
    `anonymous-namespace'::InternedStringHandle m_name;  // 0x18
    int m_version;  // 0x20
    hkRefPtr<hkDataClassDict> m_parent;  // 0x28
    hkArrayBase<hkDataClassDict::Enum *> m_enums;  // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;  // 0x40
    hkArrayBase<hkDataClassDict::MemberInfo> m_hiddenMemberInfo;  // 0x50
};

class hkDataObjectDict : public hkDataObjectImpl {
public:
    struct MemberData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        `anonymous-namespace'::InternedString m_memberName;  // 0x0
        `anonymous-namespace'::Union m_value;  // 0x8
    };
    struct MemberAccess {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MemberAccess(const hkDataClassDict::MemberInfo *, int);
        const hkDataClassDict::MemberInfo * info;  // 0x0
        int index;  // 0x8
    };
    hkMemoryAllocator & getAllocator();
    hkDataWorldDict * getInnerWorld() const;
    hkDataObjectDict(const hkDataClassDict *, bool);
    virtual ~hkDataObjectDict();
    virtual unsigned int createdDuringPatching() const;
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl * getClass() const;
    virtual void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle *> &) const;
    void selfDestruct();
    virtual void destroy();
    void removeMember(`anonymous-namespace'::InternedString, bool);
    void renameMember(`anonymous-namespace'::InternedString, `anonymous-namespace'::InternedString);
    virtual int getMemberIterator() const;
    virtual unsigned int isValid(int) const;
    virtual int getNextMember(int) const;
    virtual const char * getMemberName(int) const;
    virtual const hkDataObject_Value getMemberValue(int) const;
    void clear(int, unsigned int);
    `anonymous-namespace'::InternedString intern(const char *) const;
    hkDataObjectDict::MemberAccess _readAccess(const _hkDataObject_MemberHandle *, hkTypeManager::SubType);
    hkDataObjectDict::MemberAccess _writeAccess(const _hkDataObject_MemberHandle *, hkTypeManager::SubType);
    unsigned int _hasMember(`anonymous-namespace'::InternedString) const;
    virtual unsigned int hasMember(const char *) const;
    virtual unsigned int isSet(const _hkDataObject_MemberHandle *);
    virtual hkDataObject_Value accessByName(const char *);
    virtual hkDataArrayImpl * asArray(const _hkDataObject_MemberHandle *);
    virtual const char * asString(const _hkDataObject_MemberHandle *);
    virtual __int64 asInt(const _hkDataObject_MemberHandle *);
    virtual hkDataObjectImpl * asObject(const _hkDataObject_MemberHandle *);
    virtual const float * asVec(const _hkDataObject_MemberHandle *, int);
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
    hkRefPtr<const hkDataClassDict> m_class;  // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;  // 0x18
    unsigned int m_createdDuringPatching;  // 0x28
};

template <class T>
struct BasicArrayImplementation : public hkDataArrayImpl {
    BasicArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual ~BasicArrayImplementation();
    hkMemoryAllocator & getAllocator() const;
    virtual hkTypeManager::Type * getType() const;
    virtual hkDataWorld * getWorld() const;
    virtual const hkDataClassImpl * getClass() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    hkArrayBase<T> m_data;
    hkDataWorldDict * m_world;
    hkTypeManager::Type * m_type;
};

struct VariableIntArrayImplementation : public hkDataArrayImpl {
    virtual int getIntType();
    VariableIntArrayImplementation(hkDataWorldDict *);
    virtual ~VariableIntArrayImplementation();
    virtual hkTypeManager::Type * getType() const;
    virtual int getUnderlyingIntegerSize() const;
    virtual void clear();
    virtual hkDataWorld * getWorld() const;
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
    virtual const hkDataClassImpl * getClass() const;
protected:
    hkMemoryAllocator & _getAllocator() const;
    hkDataWorldDict * m_world;  // 0x10
    int m_arrayType;  // 0x18
    hkArrayBase<int> m_int32Array;  // 0x20
    hkArrayBase<__int64> m_int64Array;  // 0x30
    hkBool m_assigned;  // 0x40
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
        virtual hkDataArrayImpl * swizzleObjectMember(const char *) const;
        virtual hkTypeManager::Type * getType() const;
        virtual hkDataWorld * getWorld() const;
        virtual hkDataClassImpl * getClass() const;
        virtual void clear();
        virtual void reserve(int);
        virtual void setSize(int);
        virtual int getSize() const;
        virtual void setAll(const int *, int);
        virtual void setAll(const float *, int);
        virtual void setAll(const unsigned char *, int);
        virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
        virtual const float * asVec(int) const;
        virtual void setVec(int, const float *);
        virtual const char * asString(int) const;
        virtual void setString(int, const char *);
        virtual float asReal(int) const;
        virtual void setReal(int, float);
        virtual int asInt(int) const;
        virtual void setInt(int, int);
        virtual __int64 asInt64(int) const;
        virtual void setInt64(int, __int64);
        virtual hkDataObjectImpl * asObject(int) const;
        virtual void setObject(int, hkDataObjectImpl *);
        virtual hkDataArrayImpl * asArray(int) const;
        virtual void setArray(int, hkDataArrayImpl *);
    private:
        ArrayOfTuplesImplementation * m_owner;  // 0x10
        int m_baseIndex;  // 0x18
    };
    ArrayOfTuplesImplementation(hkDataWorldDict *, hkDataArrayImpl *, int);
    virtual ~ArrayOfTuplesImplementation();
    void setImpl(hkDataArrayImpl *);
    virtual hkDataArrayImpl * swizzleObjectMember(const char *) const;
    virtual hkTypeManager::Type * getType() const;
    virtual hkDataWorld * getWorld() const;
    virtual hkDataClassImpl * getClass() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual hkDataArrayImpl * asArray(int) const;
    virtual void setArray(int, hkDataArrayImpl *);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    hkDataWorldDict * m_world;  // 0x10
    hkDataArrayImpl * m_impl;  // 0x18
    int m_tupleCount;  // 0x20
    ArrayOfTuplesImplementation * m_swizzle;  // 0x28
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
    virtual hkTypeManager::Type * getType() const;
    virtual hkDataWorld * getWorld() const;
    virtual int getSize() const;
    virtual const hkDataClassImpl * getClass() const;
    virtual void reserve(int);
    virtual void setSize(int);
    virtual void clear();
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    virtual void setAll(const float *, int);
    hkDataWorldDict * m_world;  // 0x10
    float * m_data;  // 0x18
    int m_size;  // 0x20
};

struct VecArrayImplementation : public hkDataArrayImpl {
    VecArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual ~VecArrayImplementation();
    hkMemoryAllocator & getAllocator() const;
    virtual const float * asVec(int) const;
    virtual void setVec(int, const float *);
    virtual hkTypeManager::Type * getType() const;
    virtual hkDataWorld * getWorld() const;
    virtual const hkDataClassImpl * getClass() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual hkDataArrayImpl * asArray(int) const;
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
    hkArrayBase<float> m_data;  // 0x10
    hkDataWorldDict * m_world;  // 0x20
    hkTypeManager::Type * m_type;  // 0x28
};

struct PointerArrayImplementation : public BasicArrayImplementation<hkDataObjectImpl *> {
    PointerArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual ~PointerArrayImplementation();
    virtual hkDataObjectImpl * asObject(int) const;
    virtual void setObject(int, hkDataObjectImpl *);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
};

struct CstringArrayImplementation : public BasicArrayImplementation<char *> {
    CstringArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *);
    virtual ~CstringArrayImplementation();
    virtual const char * asString(int) const;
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
    virtual hkDataArrayImpl * asArray(int) const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
};

struct StructArrayImplementation : public hkDataArrayImpl {
    struct MemberData {
        `anonymous-namespace'::InternedString m_memberName;  // 0x0
        hkDataArrayImpl * m_values;  // 0x8
    };
    struct Object : public hkDataObjectImpl {
        virtual `anonymous-namespace'::InternedString intern(const char *) const;
        virtual void selfDestruct();
        virtual hkHalf asHalf(const _hkDataObject_MemberHandle *);
        virtual void assign(const _hkDataObject_MemberHandle *, signed char);
        virtual void assign(const _hkDataObject_MemberHandle *, short);
        Object(StructArrayImplementation *, int);
        virtual const hkDataClassImpl * getClass() const;
        virtual hkDataObject_Value accessByName(const char *);
        virtual unsigned int hasMember(const char *) const;
        virtual unsigned int isSet(const _hkDataObject_MemberHandle *);
        virtual hkDataObject_Handle getHandle() const;
        virtual int getMemberIterator() const;
        virtual unsigned int isValid(int) const;
        virtual int getNextMember(int) const;
        virtual const char * getMemberName(int) const;
        virtual const hkDataObject_Value getMemberValue(int) const;
        virtual void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle *> &) const;
        virtual void destroy();
        virtual const float * asVec(const _hkDataObject_MemberHandle *, int);
        virtual const char * asString(const _hkDataObject_MemberHandle *);
        virtual hkDataArrayImpl * asArray(const _hkDataObject_MemberHandle *);
        virtual __int64 asInt(const _hkDataObject_MemberHandle *);
        virtual float asReal(const _hkDataObject_MemberHandle *);
        virtual hkDataObjectImpl * asObject(const _hkDataObject_MemberHandle *);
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
        StructArrayImplementation * m_impl;  // 0x10
        int m_index;  // 0x18
    };
    typedef const _hkDataObject_MemberHandle * MemberHandle;
    hkMemoryAllocator & getAllocator();
    `anonymous-namespace'::InternedString intern(const char *) const;
    int _find(const char *) const;
    int _find(const _hkDataObject_MemberHandle *) const;
    int _find(`anonymous-namespace'::InternedString) const;
    int _addMember(const hkDataClassDict::MemberInfo &, int);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    int addMember(const _hkDataObject_MemberHandle *);
    int _findOrAdd(const _hkDataObject_MemberHandle *);
    void removeMember(`anonymous-namespace'::InternedString);
    void renameMember(`anonymous-namespace'::InternedString, `anonymous-namespace'::InternedString);
    StructArrayImplementation(hkDataWorldDict *, hkTypeManager::Type *, const hkDataClassDict *, int);
    virtual ~StructArrayImplementation();
    virtual const hkDataClassImpl * getClass() const;
    virtual hkDataObjectImpl * asObject(int) const;
    virtual void setObject(int, hkDataObjectImpl *);
    virtual hkTypeManager::Type * getType() const;
    virtual hkDataWorld * getWorld() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual hkDataArrayImpl * swizzleObjectMember(const char *) const;
    hkArrayBase<StructArrayImplementation::MemberData> m_memberData;  // 0x10
    hkRefPtr<const hkDataClassDict> m_class;  // 0x20
    hkTypeManager::Type * m_type;  // 0x28
    int m_size;  // 0x30
    hkDataWorldDict * m_world;  // 0x38
};
