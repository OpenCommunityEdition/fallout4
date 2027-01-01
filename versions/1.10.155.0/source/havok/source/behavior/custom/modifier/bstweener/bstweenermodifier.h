#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSTweenerModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkInternalClassMember;

class BSTweenerModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSTweenerModifier(const BSTweenerModifier &);
public:
    BSTweenerModifier(hkFinishLoadedObjectFlag);
    BSTweenerModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void modifySyncInfo(const hkbContext &, hkbGeneratorSyncInfo &);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
protected:
    void InterpolateRotation(const hkQuaternionf &, const hkQuaternionf &, float, hkQuaternionf &);
public:
    static const hkInternalClassMember Members[0];
    hkBool m_tweenPosition;  // 0x58
    hkBool m_tweenRotation;  // 0x59
    hkBool m_useTweenDuration;  // 0x5a
    float m_tweenDuration;  // 0x5c
    hkVector4f m_targetPosition;  // 0x60
    hkQuaternionf m_targetRotation;  // 0x70
    float m_duration;  // 0x80
    hkQsTransformf m_startTransform;  // 0x90
    float m_time;  // 0xc0
};
