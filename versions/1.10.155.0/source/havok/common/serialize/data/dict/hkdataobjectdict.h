#pragma once
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/common/serialize/util/hkserializemultimap.h"

namespace {
struct InternedString;
struct InternedStringHandle;
class InternedStringRefCounted;
}  // namespace

class hkClass;
class hkDataArrayImpl;
class hkDataClassDict;
class hkDataClassImpl;
class hkDataObject;
class hkDataObjectDict;
class hkDataObjectImpl;
class hkMemoryAllocator;
struct _hkDataObject_MemberHandle;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkDataClass_MemberInfo;
struct hkDataObject_Handle;
template <class ENUM, class STORAGE> class hkEnum;
template <class T, class Allocator> class hkArray;

class hkDataWorldDict : public hkDataWorld {
public:
    class ObjectTracker {
    public:
        typedef hkSerializeMultiMap<hkDataClassDict *, hkDataObjectDict *, hkPointerMap<hkDataClassDict *, int, hkContainerHeapAllocator> > ObjectsFromClassMap;
        typedef hkSerializeMultiMap<hkDataClassDict *, hkDataClassDict *, hkPointerMap<hkDataClassDict *, int, hkContainerHeapAllocator> > DerivedClassFromParentMap;
        typedef hkPointerMap<hkDataArrayImpl *, int, hkContainerHeapAllocator> ArrayMap;
        typedef hkPointerMap<hkDataClassDict *, hkPointerMap<hkDataArrayImpl *, int, hkContainerHeapAllocator> *, hkContainerHeapAllocator> ClassToArraysMap;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ObjectTracker);
        ObjectTracker(hkMemoryAllocator *);
        ~ObjectTracker();
        void trackClass(hkDataClassDict *);
        void untrackClass(hkDataClassDict *);
        hkDataClassDict *findTrackedClass(const char *) const;
        void findTrackedClasses(hkArray<hkDataClassImpl *, hkContainerTempAllocator> &) const;
        void retrackRenamedClass(const char *, const char *);
        void retrackDerivedClass(hkDataClassDict *, hkDataClassDict *);
        void trackStructArray(hkDataArrayImpl *);
        void untrackStructArray(hkDataArrayImpl *);
        void getTrackedStructArrays(hkDataClassDict *, unsigned int, hkArray<hkDataArrayImpl *, hkContainerTempAllocator> &);
        void trackObject(hkDataObjectDict *);
        void untrackObject(hkDataObjectDict *);
        hkDataObjectDict *getTopLevelObject();
        void getTrackedObjects(const char *, unsigned int, unsigned int, hkArray<hkDataObjectImpl *, hkContainerTempAllocator> &) const;
        void retractCastedObject(hkDataObjectDict *, hkDataClassDict *);
        void retractCastedObjects(hkDataClassDict *, hkDataClassDict *);
        InternedString intern(const char *);
        InternedStringHandle internClassNameHandle(const char *);
    private:
        void replaceClassNameInInternHandle(const char *, const char *);
        void removeClassContent(hkDataClassDict *);
        void findTrackedObjectsByBase(const char *, unsigned int, unsigned int, hkArray<hkDataObjectImpl *, hkContainerTempAllocator> &) const;
        hkMemoryAllocator *m_allocator;
        hkStringMap<hkDataClassDict *, hkContainerHeapAllocator> m_classes;
        hkSerializeMultiMap<hkDataClassDict *, hkDataClassDict *, hkPointerMap<hkDataClassDict *, int, hkContainerHeapAllocator> > m_derivedFromParent;
        hkDataObjectDict *m_topLevelObject;
        hkSerializeMultiMap<hkDataClassDict *, hkDataObjectDict *, hkPointerMap<hkDataClassDict *, int, hkContainerHeapAllocator> > m_objectsFromClass;
        hkStringMap<char *, hkContainerHeapAllocator> m_interns;
        hkStringMap<InternedStringRefCounted *, hkContainerHeapAllocator> m_internedClassNames;
        hkPointerMap<hkDataClassDict *, hkPointerMap<hkDataArrayImpl *, int, hkContainerHeapAllocator> *, hkContainerHeapAllocator> m_arraysFromClass;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkDataWorldDict);
    hkDataWorldDict(hkMemoryAllocator *);
    hkDataWorldDict();
    virtual ~hkDataWorldDict();
    virtual hkDataObject getContents() const;
    virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &);
    virtual hkDataArrayImpl *newArray(hkDataObject &, const _hkDataObject_MemberHandle *, const hkDataClass_MemberInfo &) const;
    virtual hkDataObjectImpl *newObject(const hkDataClass &, bool) const;
    virtual hkEnum<hkDataWorld::DataWorldType, int> getType() const;
    virtual void findAllClasses(hkArray<hkDataClassImpl *, hkContainerTempAllocator> &) const;
    virtual hkDataClassImpl *findClass(const char *) const;
    hkDataClassImpl *wrapClass(const hkClass &);
    virtual hkDataClassImpl *copyClassFromWorld(const char *, const hkDataWorld &);
    virtual void renameClass(hkDataClass &, const char *);
    virtual void removeClass(hkDataClass &);
    virtual void setClassVersion(hkDataClass &, int);
    virtual void setClassParent(hkDataClass &, hkDataClass &);
    virtual void addClassMember(hkDataClass &, const char *, hkTypeManager::Type *, const void *);
    virtual void renameClassMember(hkDataClass &, const char *, const char *);
    virtual void removeClassMember(hkDataClass &, const char *);
    virtual void setClassMemberDefault(hkDataClass &, const char *, const void *);
    virtual hkDataObject findObject(const hkDataObject_Handle &) const;
    virtual void castObject(hkDataObject &, const hkDataClass &);
    virtual void findObjectsByBaseClass(const char *, hkArray<hkDataObjectImpl *, hkContainerTempAllocator> &) const;
    virtual void findObjectsByExactClass(const char *, hkArray<hkDataObjectImpl *, hkContainerTempAllocator> &) const;
    virtual hkTypeManager &getTypeManager() { return m_typeManager; }
    ObjectTracker *m_tracker;
    hkMemoryAllocator *m_allocator;
    hkTypeManager m_typeManager;
};
