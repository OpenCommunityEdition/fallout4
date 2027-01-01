#pragma once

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbEventBase(hkFinishLoadedObjectFlag e);
    hkbEventBase(const hkbEventBase & e);
    hkbEventBase(int, hkbEventPayload *);
    hkbEventBase(int e);
    hkbEventBase();
    int getId() const;
    void setId(int);
    int operator==(const hkbEventBase) const;
    bool isValid() const;
    hkbEventPayload * getPayload() const;
    static const hkInternalClassMember Members[0];
    int m_id;  // 0x0
    hkbEventPayload * m_payload;  // 0x8
};

class hkbEvent : public hkbEventBase {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbEvent(hkFinishLoadedObjectFlag e);
    hkbEvent(const hkbEvent & e);
    hkbEvent(int, hkbEventPayload *, hkbNode *);
    hkbEvent(int, hkbEventPayload *);
    hkbEvent(int e);
    hkbEvent();
    void setPayload(hkbEventPayload * payload);
    hkbNode * getSender() const;
    static const hkInternalClassMember Members[0];
private:
    hkbNode * m_sender;  // 0x10
};

class hkbEventProperty : public hkbEventBase {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbEventProperty(hkFinishLoadedObjectFlag id);
    hkbEventProperty(const hkbEventProperty & id);
    hkbEventProperty(const hkbEventBase & id);
    hkbEventProperty(int, hkbEventPayload *);
    hkbEventProperty(int id);
    hkbEventProperty();
    ~hkbEventProperty();
    void setPayload(hkbEventPayload * payload);
    void operator=(const hkbEventProperty & e);
    static const hkInternalClassMember Members[0];
};
