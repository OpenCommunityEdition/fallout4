#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclassmemberaccessor.h"
#include "havok/common/base/types/hkrefvariant.h"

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
template <class T, class Allocator> class hkArray;
template <class T> class hkRefPtr;

class hkResourceBase : public hkReferencedObject {
public:
    enum Type {
        TYPE_RESOURCE,
        TYPE_CONTAINER,
    };
    virtual Type getType() const = 0;
    virtual const char *getName(hkStringBuf &) const = 0;
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkResourceBase);
    hkResourceBase(hkFinishLoadedObjectFlag f) : hkReferencedObject(f) {}
    hkResourceBase() {}
    static const hkInternalClassMember Members[];
};

class hkResourceHandle : public hkResourceBase {
public:
    struct Link {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Link);
        Link(void *, const hkClassMember *);
        Link() {}
        const char *m_memberName;
        const char *m_externalId;
        hkClassMemberAccessor m_memberAccessor;
    };
    virtual void setName(const char *) = 0;
    virtual void *getObject() const = 0;
    virtual const hkClass *getClass() const = 0;
    virtual void setObject(void *, const hkClass *) = 0;
    virtual void addExternalLink(const char *, const char *) = 0;
    virtual void removeExternalLink(const char *) = 0;
    virtual void getExternalLinks(hkArray<Link, hkContainerHeapAllocator> &) = 0;
    virtual void clearExternalLinks() = 0;
    virtual void tryToResolveLinks(hkResourceMap &);
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkResourceHandle);
    virtual hkResourceBase::Type getType() const { return hkResourceBase::TYPE_RESOURCE; }
    virtual ~hkResourceHandle() {}
protected:
    hkResourceHandle() {}
    hkResourceHandle(hkFinishLoadedObjectFlag f) : hkResourceBase(f) {}
public:
    static const hkInternalClassMember Members[];
};

class hkResourceContainer : public hkResourceBase {
public:
    virtual hkResourceHandle *createResource(const char *, void *, const hkClass *) = 0;
    virtual void destroyResource(hkResourceHandle *) = 0;
    virtual int getNumResources() = 0;
    virtual hkResourceHandle *findResourceByName(const char *, const hkClass *, const hkResourceHandle *) const = 0;
    virtual hkResourceContainer *getParent() = 0;
    virtual hkResourceContainer *createContainer(const char *) = 0;
    virtual void destroyContainer(hkResourceContainer *) = 0;
    virtual int getNumContainers() = 0;
    virtual hkResourceContainer *findContainerByName(const char *, const hkResourceContainer *) const = 0;
    virtual hkResult parentTo(hkResourceContainer *) = 0;
    virtual void tryToResolveLinks(hkResourceMap &);
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkResourceContainer);
    virtual hkResourceBase::Type getType() const { return hkResourceBase::TYPE_RESOURCE; }
    void findAllResourceRecursively(hkArray<hkResourceHandle *, hkContainerHeapAllocator> &);
    void findAllContainersRecursively(hkArray<hkResourceContainer *, hkContainerHeapAllocator> &);
    void getPath(hkStringBuf &);
    virtual ~hkResourceContainer() {}
protected:
    hkResourceContainer(hkFinishLoadedObjectFlag f) : hkResourceBase(f) {}
    hkResourceContainer() {}
public:
    static const hkInternalClassMember Members[];
};

class hkResourceMap {
public:
    virtual void *findObjectByName(const char *, const hkClass **) const = 0;
protected:
    virtual ~hkResourceMap() {}
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkResourceMap);
protected:
    hkResourceMap() {}
};

class hkMemoryResourceHandle : public hkResourceHandle {
public:
    struct ExternalLink {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ExternalLink);
        static const hkClass &staticClass();
        ExternalLink(hkFinishLoadedObjectFlag f) : m_memberName(f), m_externalId(f) {}
        ExternalLink() {}
        static const hkInternalClassMember Members[];
        hkStringPtr m_memberName;
        hkStringPtr m_externalId;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryResourceHandle);
    static const hkClass &staticClass();
    hkMemoryResourceHandle(hkFinishLoadedObjectFlag);
    hkMemoryResourceHandle();
    virtual ~hkMemoryResourceHandle();
    virtual const char *getName(hkStringBuf &) const;
    virtual void setName(const char *);
    virtual void *getObject() const;
    virtual const hkClass *getClass() const;
    virtual void setObject(void *, const hkClass *);
    virtual void addExternalLink(const char *, const char *);
    virtual void removeExternalLink(const char *);
    virtual void getExternalLinks(hkArray<hkResourceHandle::Link, hkContainerHeapAllocator> &);
    virtual void clearExternalLinks();
    static const hkInternalClassMember Members[];
protected:
    hkRefVariant m_variant;
    hkStringPtr m_name;
    hkArray<ExternalLink, hkContainerHeapAllocator> m_references;
};

class hkMemoryResourceContainer : public hkResourceContainer {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryResourceContainer);
    static const hkClass &staticClass();
    hkMemoryResourceContainer(hkFinishLoadedObjectFlag);
    hkMemoryResourceContainer(const char *);
    virtual ~hkMemoryResourceContainer();
    virtual const char *getName(hkStringBuf &) const;
    virtual hkResourceHandle *createResource(const char *, void *, const hkClass *);
    virtual int getNumResources() { return m_resourceHandles.getSize(); }
    virtual hkResourceHandle *findResourceByName(const char *, const hkClass *, const hkResourceHandle *) const;
    virtual void destroyResource(hkResourceHandle *);
    virtual hkResourceContainer *getParent() { return m_parent; }
    virtual hkResourceContainer *createContainer(const char *);
    virtual void destroyContainer(hkResourceContainer *);
    virtual int getNumContainers();
    virtual hkResult parentTo(hkResourceContainer *);
    virtual hkResourceContainer *findContainerByName(const char *, const hkResourceContainer *) const;
    static const hkInternalClassMember Members[];
protected:
    hkStringPtr m_name;
    hkMemoryResourceContainer *m_parent;
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;
};

class hkContainerResourceMap : public hkResourceMap {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkContainerResourceMap);
    hkContainerResourceMap(hkResourceContainer *);
    virtual void *findObjectByName(const char *, const hkClass **) const;
    hkStringMap<hkResourceHandle *, hkContainerHeapAllocator> m_resources;
};
