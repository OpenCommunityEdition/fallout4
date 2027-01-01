#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpCharacterControllerCinfo : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterControllerCinfo);
    static const hkClass &staticClass();
    hkpCharacterControllerCinfo(hkFinishLoadedObjectFlag);
    hkpCharacterControllerCinfo();
    static const hkInternalClassMember Members[];
};
