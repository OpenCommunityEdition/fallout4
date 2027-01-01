#pragma once

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkbMessageLog {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbMessageLog(hkFinishLoadedObjectFlag);
    hkbMessageLog();
    ~hkbMessageLog();
    int getNumMessages();
    const char * getMessage(int);
    void addMessage(const char *);
    void clearMessages();
    void setMaxMessages(int);
    static const hkInternalClassMember Members[0];
private:
    hkArray<hkStringPtr, hkContainerHeapAllocator> * m_messages;  // 0x0
    int m_maxMessages;  // 0x8
};
