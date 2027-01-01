#pragma once
#include "havok/common/base/system/error/hkerror.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

class hkBool;
struct hkContainerHeapAllocator;

class hkDefaultError : public hkError {
protected:
    virtual void showMessage(const char *, int, const char *, const char *, int, hkBool);
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDefaultError(void (*)(const char *, void *), void *);
    virtual void setEnabled(int, hkBool);
    virtual hkBool isEnabled(int);
    virtual void enableAll();
    virtual void setMinimumMessageLevel(hkError::Message);
    virtual hkError::Message getMinimumMessageLevel();
    virtual int message(hkError::Message, int, const char *, const char *, int);
    virtual void sectionBegin(int, const char *);
    virtual void sectionEnd();
    hkPointerMap<int, int, hkContainerHeapAllocator> m_disabledAssertIds;  // 0x10
    hkArray<int, hkContainerHeapAllocator> m_sectionIds;  // 0x20
    void (*m_errorFunction)(const char *, void *);  // 0x30
    void * m_errorObject;  // 0x38
    hkError::Message m_minimumMessageLevel;  // 0x40
};
