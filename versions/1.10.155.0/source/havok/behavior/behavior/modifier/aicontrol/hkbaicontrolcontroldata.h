#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkbAiControlControlDataBlendable {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbAiControlControlDataBlendable(hkFinishLoadedObjectFlag);
    hkbAiControlControlDataBlendable();
    static const hkInternalClassMember Members[0];
    float m_desiredSpeed;  // 0x0
    float m_maximumSpeed;  // 0x4
};

struct hkbAiControlControlDataNonBlendable {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbAiControlControlDataNonBlendable(hkFinishLoadedObjectFlag);
    hkbAiControlControlDataNonBlendable();
    static const hkInternalClassMember Members[0];
    hkBool m_canControl;  // 0x0
    unsigned char m_padding[3];  // 0x1
};

struct hkbAiControlControlData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbAiControlControlData(hkFinishLoadedObjectFlag);
    hkbAiControlControlData();
    static const hkInternalClassMember Members[0];
    hkbAiControlControlDataBlendable m_blendable;  // 0x0
    hkbAiControlControlDataNonBlendable m_nonBlendable;  // 0x8
};
