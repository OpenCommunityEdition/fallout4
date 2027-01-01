#pragma once
#include "havok/behavior/behavior/modifier/footik/hkbfootikgains.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkBinaryReal;
struct hkInternalClassMember;

struct hkbFootIkControlData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbFootIkControlData(hkFinishLoadedObjectFlag);
    hkbFootIkControlData();
    hkBinaryReal getEnabled(int);
    void setEnabled(int, float);
    static const hkInternalClassMember Members[0];
    hkbFootIkGains m_gains;  // 0x0
protected:
    float m_enabled[8];  // 0x30
};
