#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkBool;
class hkReferencedObject;
struct hkSingletonInitNode;
template <class T> class hkSingleton;

template <class T>
class hkSingleton {
public:
    static T &getInstance();
    static void replaceInstance(T *t);
    static void replaceInstanceAndAddReference(T *);
    static hkBool isInitialised();
protected:
    hkSingleton(const hkSingleton<T> &);
    hkSingleton();
    hkSingleton<T> &operator=(const hkSingleton<T> &);
public:
    static T *s_instance;
};

struct hkSingletonInitNode {
    typedef hkReferencedObject *(*SingletonCreationFunction)();
    hkSingletonInitNode(const char *, hkReferencedObject *(*)(), void **);
    static void populate(hkSingletonInitNode *, const hkSingletonInitNode *);
    static void depopulate(hkSingletonInitNode *, const hkSingletonInitNode *);
    hkSingletonInitNode *findByName(const char *);
private:
    HK_DECLARE_PLACEMENT_ALLOCATOR();
public:
    const char *m_name;
    hkReferencedObject *(*m_createFunc)();
    hkSingletonInitNode *m_next;
    void **m_value;
};
