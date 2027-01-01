#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkbMessageLog {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbMessageLog);
    static const hkClass & staticClass();
    hkbMessageLog(hkFinishLoadedObjectFlag flag) {}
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
