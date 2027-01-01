#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclassmemberaccessor.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkClassMember;
class hkFinishLoadedObjectFlag;
class hkMemoryResourceContainer;
class hkMemoryResourceHandle;
class hkResourceContainer;
class hkResourceHandle;
class hkResourceMap;
class hkStringBuf;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;
template <class T> class hkRefPtr;

class hkResourceBase : public hkReferencedObject {
public:
    enum Type {
        TYPE_RESOURCE,
        TYPE_CONTAINER,
    };
    virtual hkResourceBase::Type getType() const = 0;
    virtual const char * getName(hkStringBuf &) const = 0;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkResourceBase(hkFinishLoadedObjectFlag);
    hkResourceBase();
    static const hkInternalClassMember Members[0];
};

class hkResourceHandle : public hkResourceBase {
public:
    struct Link {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Link(void *, const hkClassMember *);
        Link();
        const char * m_memberName;  // 0x0
        const char * m_externalId;  // 0x8
        hkClassMemberAccessor m_memberAccessor;  // 0x10
    };
    virtual void setName(const char *) = 0;
    virtual void * getObject() const = 0;
    virtual const hkClass * getClass() const = 0;
    virtual void setObject(void *, const hkClass *) = 0;
    virtual void addExternalLink(const char *, const char *) = 0;
    virtual void removeExternalLink(const char *) = 0;
    virtual void getExternalLinks(hkArray<hkResourceHandle::Link, hkContainerHeapAllocator> &) = 0;
    virtual void clearExternalLinks() = 0;
    virtual void tryToResolveLinks(hkResourceMap &);
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual hkResourceBase::Type getType() const;
    virtual ~hkResourceHandle();
protected:
    hkResourceHandle();
    hkResourceHandle(hkFinishLoadedObjectFlag);
public:
    static const hkInternalClassMember Members[0];
};

class hkResourceContainer : public hkResourceBase {
public:
    virtual hkResourceHandle * createResource(const char *, void *, const hkClass *) = 0;
    virtual void destroyResource(hkResourceHandle *) = 0;
    virtual int getNumResources() = 0;
    virtual hkResourceHandle * findResourceByName(const char *, const hkClass *, const hkResourceHandle *) const = 0;
    virtual hkResourceContainer * getParent() = 0;
    virtual hkResourceContainer * createContainer(const char *) = 0;
    virtual void destroyContainer(hkResourceContainer *) = 0;
    virtual int getNumContainers() = 0;
    virtual hkResourceContainer * findContainerByName(const char *, const hkResourceContainer *) const = 0;
    virtual hkResult parentTo(hkResourceContainer *) = 0;
    virtual void tryToResolveLinks(hkResourceMap &);
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual hkResourceBase::Type getType() const;
    void findAllResourceRecursively(hkArray<hkResourceHandle *, hkContainerHeapAllocator> &);
    void findAllContainersRecursively(hkArray<hkResourceContainer *, hkContainerHeapAllocator> &);
    void getPath(hkStringBuf &);
    virtual ~hkResourceContainer();
protected:
    hkResourceContainer(hkFinishLoadedObjectFlag);
    hkResourceContainer();
public:
    static const hkInternalClassMember Members[0];
};

class hkResourceMap {
public:
    virtual void * findObjectByName(const char *, const hkClass **) const = 0;
protected:
    virtual ~hkResourceMap();
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
protected:
    hkResourceMap();
};

class hkMemoryResourceHandle : public hkResourceHandle {
public:
    struct ExternalLink {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        ExternalLink(hkFinishLoadedObjectFlag);
        ExternalLink();
        static const hkInternalClassMember Members[0];
        hkStringPtr m_memberName;  // 0x0
        hkStringPtr m_externalId;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMemoryResourceHandle(hkFinishLoadedObjectFlag);
    hkMemoryResourceHandle();
    virtual ~hkMemoryResourceHandle();
    virtual const char * getName(hkStringBuf &) const;
    virtual void setName(const char *);
    virtual void * getObject() const;
    virtual const hkClass * getClass() const;
    virtual void setObject(void *, const hkClass *);
    virtual void addExternalLink(const char *, const char *);
    virtual void removeExternalLink(const char *);
    virtual void getExternalLinks(hkArray<hkResourceHandle::Link, hkContainerHeapAllocator> &);
    virtual void clearExternalLinks();
    static const hkInternalClassMember Members[0];
protected:
    hkRefVariant m_variant;  // 0x10
    hkStringPtr m_name;  // 0x18
    hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator> m_references;  // 0x20
};

class hkMemoryResourceContainer : public hkResourceContainer {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMemoryResourceContainer(hkFinishLoadedObjectFlag);
    hkMemoryResourceContainer(const char *);
    virtual ~hkMemoryResourceContainer();
    virtual const char * getName(hkStringBuf &) const;
    virtual hkResourceHandle * createResource(const char *, void *, const hkClass *);
    virtual int getNumResources();
    virtual hkResourceHandle * findResourceByName(const char *, const hkClass *, const hkResourceHandle *) const;
    virtual void destroyResource(hkResourceHandle *);
    virtual hkResourceContainer * getParent();
    virtual hkResourceContainer * createContainer(const char *);
    virtual void destroyContainer(hkResourceContainer *);
    virtual int getNumContainers();
    virtual hkResult parentTo(hkResourceContainer *);
    virtual hkResourceContainer * findContainerByName(const char *, const hkResourceContainer *) const;
    static const hkInternalClassMember Members[0];
protected:
    hkStringPtr m_name;  // 0x10
    hkMemoryResourceContainer * m_parent;  // 0x18
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_resourceHandles;  // 0x20
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;  // 0x30
};

class hkContainerResourceMap : public hkResourceMap {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkContainerResourceMap(hkResourceContainer *);
    virtual void * findObjectByName(const char *, const hkClass **) const;
    hkStringMap<hkResourceHandle *, hkContainerHeapAllocator> m_resources;  // 0x8
};
