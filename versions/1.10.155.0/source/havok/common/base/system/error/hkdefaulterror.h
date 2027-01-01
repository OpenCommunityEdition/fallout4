#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/error/hkerror.h"

class hkBool;
struct hkContainerHeapAllocator;

class hkDefaultError : public hkError {
protected:
    virtual void showMessage(const char *, int, const char *, const char *, int, hkBool);
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDefaultError);
    hkDefaultError(void (*)(const char *, void *), void *);
    virtual void setEnabled(int, hkBool);
    virtual hkBool isEnabled(int);
    virtual void enableAll();
    virtual void setMinimumMessageLevel(hkError::Message);
    virtual hkError::Message getMinimumMessageLevel();
    virtual int message(hkError::Message, int, const char *, const char *, int);
    virtual void sectionBegin(int, const char *);
    virtual void sectionEnd();
    hkPointerMap<int, int, hkContainerHeapAllocator> m_disabledAssertIds;
    hkArray<int, hkContainerHeapAllocator> m_sectionIds;
    void (*m_errorFunction)(const char *, void *);
    void *m_errorObject;
    hkError::Message m_minimumMessageLevel;
};
