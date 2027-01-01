#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbDampingModifier;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class hkbDampingModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbDampingModifier(hkFinishLoadedObjectFlag);
    hkbDampingModifier(const hkbDampingModifier &);
    hkbDampingModifier();
    virtual void activate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    float m_kP;  // 0x58
    float m_kI;  // 0x5c
    float m_kD;  // 0x60
    hkBool m_enableScalarDamping;  // 0x64
    hkBool m_enableVectorDamping;  // 0x65
    float m_rawValue;  // 0x68
    float m_dampedValue;  // 0x6c
    hkVector4f m_rawVector;  // 0x70
    hkVector4f m_dampedVector;  // 0x80
protected:
    hkVector4f m_vecErrorSum;  // 0x90
    hkVector4f m_vecPreviousError;  // 0xa0
    float m_errorSum;  // 0xb0
    float m_previousError;  // 0xb4
};
