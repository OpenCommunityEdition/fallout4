#pragma once

class hkBool;

class hkTypeInfo {
public:
    typedef void (*FinishLoadedObjectFunction)(void *, int);
    typedef void (*CleanupLoadedObjectFunction)(void *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTypeInfo(const char *, const char *, void (*)(void *, int), void (*)(void *), const void *, unsigned __int64);
    const char * getTypeName() const;
    const char * getScopedName() const;
    const void * getVtable() const;
    void cleanupLoadedObject(void *) const;
    void finishLoadedObject(void *, int) const;
    void finishLoadedObjectWithoutTracker(void *, int) const;
    hkBool hasFinishFunction() const;
    hkBool hasCleanupFunction() const;
    unsigned __int64 getSize() const;
    hkBool isVirtual() const;
private:
    const char * m_typeName;  // 0x0
    const char * m_scopedName;  // 0x8
    void (*m_finishLoadedObjectFunction)(void *, int);  // 0x10
    void (*m_cleanupLoadedObjectFunction)(void *);  // 0x18
    const void * m_vtable;  // 0x20
    unsigned __int64 m_size;  // 0x28
};
