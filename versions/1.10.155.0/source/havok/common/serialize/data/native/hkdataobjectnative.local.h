#pragma once
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkclassmemberaccessor.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

class hkBool;
class hkClass;
class hkClassMember;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkDataWorld;
class hkDataWorldNative;
class hkHalf;
struct _hkDataObject_MemberHandle;
struct hkDataClass_MemberInfo;
struct hkDataObject_Handle;
struct hkResult;
struct hkStridedBasicArray;
struct hkVariant;
template <class T> class hkArrayBase;

class hkDataClassNative : public hkDataClassImpl {
public:
    hkDataClassNative(const hkClass *, hkDataWorldNative *);
    virtual const hkDataWorld * getWorld() const;
    virtual const char * getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl * getParent() const;
    virtual hkBool isSuperClass(const hkDataClassImpl *) const;
    virtual int getNumDeclaredMembers() const;
    virtual int getDeclaredMemberIndexByName(const char *) const;
    virtual int getNumMembers() const;
    virtual int getMemberIndexByName(const char *) const;
    static void _fillMemberInfo(const hkDataClassImpl *, hkDataWorldNative *, const hkClassMember &, hkDataClass_MemberInfo &);
    void fillMemberInfo(const hkClassMember &, hkDataClass_MemberInfo &) const;
    virtual void getDeclaredMemberInfo(int, hkDataClass_MemberInfo &) const;
    virtual void getMemberInfo(int, hkDataClass_MemberInfo &) const;
    virtual void getAllMemberInfo(hkArrayBase<hkDataClass_MemberInfo> &) const;
    void _getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle *> &) const;
    const hkClass * m_class;  // 0x10
    hkDataWorldNative * m_world;  // 0x18
};

class hkDataArrayNative : public hkDataArrayImpl {
public:
    hkDataArrayNative(hkDataWorldNative *, void *, int, int, hkClassMember::Type, hkClassMember::Type, const hkClass *, int, void *);
    virtual hkTypeManager::Type * getType() const;
    virtual hkDataWorld * getWorld() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual int getUnderlyingIntegerSize() const;
    virtual const hkDataClassImpl * getClass() const;
    virtual const float * asVec(int) const;
    virtual const char * asString(int) const;
    virtual float asReal(int) const;
    virtual int asInt(int) const;
    virtual __int64 asInt64(int) const;
    virtual hkDataObjectImpl * asObject(int) const;
    virtual hkDataArrayImpl * asArray(int) const;
    virtual hkDataArrayImpl * swizzleObjectMember(const char *) const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    void _setAll(hkClassMember::Type, const void *, int);
    virtual void setAll(const hkHalf *, int);
    virtual void setAll(const float *, int);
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
    virtual void setVec(int, const float *);
    virtual void setString(int, const char *);
    virtual void setReal(int, float);
    virtual void setHalf(int, hkHalf);
    virtual void setInt(int, int);
    virtual void setInt64(int, __int64);
    virtual void setArray(int, hkDataArrayImpl *);
    virtual void setObject(int, hkDataObjectImpl *);
    const void * _getElement(int) const;
    void * _getElement(int);
    hkDataWorldNative * m_world;  // 0x10
    void * m_address;  // 0x18
    int m_arraySize;  // 0x20
    int m_elementStride;  // 0x24
    hkClassMember::Type m_nativeType;  // 0x28
    hkClassMember::Type m_nativeSubType;  // 0x2c
    const hkClass * m_class;  // 0x30
    hkTypeManager::Type * m_dataType;  // 0x38
    int m_tupleCount;  // 0x40
    void * m_arrayObject;  // 0x48
};

class hkDataObjectNative : public hkDataObjectImpl {
public:
    hkDataObjectNative(const hkDataObject_Handle &, hkDataWorldNative *);
    hkDataObjectNative(const hkVariant &, hkDataWorldNative *, hkBool);
    virtual ~hkDataObjectNative();
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl * getClass() const;
    virtual hkDataObject_Value accessByName(const char *);
    virtual unsigned int hasMember(const char *) const;
    virtual unsigned int isSet(const _hkDataObject_MemberHandle *);
    virtual int getMemberIterator() const;
    virtual unsigned int isValid(int) const;
    virtual int getNextMember(int) const;
    virtual const char * getMemberName(int) const;
    virtual const hkDataObject_Value getMemberValue(int) const;
    virtual void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle *> &) const;
    virtual void destroy();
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
    virtual unsigned int createdDuringPatching() const;
    virtual void destroyMember(const char *);
    hkClassAccessor m_object;  // 0x10
    hkDataWorldNative * m_world;  // 0x20
    hkBool m_hasOwnedRef;  // 0x28
};
