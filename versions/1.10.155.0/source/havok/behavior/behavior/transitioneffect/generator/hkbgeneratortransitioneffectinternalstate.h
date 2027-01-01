#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffect.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbGeneratorTransitionEffectInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbGeneratorTransitionEffectInternalState(hkFinishLoadedObjectFlag);
    hkbGeneratorTransitionEffectInternalState();
    static const hkInternalClassMember Members[0];
    float m_timeInTransition;  // 0x10
    float m_duration;  // 0x14
    float m_effectiveBlendInDuration;  // 0x18
    float m_effectiveBlendOutDuration;  // 0x1c
    hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, signed char> m_toGeneratorState;  // 0x20
    hkBool m_echoTransitionGenerator;  // 0x21
    hkEnum<hkbTransitionEffect::SelfTransitionMode, signed char> m_toGeneratorSelfTransitionMode;  // 0x22
    hkBool m_justActivated;  // 0x23
    hkBool m_updateActiveNodes;  // 0x24
    hkEnum<hkbGeneratorTransitionEffect::Stage, signed char> m_stage;  // 0x25
};
