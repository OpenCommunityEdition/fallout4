#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;

class hkTypeInfo {
public:
    typedef void (*FinishLoadedObjectFunction)(void *, int);
    typedef void (*CleanupLoadedObjectFunction)(void *);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTypeInfo);
    hkTypeInfo(const char *, const char *, void (*)(void *, int), void (*)(void *), const void *, unsigned __int64);
    const char *getTypeName() const { return m_typeName; }
    const char *getScopedName() const;
    const void *getVtable() const { return m_vtable; }
    void cleanupLoadedObject(void *) const;
    void finishLoadedObject(void *, int) const;
    void finishLoadedObjectWithoutTracker(void *, int) const;
    hkBool hasFinishFunction() const { return hkBool(m_finishLoadedObjectFunction != 0); }
    hkBool hasCleanupFunction() const { return hkBool(m_cleanupLoadedObjectFunction != 0); }
    unsigned __int64 getSize() const;
    hkBool isVirtual() const;
private:
    const char *m_typeName;
    const char *m_scopedName;
    void (*m_finishLoadedObjectFunction)(void *, int);
    void (*m_cleanupLoadedObjectFunction)(void *);
    const void *m_vtable;
    unsigned __int64 m_size;
};
