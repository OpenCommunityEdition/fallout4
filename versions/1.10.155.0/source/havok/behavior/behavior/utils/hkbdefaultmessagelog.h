#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbMessageLog;
struct hkInternalClassMember;

class hkbDefaultMessageLog {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbDefaultMessageLog);
    static const hkClass & staticClass();
    static void init();
    static void destroy();
    static void addOutputMessage(const char *);
    static void addErrorMessage(const char *);
    static hkbMessageLog * getOutputLog();
    static hkbMessageLog * getErrorLog();
    hkbDefaultMessageLog(hkFinishLoadedObjectFlag flag) {}
    static const hkInternalClassMember Members[0];
private:
    static hkbMessageLog * m_outputLog;
    static hkbMessageLog * m_errorLog;
};
