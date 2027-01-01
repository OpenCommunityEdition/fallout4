#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefvariant.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRootLevelContainer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkVariant;

class hkRootLevelContainer {
public:
    class NamedVariant {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(NamedVariant);
        static const hkClass &staticClass();
        NamedVariant(hkFinishLoadedObjectFlag);
        NamedVariant(const char *, const hkVariant &);
        NamedVariant(const char *, void *, const hkClass *);
        NamedVariant();
        void set(const char *, const hkVariant &);
        void set(const char *, void *, const hkClass *);
        const char *getTypeName() const;
        const char *getName() const { return m_name; }
        void *getObject() const { return m_variant.val(); }
        const hkClass *getClass() const;
        const hkRefVariant &getRefVariant() const;
        static const hkInternalClassMember Members[];
    private:
        hkStringPtr m_name;
        hkStringPtr m_className;
        hkRefVariant m_variant;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRootLevelContainer);
    static const hkClass &staticClass();
    hkRootLevelContainer(hkFinishLoadedObjectFlag);
    hkRootLevelContainer(const hkRootLevelContainer &);
    hkRootLevelContainer() {}
    ~hkRootLevelContainer();
    void *findObjectByType(const char *, const void *) const;
    void *findObjectByName(const char *, const void *) const;
    static const hkInternalClassMember Members[];
    hkArray<NamedVariant, hkContainerHeapAllocator> m_namedVariants;
};
