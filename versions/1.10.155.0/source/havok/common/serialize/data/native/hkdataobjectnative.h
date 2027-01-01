#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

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
template <class ENUM, class STORAGE> class hkEnum;

class hkDataWorldNative : public hkDataWorld {
public:
    virtual hkTypeManager::Type *getTypeFromMemberType(hkClassMember::Type, hkClassMember::Type, const hkClass *, int);
    HK_DECLARE_CLASS_ALLOCATOR(hkDataWorldNative);
    hkDataWorldNative(hkBool);
    virtual ~hkDataWorldNative();
    virtual hkDataObject getContents() const;
    virtual hkDataObjectImpl *newObject(const hkDataClass &, bool) const;
    virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &);
    virtual hkDataArrayImpl *newArray(hkDataObject &, const _hkDataObject_MemberHandle *, const hkDataClass_MemberInfo &) const;
    virtual hkEnum<hkDataWorld::DataWorldType, int> getType() const;
    virtual void findAllClasses(hkArray<hkDataClassImpl *, hkContainerTempAllocator> &) const;
    virtual hkDataClassImpl *findClass(const char *) const;
    virtual hkDataObject findObject(const hkDataObject_Handle &) const;
    hkDataObjectImpl *wrapObject(void *, const hkClass &) const;
    virtual hkTypeManager &getTypeManager() { return m_typeManager; }
    void setContents(void *, const hkClass &);
    void setClassRegistry(const hkClassNameRegistry *);
    void setVtableRegistry(const hkVtableClassRegistry *);
    hkRefPtr<const hkClassNameRegistry> m_reg;
    hkRefPtr<const hkVtableClassRegistry> m_vtable;
    hkRefPtr<const hkTypeInfoRegistry> m_infoReg;
    hkStringMap<hkDataClassNative *, hkContainerHeapAllocator> m_classes;
    hkVariant m_contents;
    hkBool m_accessSerializeIgnored;
    hkTypeManager m_typeManager;
    hkArray<unsigned char, hkContainerHeapAllocator> m_buffer;
};
