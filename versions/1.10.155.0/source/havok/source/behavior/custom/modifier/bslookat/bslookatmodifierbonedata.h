#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaSkeleton;
struct hkInternalClassMember;

struct BSLookAtModifierBoneData {
    enum AXIS_COLOR {
        Red,
        Green,
        Blue,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    BSLookAtModifierBoneData(hkFinishLoadedObjectFlag);
    BSLookAtModifierBoneData();
    void Init(const hkaSkeleton &);
    void Reset();
    void GetFwdAxisMS(const hkQsTransformf &, hkVector4f &) const;
    void GetUpAxisMS(const hkQsTransformf &, hkVector4f &) const;
    void GetSideAxisMS(const hkQsTransformf &, hkVector4f &) const;
    static const hkInternalClassMember Members[0];
    short m_index;  // 0x0
    hkVector4f m_fwdAxisLS;  // 0x10
    hkVector4f m_upAxisLS;  // 0x20
    hkBool m_specifyAxesByColor;  // 0x30
    hkEnum<BSLookAtModifierBoneData::AXIS_COLOR, signed char> m_forwardAxisColor;  // 0x31
    hkEnum<BSLookAtModifierBoneData::AXIS_COLOR, signed char> m_upAxisColor;  // 0x32
    float m_limitAngleDegrees;  // 0x34
    float m_limitAngleDegreesLeft;  // 0x38
    float m_limitAngleDegreesRight;  // 0x3c
    float m_limitAngleDegreesUp;  // 0x40
    float m_limitAngleDegreesDown;  // 0x44
    float m_onGain;  // 0x48
    float m_offGain;  // 0x4c
    float m_onLeadIn;  // 0x50
    float m_offLeadIn;  // 0x54
    hkBool m_rotateAboutAxes;  // 0x58
    hkBool m_enabled;  // 0x59
    hkBool m_drawDebugInfo;  // 0x5a
    hkVector4f m_axisFwdLS;  // 0x60
    hkVector4f m_axisUpLS;  // 0x70
    hkVector4f m_axisSideLS;  // 0x80
    hkVector4f m_currentFwdAxisLS;  // 0x90
    hkQuaternionf m_currentRotMS;  // 0xa0
    float m_currentGain;  // 0xb0
    hkQsTransformf m_defaultRefTransformMS;  // 0xc0
    hkQsTransformf m_defaultRefTransformLS;  // 0xf0
    float m_defaultOffsetFwd;  // 0x120
    float m_defaultOffsetVert;  // 0x124
    hkQsTransformf m_customRefTransformMS;  // 0x130
    hkQsTransformf m_customRefTransformLS;  // 0x160
    float m_customOffsetFwd;  // 0x190
    float m_customOffsetVert;  // 0x194
    hkQsTransformf m_currentRefTransformMS;  // 0x1a0
    hkQsTransformf m_currentRefTransformLS;  // 0x1d0
    float m_currentOffsetFwd;  // 0x200
    float m_currentOffsetVert;  // 0x204
};
