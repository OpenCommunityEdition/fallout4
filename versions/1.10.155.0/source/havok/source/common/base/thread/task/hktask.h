#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkStringBuf;

class hkTask : public hkReferencedObject {
public:
    virtual void process() = 0;
    virtual void * getSpuElf();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTask();
};

struct hkTaskType {
};
