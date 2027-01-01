#pragma once
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSLimbIKModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class BSLimbIKModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSLimbIKModifier(const BSLimbIKModifier &);
public:
    BSLimbIKModifier(hkFinishLoadedObjectFlag);
    BSLimbIKModifier();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    float m_limitAngleDegrees;  // 0x58
    float m_currentAngle;  // 0x5c
    short m_startBoneIndex;  // 0x60
    short m_endBoneIndex;  // 0x62
    float m_gain;  // 0x64
    float m_boneRadius;  // 0x68
    float m_castOffset;  // 0x6c
    float m_timeStep;  // 0x70
protected:
    char * m_pSkeletonMemory;  // 0x78
};
