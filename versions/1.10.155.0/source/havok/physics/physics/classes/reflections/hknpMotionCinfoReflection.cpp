#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/motion/hknpmotioncinfo.h"

extern const hkClass hknpMotionCinfoClass;
extern const hkTypeInfo hknpMotionCinfoTypeInfo;

static const hkInternalClassMember hknpMotionCinfoClass_Members[] = {
    {"motionPropertiesId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_motionPropertiesId), 0},
    {"enableDeactivation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_enableDeactivation), 0},
    {"inverseMass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_inverseMass), 0},
    {"massFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_massFactor), 0},
    {"maxLinearAccelerationDistancePerStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_maxLinearAccelerationDistancePerStep), 0},
    {"maxRotationToPreventTunneling", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_maxRotationToPreventTunneling), 0},
    {"inverseInertiaLocal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_inverseInertiaLocal), 0},
    {"centerOfMassWorld", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_centerOfMassWorld), 0},
    {"orientation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_orientation), 0},
    {"linearVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_linearVelocity), 0},
    {"angularVelocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionCinfo, m_angularVelocity), 0},
};

namespace {
struct hknpMotionCinfo_DefaultStruct {
    int s_defaultOffsets[11];
    signed char m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    float m_centerOfMassWorld[4];
    float m_orientation[4];
    float m_linearVelocity[4];
    float m_angularVelocity[4];
};
const hknpMotionCinfo_DefaultStruct hknpMotionCinfo_Default = {
    {
        -1, HK_OFFSET_OF(hknpMotionCinfo_DefaultStruct, m_enableDeactivation), HK_OFFSET_OF(hknpMotionCinfo_DefaultStruct,
        m_inverseMass), HK_OFFSET_OF(hknpMotionCinfo_DefaultStruct, m_massFactor), HK_OFFSET_OF(hknpMotionCinfo_DefaultStruct,
        m_maxLinearAccelerationDistancePerStep), HK_OFFSET_OF(hknpMotionCinfo_DefaultStruct, m_maxRotationToPreventTunneling), -1,
        HK_OFFSET_OF(hknpMotionCinfo_DefaultStruct, m_centerOfMassWorld), HK_OFFSET_OF(hknpMotionCinfo_DefaultStruct,
        m_orientation), HK_OFFSET_OF(hknpMotionCinfo_DefaultStruct, m_linearVelocity), HK_OFFSET_OF(hknpMotionCinfo_DefaultStruct,
        m_angularVelocity)
    },
    1,
    1.0f,
    1.0f,
    1.8446726e+19f,
    1.8446726e+19f,
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass hknpMotionCinfoClass(
    "hknpMotionCinfo",
    0,
    sizeof(hknpMotionCinfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpMotionCinfoClass_Members),
    11,
    &hknpMotionCinfo_Default,
    0,
    0,
    1);

const hkClass &hknpMotionCinfo::staticClass() {
    return hknpMotionCinfoClass;
}

static void finishLoadedObjecthknpMotionCinfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMotionCinfo(f);
}

static void cleanupLoadedObjecthknpMotionCinfo(void *p) {
    static_cast<hknpMotionCinfo *>(p)->~hknpMotionCinfo();
}

const hkTypeInfo hknpMotionCinfoTypeInfo(
    "hknpMotionCinfo",
    "!hknpMotionCinfo",
    finishLoadedObjecthknpMotionCinfo,
    cleanupLoadedObjecthknpMotionCinfo,
    0,
    sizeof(hknpMotionCinfo));
