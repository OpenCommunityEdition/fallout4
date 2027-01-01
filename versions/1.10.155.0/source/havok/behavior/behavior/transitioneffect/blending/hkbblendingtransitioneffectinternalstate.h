#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbBlendingTransitionEffectInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbBlendingTransitionEffectInternalState(hkFinishLoadedObjectFlag);
    hkbBlendingTransitionEffectInternalState();
    static const hkInternalClassMember Members[0];
    hkVector4f m_fromPos;  // 0x10
    hkQuaternionf m_fromRot;  // 0x20
    hkVector4f m_toPos;  // 0x30
    hkQuaternionf m_toRot;  // 0x40
    hkVector4f m_lastPos;  // 0x50
    hkQuaternionf m_lastRot;  // 0x60
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;  // 0x70
    float m_timeRemaining;  // 0x80
    float m_timeInTransition;  // 0x84
    hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char> m_toGeneratorSelfTranstitionMode;  // 0x88
    hkBool m_initializeCharacterPose;  // 0x89
    hkBool m_alignThisFrame;  // 0x8a
    hkBool m_alignmentFinished;  // 0x8b
};
