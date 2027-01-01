#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbMoveCharacterModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbMoveCharacterModifierInternalState(hkFinishLoadedObjectFlag);
    hkbMoveCharacterModifierInternalState();
    static const hkInternalClassMember Members[0];
    float m_timeSinceLastModify;  // 0x10
};
