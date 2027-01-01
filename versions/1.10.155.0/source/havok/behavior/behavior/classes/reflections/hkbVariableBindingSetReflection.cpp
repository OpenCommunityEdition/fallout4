#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"

extern const hkClass hkbVariableBindingSetClass;
extern const hkClass hkbVariableBindingSetBindingClass;
extern const hkClassEnum *hkbVariableBindingSetBindingBindingTypeEnum;
extern const hkTypeInfo hkbVariableBindingSetBindingTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbVariableBindingSetTypeInfo;

static const hkInternalClassEnumItem hkbVariableBindingSetBindingBindingTypeEnumItems[] = {
    {0, "BINDING_TYPE_VARIABLE"},
    {1, "BINDING_TYPE_CHARACTER_PROPERTY"},
};

static const hkInternalClassEnumItem hkbVariableBindingSetBindingInternalBindingFlagsEnumItems[] = {
    {0, "FLAG_NONE"},
    {1, "FLAG_OUTPUT"},
};

static const hkInternalClassEnum hkbVariableBindingSetBindingEnums[] = {
    {"BindingType", hkbVariableBindingSetBindingBindingTypeEnumItems, 2, 0, 0},
    {"InternalBindingFlags", hkbVariableBindingSetBindingInternalBindingFlagsEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbVariableBindingSetBindingBindingTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbVariableBindingSetBindingEnums[0]);
const hkClassEnum *hkbVariableBindingSetBindingInternalBindingFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hkbVariableBindingSetBindingEnums[1]);

const hkInternalClassMember hkbVariableBindingSet::Binding::Members[] = {
    {"memberPath", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_memberPath), 0},
    {"memberClass", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_memberClass), 0},
    {"offsetInObjectPlusOne", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_offsetInObjectPlusOne), 0},
    {"offsetInArrayPlusOne", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_offsetInArrayPlusOne), 0},
    {"rootVariableIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_rootVariableIndex), 0},
    {"variableIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_variableIndex), 0},
    {"bitIndex", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_bitIndex), 0},
    {"bindingType", 0, hkbVariableBindingSetBindingBindingTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_bindingType), 0},
    {"memberType", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_memberType), 0},
    {"variableType", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_variableType), 0},
    {"flags", 0, 0, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_INT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbVariableBindingSet::Binding, m_flags), 0},
};

namespace {
struct hkbVariableBindingSetBinding_DefaultStruct {
    int s_defaultOffsets[11];
    signed char m_bitIndex;
};
const hkbVariableBindingSetBinding_DefaultStruct hkbVariableBindingSetBinding_Default = {
    {-1, -1, -1, -1, -1, -1, HK_OFFSET_OF(hkbVariableBindingSetBinding_DefaultStruct, m_bitIndex), -1, -1, -1, -1},
    -1,
};
}  // namespace

const hkClass hkbVariableBindingSetBindingClass(
    "hkbVariableBindingSetBinding",
    0,
    sizeof(hkbVariableBindingSet::Binding),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbVariableBindingSetBindingEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbVariableBindingSet::Binding::Members),
    11,
    &hkbVariableBindingSetBinding_Default,
    0,
    0,
    1);

const hkClass &hkbVariableBindingSet::Binding::staticClass() {
    return hkbVariableBindingSetBindingClass;
}

static void finishLoadedObjecthkbVariableBindingSetBinding(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbVariableBindingSet::Binding(f);
}

static void cleanupLoadedObjecthkbVariableBindingSetBinding(void *p) {
    static_cast<hkbVariableBindingSet::Binding *>(p)->~Binding();
}

const hkTypeInfo hkbVariableBindingSetBindingTypeInfo(
    "hkbVariableBindingSetBinding",
    "!hkbVariableBindingSet::Binding",
    finishLoadedObjecthkbVariableBindingSetBinding,
    cleanupLoadedObjecthkbVariableBindingSetBinding,
    0,
    sizeof(hkbVariableBindingSet::Binding));

const hkInternalClassMember hkbVariableBindingSet::Members[] = {
    {"bindings", &hkbVariableBindingSetBindingClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbVariableBindingSet, m_bindings), 0},
    {"indexOfBindingToEnable", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbVariableBindingSet, m_indexOfBindingToEnable), 0},
    {"hasOutputBinding", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbVariableBindingSet, m_hasOutputBinding), 0},
    {"initializedOffsets", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbVariableBindingSet, m_initializedOffsets), 0},
};

namespace {
struct hkbVariableBindingSet_DefaultStruct {
    int s_defaultOffsets[4];
    int m_indexOfBindingToEnable;
};
const hkbVariableBindingSet_DefaultStruct hkbVariableBindingSet_Default = {
    {-1, HK_OFFSET_OF(hkbVariableBindingSet_DefaultStruct, m_indexOfBindingToEnable), -1, -1},
    -1,
};
}  // namespace

const hkClass hkbVariableBindingSetClass(
    "hkbVariableBindingSet",
    &hkReferencedObjectClass,
    sizeof(hkbVariableBindingSet),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbVariableBindingSet::Members),
    4,
    &hkbVariableBindingSet_Default,
    0,
    0,
    2);

const hkClass &hkbVariableBindingSet::staticClass() {
    return hkbVariableBindingSetClass;
}

static void finishLoadedObjecthkbVariableBindingSet(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbVariableBindingSet(f);
}

static void cleanupLoadedObjecthkbVariableBindingSet(void *p) {
    static_cast<hkbVariableBindingSet *>(p)->~hkbVariableBindingSet();
}

static const void *getVtablehkbVariableBindingSet() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbVariableBindingSet)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbVariableBindingSet(f);
    return u.pointer;
}

const hkTypeInfo hkbVariableBindingSetTypeInfo(
    "hkbVariableBindingSet",
    "!hkbVariableBindingSet",
    finishLoadedObjecthkbVariableBindingSet,
    cleanupLoadedObjecthkbVariableBindingSet,
    getVtablehkbVariableBindingSet(),
    sizeof(hkbVariableBindingSet));
