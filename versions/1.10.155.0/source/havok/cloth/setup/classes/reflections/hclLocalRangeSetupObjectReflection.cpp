#include "havok/cloth/setup/constraint/localrange/hcllocalrangesetupobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclLocalRangeSetupObjectClass;
extern const hkClass hclSimulationSetupMeshClass;
extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hclVertexSelectionInputClass;
extern const hkClass hclVertexFloatInputClass;
extern const hkClassEnum *hclLocalRangeConstraintSetShapeTypeEnum;
extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkTypeInfo hclLocalRangeSetupObjectTypeInfo;

static const hkInternalClassMember hclLocalRangeSetupObjectClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_name), 0},
    {"simulationMesh", &hclSimulationSetupMeshClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_simulationMesh), 0},
    {"referenceBufferSetup", &hclBufferSetupObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_referenceBufferSetup), 0},
    {"vertexSelection", &hclVertexSelectionInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_vertexSelection), 0},
    {"maximumDistance", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_maximumDistance), 0},
    {"minNormalDistance", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_minNormalDistance), 0},
    {"maxNormalDistance", &hclVertexFloatInputClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_maxNormalDistance), 0},
    {"stiffness", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_stiffness), 0},
    {"localRangeShape", 0, hclLocalRangeConstraintSetShapeTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_localRangeShape), 0},
    {"useMinNormalDistance", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_useMinNormalDistance), 0},
    {"useMaxNormalDistance", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclLocalRangeSetupObject, m_useMaxNormalDistance), 0},
};

const hkClass hclLocalRangeSetupObjectClass(
    "hclLocalRangeSetupObject",
    &hclConstraintSetSetupObjectClass,
    sizeof(hclLocalRangeSetupObject),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclLocalRangeSetupObjectClass_Members),
    11,
    0,
    0,
    0,
    2);

const hkClass &hclLocalRangeSetupObject::staticClass() {
    return hclLocalRangeSetupObjectClass;
}

static void finishLoadedObjecthclLocalRangeSetupObject(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclLocalRangeSetupObject(f);
}

static void cleanupLoadedObjecthclLocalRangeSetupObject(void *p) {
    static_cast<hclLocalRangeSetupObject *>(p)->~hclLocalRangeSetupObject();
}

static const void *getVtablehclLocalRangeSetupObject() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclLocalRangeSetupObject)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclLocalRangeSetupObject(f);
    return u.pointer;
}

const hkTypeInfo hclLocalRangeSetupObjectTypeInfo(
    "hclLocalRangeSetupObject",
    "!hclLocalRangeSetupObject",
    finishLoadedObjecthclLocalRangeSetupObject,
    cleanupLoadedObjecthclLocalRangeSetupObject,
    getVtablehclLocalRangeSetupObject(),
    sizeof(hclLocalRangeSetupObject));
