#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkRelocationInfo;
class hkStreamWriter;
struct hkResult;

class hkObjectWriter : public hkReferencedObject {
public:
    virtual hkResult writeObject(hkStreamWriter *, const void *, const hkClass &, hkRelocationInfo &) = 0;
    virtual hkResult writeRaw(hkStreamWriter *, const void *, int) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
