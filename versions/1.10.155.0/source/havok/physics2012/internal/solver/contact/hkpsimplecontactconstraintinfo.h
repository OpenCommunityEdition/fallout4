#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpSimpleContactConstraintDataInfo {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSimpleContactConstraintDataInfo);
    void init();
    hkpSimpleContactConstraintDataInfo(hkFinishLoadedObjectFlag);
    hkpSimpleContactConstraintDataInfo();
    static const hkInternalClassMember Members[];
    unsigned short m_flags;
    unsigned short m_biNormalAxis;
    hkHalf m_rollingFrictionMultiplier;
    hkHalf m_internalData1;
    hkHalf m_rhsRolling[2];
    float m_contactRadius;
    float m_data[4];
};

class hkpSimpleContactConstraintDataInfoInternal {
public:
    hkpSimpleContactConstraintDataInfoInternal();
    unsigned short m_flags;
    unsigned short m_biNormalAxis;
    hkHalf m_rollingFrictionMultiplier;
    hkHalf m_rollingImpulseSqr;
    hkHalf m_rhsRolling[2];
    float m_contactRadius;
    float m_impulseSqr;
    float m_rhsAng;
    float m_rhsLin[2];
};
