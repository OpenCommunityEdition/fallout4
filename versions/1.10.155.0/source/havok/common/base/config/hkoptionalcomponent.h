#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkOptionalComponent;
class hkOstream;

class hkOptionalComponent {
public:
    typedef void (*OnRequestFunction)();
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkOptionalComponent(const char *, void (*)());
    hkOptionalComponent(const char *, void **, void *);
    static const hkOptionalComponent *getFirstComponent();
    static void writeReport(hkOstream &);
    void request();
    void markUsed();
    const char *getName() const;
    hkBool isUsed() const;
    hkBool wasRequested() const;
    const hkOptionalComponent *getNext() const;
protected:
    hkOptionalComponent *m_next;
    const char *m_name;
    void (*m_onLink)();
    void **m_funcPtr;
    void *m_func;
    hkBool m_isUsed;
    hkBool m_isRequested;
};
