#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/motor/callback/hkpcallbackconstraintmotor.h"

extern const hkClass hkpCallbackConstraintMotorClass;
extern const hkClassEnum *hkpCallbackConstraintMotorCallbackTypeEnum;
extern const hkClass hkpLimitedForceConstraintMotorClass;
extern const hkTypeInfo hkpCallbackConstraintMotorTypeInfo;

static const hkInternalClassEnumItem hkpCallbackConstraintMotorCallbackTypeEnumItems[] = {
    {0, "CALLBACK_MOTOR_TYPE_HAVOK_DEMO_SPRING_DAMPER"},
    {1, "CALLBACK_MOTOR_TYPE_USER_0"},
    {2, "CALLBACK_MOTOR_TYPE_USER_1"},
    {3, "CALLBACK_MOTOR_TYPE_USER_2"},
    {4, "CALLBACK_MOTOR_TYPE_USER_3"},
};

static const hkInternalClassEnum hkpCallbackConstraintMotorEnums[] = {
    {"CallbackType", hkpCallbackConstraintMotorCallbackTypeEnumItems, 5, 0, 0},
};

const hkClassEnum *hkpCallbackConstraintMotorCallbackTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpCallbackConstraintMotorEnums[0]);

static const hkInternalClassMember hkpCallbackConstraintMotorClass_Members[] = {
    {"callbackFunc", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpCallbackConstraintMotor, m_callbackFunc), 0},
    {"callbackType", 0, hkpCallbackConstraintMotorCallbackTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hkpCallbackConstraintMotor, m_callbackType), 0},
    {"userData0", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCallbackConstraintMotor, m_userData0), 0},
    {"userData1", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCallbackConstraintMotor, m_userData1), 0},
    {"userData2", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCallbackConstraintMotor, m_userData2), 0},
};

namespace {
struct hkpCallbackConstraintMotor_DefaultStruct {
    int s_defaultOffsets[5];
};
const hkpCallbackConstraintMotor_DefaultStruct hkpCallbackConstraintMotor_Default = {
    {-1, -1, -2, -2, -2},
};
}  // namespace

const hkClass hkpCallbackConstraintMotorClass(
    "hkpCallbackConstraintMotor",
    &hkpLimitedForceConstraintMotorClass,
    sizeof(hkpCallbackConstraintMotor),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpCallbackConstraintMotorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpCallbackConstraintMotorClass_Members),
    5,
    &hkpCallbackConstraintMotor_Default,
    0,
    0,
    0);

const hkClass &hkpCallbackConstraintMotor::staticClass() {
    return hkpCallbackConstraintMotorClass;
}

static void finishLoadedObjecthkpCallbackConstraintMotor(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpCallbackConstraintMotor(f);
}

static void cleanupLoadedObjecthkpCallbackConstraintMotor(void *p) {
    static_cast<hkpCallbackConstraintMotor *>(p)->~hkpCallbackConstraintMotor();
}

static const void *getVtablehkpCallbackConstraintMotor() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpCallbackConstraintMotor)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpCallbackConstraintMotor(f);
    return u.pointer;
}

const hkTypeInfo hkpCallbackConstraintMotorTypeInfo(
    "hkpCallbackConstraintMotor",
    "!hkpCallbackConstraintMotor",
    finishLoadedObjecthkpCallbackConstraintMotor,
    cleanupLoadedObjecthkpCallbackConstraintMotor,
    getVtablehkpCallbackConstraintMotor(),
    sizeof(hkpCallbackConstraintMotor));
