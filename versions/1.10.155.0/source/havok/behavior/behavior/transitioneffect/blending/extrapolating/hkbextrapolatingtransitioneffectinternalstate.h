#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbExtrapolatingTransitionEffectInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbExtrapolatingTransitionEffectInternalState);

    hkbExtrapolatingTransitionEffectInternalState(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_fromGeneratorSyncInfo(flag), m_fromGeneratorPartitionInfo(flag), m_pose(flag), m_additivePose(flag),
          m_boneWeights(flag) {}

    hkbExtrapolatingTransitionEffectInternalState() {}
    static const hkInternalClassMember Members[0];
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;  // 0x10
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;  // 0xb8
    hkQsTransformf m_worldFromModel;  // 0xe0
    hkQsTransformf m_motion;  // 0x110
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;  // 0x140
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_additivePose;  // 0x150
    hkArray<float, hkContainerHeapAllocator> m_boneWeights;  // 0x160
    float m_toGeneratorDuration;  // 0x170
    hkBool m_isFromGeneratorActive;  // 0x174
    hkBool m_gotPose;  // 0x175
    hkBool m_gotAdditivePose;  // 0x176
};
