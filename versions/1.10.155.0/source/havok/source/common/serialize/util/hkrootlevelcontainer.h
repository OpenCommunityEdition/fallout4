#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        NamedVariant(hkFinishLoadedObjectFlag);
        NamedVariant(const char *, const hkVariant &);
        NamedVariant(const char *, void *, const hkClass *);
        NamedVariant();
        void set(const char *, const hkVariant &);
        void set(const char *, void *, const hkClass *);
        const char * getTypeName() const;
        const char * getName() const;
        void * getObject() const;
        const hkClass * getClass() const;
        const hkRefVariant & getRefVariant() const;
        static const hkInternalClassMember Members[0];
    private:
        hkStringPtr m_name;  // 0x0
        hkStringPtr m_className;  // 0x8
        hkRefVariant m_variant;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkRootLevelContainer(hkFinishLoadedObjectFlag);
    hkRootLevelContainer(const hkRootLevelContainer &);
    hkRootLevelContainer();
    ~hkRootLevelContainer();
    void * findObjectByType(const char *, const void *) const;
    void * findObjectByName(const char *, const void *) const;
    static const hkInternalClassMember Members[0];
    hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator> m_namedVariants;  // 0x0
};
