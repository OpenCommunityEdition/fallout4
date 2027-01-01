#pragma once

class hkReferencedObject;
struct hkSingletonInitNode;

struct hkSingletonInitNode {
    typedef hkReferencedObject * (*SingletonCreationFunction)();
    hkSingletonInitNode(const char *, hkReferencedObject * (*)(), void **);
    static void populate(hkSingletonInitNode *, const hkSingletonInitNode *);
    static void depopulate(hkSingletonInitNode *, const hkSingletonInitNode *);
    hkSingletonInitNode * findByName(const char *);
private:
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
public:
    const char * m_name;  // 0x0
    hkReferencedObject * (*m_createFunc)();  // 0x8
    hkSingletonInitNode * m_next;  // 0x10
    void ** m_value;  // 0x18
};
