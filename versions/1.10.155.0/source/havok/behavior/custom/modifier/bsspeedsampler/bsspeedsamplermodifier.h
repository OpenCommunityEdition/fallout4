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
    HK_DECLARE_CLASS_ALLOCATOR(BSSpeedSamplerModifier);
    static const hkClass & staticClass();
protected:
    BSSpeedSamplerModifier(const BSSpeedSamplerModifier &);
public:
    BSSpeedSamplerModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
    BSSpeedSamplerModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void update(const hkbContext &, float);
    static const hkInternalClassMember Members[0];
    int m_state;  // 0x58
    float m_direction;  // 0x5c
    float m_goalSpeed;  // 0x60
    float m_speedOut;  // 0x64
};
