#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbManualSelectorTransitionEffectInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbManualSelectorTransitionEffectInternalState(hkFinishLoadedObjectFlag);
    hkbManualSelectorTransitionEffectInternalState();
    static const hkInternalClassMember Members[0];
    unsigned char m_currentTransitionEffectIndex;  // 0x10
};
