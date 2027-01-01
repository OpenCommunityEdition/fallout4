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
    HK_DECLARE_CLASS_ALLOCATOR(hkbGeneratorOutputListener);
    static const hkClass & staticClass();
    hkbGeneratorOutputListener(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbGeneratorOutputListener() {}
    static const hkInternalClassMember Members[0];
};
