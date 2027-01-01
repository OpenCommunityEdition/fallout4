#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class BSLookAtModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;

class BSLookAtModifier : public hkbModifier {
public:
    enum TARGET {
        Default,
        AppSupplied,
        Camera,
    };
    enum CHARACTER_TYPE {
        Generic,
        Biped,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    BSLookAtModifier(const BSLookAtModifier &);
    BSLookAtModifier(hkFinishLoadedObjectFlag);
    BSLookAtModifier();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    hkBool areAllBonesValid();
    void ResetGains();
    void BlendBoneRefPoseData(BSLookAtModifierBoneData &);
    static const hkInternalClassMember Members[0];
    hkBool m_additive;  // 0x58
    hkBool m_clampAdditive;  // 0x59
    hkEnum<BSLookAtModifier::TARGET, signed char> m_target;  // 0x5a
    hkBool m_HeadTrackingOn1;  // 0x5b
    hkBool m_HeadTrackingOn2;  // 0x5c
    hkEnum<BSLookAtModifier::CHARACTER_TYPE, signed char> m_characterType;  // 0x5d
    BSLookAtModifierBoneData m_rootBone;  // 0x60
    hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_bones;  // 0x270
    hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_eyeBones;  // 0x280
    hkBool m_useIndividualLimitAngles;  // 0x290
    float m_limitAngleThresholdDegrees;  // 0x294
    hkBool m_continueLookOutsideOfLimit;  // 0x298
    float m_onGain;  // 0x29c
    float m_offGain;  // 0x2a0
    float m_onLeadIn;  // 0x2a4
    float m_offLeadIn;  // 0x2a8
    hkBool m_useBoneGains;  // 0x2ac
    float m_refPoseBlendGain;  // 0x2b0
    int m_restoreDefaultRefPosEventId;  // 0x2b4
    hkVector4f m_targetLocation;  // 0x2c0
    hkBool m_targetOutsideLimits;  // 0x2d0
    hkbEventProperty m_targetOutOfLimitEvent;  // 0x2d8
    int m_snapToTargetEventId;  // 0x2e8
    hkBool m_lookActive;  // 0x2ec
    hkBool m_modificationActive;  // 0x2ed
    float m_lookAtCameraX;  // 0x2f0
    float m_lookAtCameraY;  // 0x2f4
    float m_lookAtCameraZ;  // 0x2f8
    hkBool m_drawDebugInfo;  // 0x2fc
    hkBool m_prevLookAtTarget;  // 0x2fd
    hkBool m_targetOutsideLimitsPrev;  // 0x2fe
    hkBool m_buseCustomRefPose;  // 0x2ff
    float m_refPoseGain;  // 0x300
    hkBool m_snapToTarget;  // 0x304
    float m_timeStep;  // 0x308
    hkBool m_curLookAtTarget;  // 0x30c
    hkVector4f m_curTargetLocation;  // 0x310
    hkBool m_ballBonesValid;  // 0x320
};
