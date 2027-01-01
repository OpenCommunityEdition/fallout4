#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbPoseMatchingGeneratorInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbPoseMatchingGeneratorInternalState(hkFinishLoadedObjectFlag);
    hkbPoseMatchingGeneratorInternalState();
    static const hkInternalClassMember Members[0];
    int m_currentMatch;  // 0x10
    int m_bestMatch;  // 0x14
    float m_timeSinceBetterMatch;  // 0x18
    float m_error;  // 0x1c
    hkBool m_resetCurrentMatchLocalTime;  // 0x20
};
