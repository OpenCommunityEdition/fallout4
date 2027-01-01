#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkReferencedObject;
struct hkSingletonInitNode;

template <class T>
class hkSingleton {
public:
    static T &getInstance() { return *s_instance; }

    // Keeps the reference that the caller has.
    static void replaceInstance(T *t) {
        if (s_instance) {
            s_instance->removeReference();
        }
        s_instance = t;
    }

    static void replaceInstanceAndAddReference(T *t) {
        if (t) {
            t->addReference();
        }
        replaceInstance(t);
    }

    static hkBool isInitialised() { return s_instance != 0; }

protected:
    hkSingleton() {}
    hkSingleton(const hkSingleton<T> &);
    hkSingleton<T> &operator=(const hkSingleton<T> &);

public:
    static T *s_instance;
};

extern struct hkSingletonInitNode *hkSingletonInitList;

struct hkSingletonInitNode {
    typedef hkReferencedObject *(*SingletonCreationFunction)();
    hkSingletonInitNode(const char *name, SingletonCreationFunction createFunc, void **value)
        : m_name(name), m_createFunc(createFunc), m_value(value) {
        m_next = hkSingletonInitList;
        hkSingletonInitList = this;
    }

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
