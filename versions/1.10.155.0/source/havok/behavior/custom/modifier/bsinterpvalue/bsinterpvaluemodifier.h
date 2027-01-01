#pragma once
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSInterpValueModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSInterpValueModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSInterpValueModifier(const BSInterpValueModifier &);
public:
    BSInterpValueModifier(hkFinishLoadedObjectFlag);
    BSInterpValueModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    static const hkInternalClassMember Members[0];
    float m_source;  // 0x58
    float m_target;  // 0x5c
    float m_result;  // 0x60
    float m_gain;  // 0x64
    float m_timeStep;  // 0x68
};
