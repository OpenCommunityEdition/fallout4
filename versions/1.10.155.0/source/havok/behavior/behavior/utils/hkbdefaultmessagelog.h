#pragma once

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbMessageLog;
struct hkInternalClassMember;

class hkbDefaultMessageLog {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static void init();
    static void destroy();
    static void addOutputMessage(const char *);
    static void addErrorMessage(const char *);
    static hkbMessageLog * getOutputLog();
    static hkbMessageLog * getErrorLog();
    hkbDefaultMessageLog(hkFinishLoadedObjectFlag);
    static const hkInternalClassMember Members[0];
private:
    static hkbMessageLog * m_outputLog;
    static hkbMessageLog * m_errorLog;
};
