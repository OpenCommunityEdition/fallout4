#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbEventPayload;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbEventPayload : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbEventPayload(hkFinishLoadedObjectFlag);
protected:
    hkbEventPayload();
public:
    static const hkInternalClassMember Members[0];
};

class hkbRealEventPayload : public hkbEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbRealEventPayload(hkFinishLoadedObjectFlag);
    hkbRealEventPayload();
    static const hkInternalClassMember Members[0];
    float m_data;  // 0x10
};

class hkbIntEventPayload : public hkbEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbIntEventPayload(hkFinishLoadedObjectFlag);
    hkbIntEventPayload();
    static const hkInternalClassMember Members[0];
    int m_data;  // 0x10
};

class hkbStringEventPayload : public hkbEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbStringEventPayload(hkFinishLoadedObjectFlag);
    hkbStringEventPayload();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_data;  // 0x10
};

class hkbNamedEventPayload : public hkbEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbNamedEventPayload(hkFinishLoadedObjectFlag);
    hkbNamedEventPayload();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
};

class hkbNamedRealEventPayload : public hkbNamedEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbNamedRealEventPayload(hkFinishLoadedObjectFlag);
    hkbNamedRealEventPayload();
    static const hkInternalClassMember Members[0];
    float m_data;  // 0x18
};

class hkbNamedIntEventPayload : public hkbNamedEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbNamedIntEventPayload(hkFinishLoadedObjectFlag);
    hkbNamedIntEventPayload();
    static const hkInternalClassMember Members[0];
    int m_data;  // 0x18
};

class hkbNamedStringEventPayload : public hkbNamedEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbNamedStringEventPayload(hkFinishLoadedObjectFlag);
    hkbNamedStringEventPayload();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_data;  // 0x18
};

class hkbEventPayloadList : public hkbEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbEventPayloadList(hkFinishLoadedObjectFlag);
    hkbEventPayloadList();
    virtual ~hkbEventPayloadList();
    static const hkInternalClassMember Members[0];
    hkArray<hkbEventPayload *, hkContainerHeapAllocator> m_payloads;  // 0x10
};
