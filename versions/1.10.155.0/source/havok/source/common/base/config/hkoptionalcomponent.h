#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkOptionalComponent;
class hkOstream;

class hkOptionalComponent {
public:
    typedef void (*OnRequestFunction)();
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    hkOptionalComponent(const char *, void (*)());
    hkOptionalComponent(const char *, void **, void *);
    static const hkOptionalComponent * getFirstComponent();
    static void writeReport(hkOstream &);
    void request();
    void markUsed();
    const char * getName() const;
    hkBool isUsed() const;
    hkBool wasRequested() const;
    const hkOptionalComponent * getNext() const;
protected:
    hkOptionalComponent * m_next;  // 0x0
    const char * m_name;  // 0x8
    void (*m_onLink)();  // 0x10
    void ** m_funcPtr;  // 0x18
    void * m_func;  // 0x20
    hkBool m_isUsed;  // 0x28
    hkBool m_isRequested;  // 0x29
};
