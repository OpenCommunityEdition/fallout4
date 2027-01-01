#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkbAiControlControlDataBlendable {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbAiControlControlDataBlendable);
    static const hkClass & staticClass();
    hkbAiControlControlDataBlendable(hkFinishLoadedObjectFlag flag) {}
    hkbAiControlControlDataBlendable();
    static const hkInternalClassMember Members[0];
    float m_desiredSpeed;  // 0x0
    float m_maximumSpeed;  // 0x4
};

struct hkbAiControlControlDataNonBlendable {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbAiControlControlDataNonBlendable);
    static const hkClass & staticClass();
    hkbAiControlControlDataNonBlendable(hkFinishLoadedObjectFlag flag) {}
    hkbAiControlControlDataNonBlendable();
    static const hkInternalClassMember Members[0];
    hkBool m_canControl;  // 0x0
    unsigned char m_padding[3];  // 0x1
};

struct hkbAiControlControlData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbAiControlControlData);
    static const hkClass & staticClass();
    hkbAiControlControlData(hkFinishLoadedObjectFlag flag) : m_blendable(flag), m_nonBlendable(flag) {}
    hkbAiControlControlData();
    static const hkInternalClassMember Members[0];
    hkbAiControlControlDataBlendable m_blendable;  // 0x0
    hkbAiControlControlDataNonBlendable m_nonBlendable;  // 0x8
};
