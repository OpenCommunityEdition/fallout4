#pragma once
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSSpeedSamplerModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSSpeedSamplerModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSSpeedSamplerModifier(const BSSpeedSamplerModifier &);
public:
    BSSpeedSamplerModifier(hkFinishLoadedObjectFlag);
    BSSpeedSamplerModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void update(const hkbContext &, float);
    static const hkInternalClassMember Members[0];
    int m_state;  // 0x58
    float m_direction;  // 0x5c
    float m_goalSpeed;  // 0x60
    float m_speedOut;  // 0x64
};
