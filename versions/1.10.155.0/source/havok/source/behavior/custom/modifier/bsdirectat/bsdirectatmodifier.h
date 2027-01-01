#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class BSDirectAtModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;

class BSDirectAtModifier : public hkbModifier {
public:
    enum TARGET {
        AppSupplied,
        Camera,
    };
    enum CONTEXT {
        None,
        BlockAnticipate,
        BowAttack,
        GunAttack,
        MagicAttack,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSDirectAtModifier(const BSDirectAtModifier &);
public:
    BSDirectAtModifier(hkFinishLoadedObjectFlag);
    BSDirectAtModifier();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    const hkArray<short, hkContainerHeapAllocator> & getBoneChainIndices() const;
    static const hkInternalClassMember Members[0];
    hkBool m_directAtOn;  // 0x58
    hkEnum<BSDirectAtModifier::TARGET, signed char> m_target;  // 0x59
    hkEnum<BSDirectAtModifier::CONTEXT, signed char> m_context;  // 0x5a
    short m_sourceBoneIndex;  // 0x5c
    hkBool m_offsetsCharacterRelative;  // 0x5e
    short m_startBoneIndex;  // 0x60
    short m_endBoneIndex;  // 0x62
    float m_limitHeadingDegreesCCW;  // 0x64
    float m_limitHeadingDegreesCW;  // 0x68
    float m_limitPitchDegreesUp;  // 0x6c
    float m_limitPitchDegreesDown;  // 0x70
    float m_onGain;  // 0x74
    float m_offGain;  // 0x78
    float m_onLeadIn;  // 0x7c
    float m_offLeadIn;  // 0x80
    float m_initialHeadingOffset;  // 0x84
    float m_initialPitchOffset;  // 0x88
    float m_initialGain;  // 0x8c
    hkBool m_allowSourceBonePoseCapture;  // 0x90
    float m_sourceBonePoseCaptureBlendGain;  // 0x94
    int m_useCurrentSourceBonePoseEventId;  // 0x98
    hkBool m_counteractSourceBoneWorldSpaceDelta;  // 0x9c
    int m_snapToTargetEventId;  // 0xa0
    float m_directAtCameraX;  // 0xa4
    float m_directAtCameraY;  // 0xa8
    float m_directAtCameraZ;  // 0xac
    hkBool m_drawDebugInfo;  // 0xb0
    hkBool m_active;  // 0xb1
    float m_currentHeadingOffset;  // 0xb4
    float m_currentPitchOffset;  // 0xb8
    float m_currentGain;  // 0xbc
    hkBool m_firstModify;  // 0xc0
    float m_headingOffset;  // 0xc4
    float m_pitchOffset;  // 0xc8
    hkBool m_buseSourceBonePoseCapture;  // 0xcc
    float m_sourceBonePoseGain;  // 0xd0
    hkQsTransformf m_sourceBonePoseCapture;  // 0xe0
    hkQsTransformf m_sourceBonePose;  // 0x110
    hkVector4f m_sourceBoneDirWS;  // 0x140
    hkBool m_snapToTarget;  // 0x150
private:
    float m_timeStep;  // 0x154
    hkBool m_directAtTarget;  // 0x158
    hkVector4f m_targetLocation;  // 0x160
    hkQsTransformf m_worldTransform;  // 0x170
    hkArray<short, hkContainerHeapAllocator> m_boneChainIndices;  // 0x1a0
};
