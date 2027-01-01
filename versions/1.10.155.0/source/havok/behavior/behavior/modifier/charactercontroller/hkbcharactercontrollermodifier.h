#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbCharacterControllerModifier;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;
struct hkbCharacterControllerModifierControlData;

struct hkbCharacterControllerModifierControlData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCharacterControllerModifierControlData(hkFinishLoadedObjectFlag);
    hkbCharacterControllerModifierControlData(const hkbCharacterControllerModifierControlData &);
    hkbCharacterControllerModifierControlData();
    static const hkInternalClassMember Members[0];
    float m_verticalGain;  // 0x0
    float m_horizontalCatchUpGain;  // 0x4
    float m_maxVerticalSeparation;  // 0x8
    float m_maxHorizontalSeparation;  // 0xc
};

class hkbCharacterControllerModifier : public hkbModifier {
public:
    enum InitialVelocityCoordinates {
        INITIAL_VELOCITY_IN_WORLD_COORDINATES,
        INITIAL_VELOCITY_IN_MODEL_COORDINATES,
    };
    enum MotionMode {
        MOTION_MODE_FOLLOW_ANIMATION,
        MOTION_MODE_DYNAMIC,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCharacterControllerModifier(hkFinishLoadedObjectFlag);
protected:
    hkbCharacterControllerModifier(const hkbCharacterControllerModifier &);
public:
    hkbCharacterControllerModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
private:
    void computeDesiredVelocity(const hkbContext &, const hkQsTransformf &, hkVector4f &) const;
public:
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkbCharacterControllerModifierControlData m_controlData;  // 0x58
    hkVector4f m_initialVelocity;  // 0x70
    hkEnum<hkbCharacterControllerModifier::InitialVelocityCoordinates, signed char> m_initialVelocityCoordinates;  // 0x80
    hkEnum<hkbCharacterControllerModifier::MotionMode, signed char> m_motionMode;  // 0x81
    hkBool m_forceDownwardMomentum;  // 0x82
    hkBool m_applyGravity;  // 0x83
    hkBool m_setInitialVelocity;  // 0x84
    hkBool m_isTouchingGround;  // 0x85
protected:
    hkVector4f m_gravity;  // 0x90
    hkBool m_isInitialVelocityAdded;  // 0xa0
};
