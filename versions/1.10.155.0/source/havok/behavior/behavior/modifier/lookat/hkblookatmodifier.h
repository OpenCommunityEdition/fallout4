#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbLookAtModifier;
class hkbNode;
struct hkInternalClassMember;

class hkbLookAtModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbLookAtModifier(hkFinishLoadedObjectFlag);
protected:
    hkbLookAtModifier(const hkbLookAtModifier &);
public:
    hkbLookAtModifier();
    virtual void activate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_targetWS;  // 0x60
    hkVector4f m_headForwardLS;  // 0x70
    hkVector4f m_neckForwardLS;  // 0x80
    hkVector4f m_neckRightLS;  // 0x90
    hkVector4f m_eyePositionHS;  // 0xa0
    float m_newTargetGain;  // 0xb0
    float m_onGain;  // 0xb4
    float m_offGain;  // 0xb8
    float m_limitAngleDegrees;  // 0xbc
    float m_limitAngleLeft;  // 0xc0
    float m_limitAngleRight;  // 0xc4
    float m_limitAngleUp;  // 0xc8
    float m_limitAngleDown;  // 0xcc
    short m_headIndex;  // 0xd0
    short m_neckIndex;  // 0xd2
    hkBool m_isOn;  // 0xd4
    hkBool m_individualLimitsOn;  // 0xd5
    hkBool m_isTargetInsideLimitCone;  // 0xd6
protected:
    hkVector4f m_lookAtLastTargetWS;  // 0xe0
    float m_lookAtWeight;  // 0xf0
};
