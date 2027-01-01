#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefCountedProperties;
class hkReferencedObject;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkRefCountedProperties {
public:
    struct Entry {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Entry(hkFinishLoadedObjectFlag);
        Entry();
        unsigned short getKey() const;
        void setKey(unsigned short);
        unsigned short getFlags() const;
        void setFlags(unsigned short);
        static const hkInternalClassMember Members[0];
        hkRefPtr<hkReferencedObject> m_object;  // 0x0
        unsigned short m_key;  // 0x8
        unsigned short m_flags;  // 0xa
    };
    enum ReferenceCountHandling {
        REFERENCE_COUNT_INCREMENT,
        REFERENCE_COUNT_IGNORE,
    };
    typedef unsigned short PropertyKey;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkRefCountedProperties(hkFinishLoadedObjectFlag);
    hkRefCountedProperties(const hkRefCountedProperties &);
    hkRefCountedProperties();
    ~hkRefCountedProperties();
    void addProperty(unsigned short propertyKey, hkReferencedObject * propertyObject);
    void removeAllProperties();
    void removeProperty(unsigned short);
    void replaceProperty(unsigned short, hkReferencedObject *);
    hkReferencedObject * accessProperty(unsigned short) const;
    int getNumKeys() const;
    unsigned short getKey(int) const;
protected:
    void addPropertyInternal(unsigned short, hkReferencedObject *, hkRefCountedProperties::ReferenceCountHandling);
public:
    static const hkInternalClassMember Members[0];
protected:
    hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator> m_entries;  // 0x0
};
