#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hkpCollisionQualityInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollisionQualityInfo);
    float calcMinSeparation(float) const;
    float m_keepContact;
    float m_create4dContact;
    float m_createContact;
    float m_manifoldTimDistance;
    hkPadSpu<unsigned int> m_useContinuousPhysics;
    hkBool m_useSimpleToiHandling;
    float m_minSeparation;
    float m_minExtraSeparation;
    float m_minSafeDeltaTime;
    float m_minAbsoluteSafeDeltaTime;
    float m_toiSeparation;
    float m_toiExtraSeparation;
    float m_toiAccuracy;
    float m_maxContraintViolation;
    float m_minToiDeltaTime;
    unsigned short m_constraintPriority;
    hkBool m_enableToiWeldRejection;
};
