#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkClassNameRegistry;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassNative;
class hkDataObject;
class hkDataObjectImpl;
class hkTypeInfoRegistry;
class hkVtableClassRegistry;
struct _hkDataObject_MemberHandle;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkDataClass_MemberInfo;
struct hkDataObject_Handle;
template <class T, class U> class hkEnum;

class hkDataWorldNative : public hkDataWorld {
public:
    virtual hkTypeManager::Type * getTypeFromMemberType(hkClassMember::Type, hkClassMember::Type, const hkClass *, int);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDataWorldNative(hkBool);
    virtual ~hkDataWorldNative();
    virtual hkDataObject getContents() const;
    virtual hkDataObjectImpl * newObject(const hkDataClass &, bool) const;
    virtual hkDataClassImpl * newClass(const hkDataClass::Cinfo &);
    virtual hkDataArrayImpl * newArray(hkDataObject &, const _hkDataObject_MemberHandle *, const hkDataClass_MemberInfo &) const;
    virtual hkEnum<hkDataWorld::DataWorldType, int> getType() const;
    virtual void findAllClasses(hkArray<hkDataClassImpl *, hkContainerTempAllocator> &) const;
    virtual hkDataClassImpl * findClass(const char *) const;
    virtual hkDataObject findObject(const hkDataObject_Handle &) const;
    hkDataObjectImpl * wrapObject(void *, const hkClass &) const;
    virtual hkTypeManager & getTypeManager();
    void setContents(void *, const hkClass &);
    void setClassRegistry(const hkClassNameRegistry *);
    void setVtableRegistry(const hkVtableClassRegistry *);
    hkRefPtr<const hkClassNameRegistry> m_reg;  // 0x10
    hkRefPtr<const hkVtableClassRegistry> m_vtable;  // 0x18
    hkRefPtr<const hkTypeInfoRegistry> m_infoReg;  // 0x20
    hkStringMap<hkDataClassNative *, hkContainerHeapAllocator> m_classes;  // 0x28
    hkVariant m_contents;  // 0x40
    hkBool m_accessSerializeIgnored;  // 0x50
    hkTypeManager m_typeManager;  // 0x58
    hkArray<unsigned char, hkContainerHeapAllocator> m_buffer;  // 0x158
};
