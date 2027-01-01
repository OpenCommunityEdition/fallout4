#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"

extern const hkClass hkbVariableValueClass;
extern const hkClass hkbVariableBoundsClass;
extern const hkTypeInfo hkbVariableBoundsTypeInfo;
extern const hkTypeInfo hkbVariableValueTypeInfo;

static const hkInternalClassMember hkbVariableBoundsClass_Members[] = {
    {"min", &hkbVariableValueClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbVariableBounds, m_min), 0},
    {"max", &hkbVariableValueClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbVariableBounds, m_max), 0},
};

const hkClass hkbVariableBoundsClass(
    "hkbVariableBounds",
    0,
    sizeof(hkbVariableBounds),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbVariableBoundsClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbVariableBounds::staticClass() {
    return hkbVariableBoundsClass;
}

static void cleanupLoadedObjecthkbVariableBounds(void *p) {
    static_cast<hkbVariableBounds *>(p)->~hkbVariableBounds();
}

const hkTypeInfo hkbVariableBoundsTypeInfo(
    "hkbVariableBounds",
    "!hkbVariableBounds",
    0,
    cleanupLoadedObjecthkbVariableBounds,
    0,
    sizeof(hkbVariableBounds));

const hkInternalClassMember hkbVariableValue::Members[] = {
    {"value", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbVariableValue, m_value), 0},
};

const hkClass hkbVariableValueClass(
    "hkbVariableValue",
    0,
    sizeof(hkbVariableValue),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbVariableValue::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbVariableValue::staticClass() {
    return hkbVariableValueClass;
}

static void cleanupLoadedObjecthkbVariableValue(void *p) {
    static_cast<hkbVariableValue *>(p)->~hkbVariableValue();
}

const hkTypeInfo hkbVariableValueTypeInfo(
    "hkbVariableValue",
    "!hkbVariableValue",
    0,
    cleanupLoadedObjecthkbVariableValue,
    0,
    sizeof(hkbVariableValue));
