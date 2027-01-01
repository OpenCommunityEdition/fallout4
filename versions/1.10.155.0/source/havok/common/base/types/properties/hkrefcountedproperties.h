#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefCountedProperties;
class hkReferencedObject;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkRefCountedProperties {
public:
    struct Entry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Entry);
        static const hkClass &staticClass();
        Entry(hkFinishLoadedObjectFlag f) : m_object(f) {}
        Entry() : m_key(0xffff), m_flags(0) {}
        unsigned short getKey() const { return m_key; }
        void setKey(unsigned short key) { m_key = key; }
        unsigned short getFlags() const;
        void setFlags(unsigned short);
        static const hkInternalClassMember Members[];
        hkRefPtr<hkReferencedObject> m_object;
        unsigned short m_key;
        unsigned short m_flags;
    };
    enum ReferenceCountHandling {
        REFERENCE_COUNT_INCREMENT,
        REFERENCE_COUNT_IGNORE,
    };
    typedef unsigned short PropertyKey;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRefCountedProperties);
    static const hkClass &staticClass();
    hkRefCountedProperties(hkFinishLoadedObjectFlag);
    hkRefCountedProperties(const hkRefCountedProperties &);
    hkRefCountedProperties();
    ~hkRefCountedProperties();
    void addProperty(unsigned short propertyKey, hkReferencedObject *propertyObject) {
        addPropertyInternal(propertyKey, propertyObject, REFERENCE_COUNT_INCREMENT);
    }

    void removeAllProperties();
    void removeProperty(unsigned short);
    void replaceProperty(unsigned short, hkReferencedObject *);
    hkReferencedObject *accessProperty(unsigned short) const;
    int getNumKeys() const;
    unsigned short getKey(int) const;
protected:
    void addPropertyInternal(unsigned short, hkReferencedObject *, ReferenceCountHandling);
public:
    static const hkInternalClassMember Members[];
protected:
    hkArray<Entry, hkContainerHeapAllocator> m_entries;
};
