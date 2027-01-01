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
    HK_DECLARE_CLASS_ALLOCATOR(hkbEventPayload);
    static const hkClass & staticClass();
    hkbEventPayload(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
protected:
    hkbEventPayload() {}
public:
    static const hkInternalClassMember Members[0];
};

class hkbRealEventPayload : public hkbEventPayload {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbRealEventPayload);
    static const hkClass & staticClass();
    hkbRealEventPayload(hkFinishLoadedObjectFlag flag) : hkbEventPayload(flag) {}
    hkbRealEventPayload();
    static const hkInternalClassMember Members[0];
    float m_data;  // 0x10
};

class hkbIntEventPayload : public hkbEventPayload {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbIntEventPayload);
    static const hkClass & staticClass();
    hkbIntEventPayload(hkFinishLoadedObjectFlag flag) : hkbEventPayload(flag) {}
    hkbIntEventPayload();
    static const hkInternalClassMember Members[0];
    int m_data;  // 0x10
};

class hkbStringEventPayload : public hkbEventPayload {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbStringEventPayload);
    static const hkClass & staticClass();
    hkbStringEventPayload(hkFinishLoadedObjectFlag flag) : hkbEventPayload(flag), m_data(flag) {}
    hkbStringEventPayload() {}
    virtual const hkClass * getClassType() const;
    static const hkInternalClassMember Members[0];
    hkStringPtr m_data;  // 0x10
};

class hkbNamedEventPayload : public hkbEventPayload {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbNamedEventPayload);
    static const hkClass & staticClass();
    hkbNamedEventPayload(hkFinishLoadedObjectFlag flag) : hkbEventPayload(flag), m_name(flag) {}
    hkbNamedEventPayload();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
};

class hkbNamedRealEventPayload : public hkbNamedEventPayload {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbNamedRealEventPayload);
    static const hkClass & staticClass();
    hkbNamedRealEventPayload(hkFinishLoadedObjectFlag flag) : hkbNamedEventPayload(flag) {}
    hkbNamedRealEventPayload();
    static const hkInternalClassMember Members[0];
    float m_data;  // 0x18
};

class hkbNamedIntEventPayload : public hkbNamedEventPayload {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbNamedIntEventPayload);
    static const hkClass & staticClass();
    hkbNamedIntEventPayload(hkFinishLoadedObjectFlag flag) : hkbNamedEventPayload(flag) {}
    hkbNamedIntEventPayload();
    static const hkInternalClassMember Members[0];
    int m_data;  // 0x18
};

class hkbNamedStringEventPayload : public hkbNamedEventPayload {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbNamedStringEventPayload);
    static const hkClass & staticClass();
    hkbNamedStringEventPayload(hkFinishLoadedObjectFlag flag) : hkbNamedEventPayload(flag), m_data(flag) {}
    hkbNamedStringEventPayload();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_data;  // 0x18
};

class hkbEventPayloadList : public hkbEventPayload {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbEventPayloadList);
    static const hkClass & staticClass();
    hkbEventPayloadList(hkFinishLoadedObjectFlag flag) : hkbEventPayload(flag), m_payloads(flag) {}
    hkbEventPayloadList();
    virtual ~hkbEventPayloadList();
    static const hkInternalClassMember Members[0];
    hkArray<hkbEventPayload *, hkContainerHeapAllocator> m_payloads;  // 0x10
};
