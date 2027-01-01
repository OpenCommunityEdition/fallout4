#pragma once
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSGetTimeStepModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSGetTimeStepModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSGetTimeStepModifier(const BSGetTimeStepModifier &);
public:
    BSGetTimeStepModifier(hkFinishLoadedObjectFlag);
    BSGetTimeStepModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void update(const hkbContext &, float);
    static const hkInternalClassMember Members[0];
    float m_timeStep;  // 0x58
};
