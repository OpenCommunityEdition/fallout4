#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbDetectCloseToGroundModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbDetectCloseToGroundModifierInternalState(hkFinishLoadedObjectFlag);
    hkbDetectCloseToGroundModifierInternalState();
    static const hkInternalClassMember Members[0];
    hkBool m_isCloseToGround;  // 0x10
};
