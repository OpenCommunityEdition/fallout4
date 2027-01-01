#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class hkbGeneratorOutputListener : public hkReferencedObject {
public:
    virtual void handleOutput(const hkbNode &, const hkbGeneratorOutput &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbGeneratorOutputListener(hkFinishLoadedObjectFlag);
    hkbGeneratorOutputListener();
    static const hkInternalClassMember Members[0];
};
