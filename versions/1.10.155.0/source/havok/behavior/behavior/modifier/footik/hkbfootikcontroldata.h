#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/behavior/behavior/modifier/footik/hkbfootikgains.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkBinaryReal;
struct hkInternalClassMember;

struct hkbFootIkControlData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbFootIkControlData);
    static const hkClass & staticClass();
    hkbFootIkControlData(hkFinishLoadedObjectFlag flag) : m_gains(flag) {}
    hkbFootIkControlData() {}
    hkBinaryReal getEnabled(int);
    void setEnabled(int aiValue, float afValue) { m_enabled[aiValue] = afValue; }
    static const hkInternalClassMember Members[0];
    hkbFootIkGains m_gains;  // 0x0
protected:
    float m_enabled[8];  // 0x30
};
