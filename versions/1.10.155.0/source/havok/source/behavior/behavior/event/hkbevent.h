#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbEvent;
class hkbEventBase;
class hkbEventPayload;
class hkbEventProperty;
class hkbNode;
struct hkInternalClassMember;

class hkbEventBase {
public:
    enum SystemEventIds {
        EVENT_ID_NULL = -1,
    };
    typedef int Id;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbEventBase);
    static const hkClass & staticClass();
    hkbEventBase(hkFinishLoadedObjectFlag flag) {}
    hkbEventBase(const hkbEventBase & e) : m_id(e.m_id), m_payload(e.m_payload) {}
    hkbEventBase(int id, hkbEventPayload *payload) : m_id(id), m_payload(payload) {}
    hkbEventBase(int id) : m_id(id), m_payload(0) {}
    hkbEventBase() : m_id(-1), m_payload(0) {}
    int getId() const;
    void setId(int id);
    int operator==(const hkbEventBase e) const;
    bool isValid() const;
    hkbEventPayload * getPayload() const;
    static const hkInternalClassMember Members[0];
    int m_id;  // 0x0
    hkbEventPayload * m_payload;  // 0x8
};

class hkbEvent : public hkbEventBase {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbEvent);
    static const hkClass & staticClass();
    hkbEvent(hkFinishLoadedObjectFlag flag) : hkbEventBase(flag) {}
    hkbEvent(const hkbEvent & e) : hkbEventBase(e), m_sender(e.m_sender) {}
    hkbEvent(int id, hkbEventPayload *payload, hkbNode *sender) : hkbEventBase(id, payload), m_sender(sender) {}
    hkbEvent(int id, hkbEventPayload *payload) : hkbEventBase(id, payload), m_sender(0) {}
    hkbEvent(int id) : hkbEventBase(id), m_sender(0) {}
    hkbEvent() : m_sender(0) {}
    void setPayload(hkbEventPayload * payload);
    hkbNode * getSender() const;
    static const hkInternalClassMember Members[0];
private:
    hkbNode * m_sender;  // 0x10
};

class hkbEventProperty : public hkbEventBase {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbEventProperty);
    static const hkClass & staticClass();
    hkbEventProperty(hkFinishLoadedObjectFlag flag) : hkbEventBase(flag) {}
    hkbEventProperty(const hkbEventProperty & id);
    hkbEventProperty(const hkbEventBase & id);
    hkbEventProperty(int id, hkbEventPayload * payload);
    hkbEventProperty(int id) : hkbEventBase(id) {}
    hkbEventProperty() {}
    ~hkbEventProperty();
    void setPayload(hkbEventPayload * payload);
    void operator=(const hkbEventProperty & e);
    static const hkInternalClassMember Members[0];
};

#include "havok/source/behavior/behavior/event/hkbevent.inl"
