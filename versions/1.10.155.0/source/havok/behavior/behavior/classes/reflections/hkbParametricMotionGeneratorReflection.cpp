#include "havok/behavior/behavior/generator/parametricmotion/hkbparametricmotiongenerator.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbParametricMotionGeneratorClass;
extern const hkClassEnum *hkbParametricMotionGeneratorMotionSpaceTypeEnum;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkAabbClass;
extern const hkClass hkbProceduralBlenderGeneratorClass;
extern const hkTypeInfo hkbParametricMotionGeneratorTypeInfo;

static const hkInternalClassEnumItem hkbParametricMotionGeneratorMotionSpaceTypeEnumItems[] = {
    {0, "MST_UNKNOWN"},
    {1, "MST_ANGULAR"},
    {2, "MST_DIRECTIONAL"},
};

static const hkInternalClassEnum hkbParametricMotionGeneratorEnums[] = {
    {"MotionSpaceType", hkbParametricMotionGeneratorMotionSpaceTypeEnumItems, 3, 0, 0},
};

const hkClassEnum *hkbParametricMotionGeneratorMotionSpaceTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbParametricMotionGeneratorEnums[0]);

static const hkDescriptionAttribute hkbParametricMotionGenerator_generators_hkDescription = {"Child generators that make up the blend"};
static const hkInternalCustomAttributes::Attribute hkbParametricMotionGenerator_generators_AttributesList[] = {
    {"hk.Description", &hkbParametricMotionGenerator_generators_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbParametricMotionGenerator_generators_Attributes = {hkbParametricMotionGenerator_generators_AttributesList, 1};

const hkInternalClassMember hkbParametricMotionGenerator::Members[] = {
    {"motionSpace", 0, hkbParametricMotionGeneratorMotionSpaceTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbParametricMotionGenerator, m_motionSpace), 0},
    {"generators", &hkbGeneratorClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbParametricMotionGenerator, m_generators), &hkbParametricMotionGenerator_generators_Attributes},
    {"xAxisParameterValue", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbParametricMotionGenerator, m_xAxisParameterValue), 0},
    {"yAxisParameterValue", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbParametricMotionGenerator, m_yAxisParameterValue), 0},
    {"paramsDomain", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbParametricMotionGenerator, m_paramsDomain), 0},
    {"animationSpace", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbParametricMotionGenerator, m_animationSpace), 0},
    {"clipDurations", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbParametricMotionGenerator, m_clipDurations), 0},
};

namespace {
struct hkbParametricMotionGenerator_DefaultStruct {
    int s_defaultOffsets[7];
};
const hkbParametricMotionGenerator_DefaultStruct hkbParametricMotionGenerator_Default = {
    {-1, -1, -2, -2, -1, -1, -1},
};
}  // namespace

const hkClass hkbParametricMotionGeneratorClass(
    "hkbParametricMotionGenerator",
    &hkbProceduralBlenderGeneratorClass,
    sizeof(hkbParametricMotionGenerator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbParametricMotionGeneratorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbParametricMotionGenerator::Members),
    7,
    &hkbParametricMotionGenerator_Default,
    0,
    0,
    2);

const hkClass &hkbParametricMotionGenerator::staticClass() {
    return hkbParametricMotionGeneratorClass;
}

static void finishLoadedObjecthkbParametricMotionGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbParametricMotionGenerator(f);
}

static void cleanupLoadedObjecthkbParametricMotionGenerator(void *p) {
    static_cast<hkbParametricMotionGenerator *>(p)->~hkbParametricMotionGenerator();
}

static const void *getVtablehkbParametricMotionGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbParametricMotionGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbParametricMotionGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbParametricMotionGeneratorTypeInfo(
    "hkbParametricMotionGenerator",
    "!hkbParametricMotionGenerator",
    finishLoadedObjecthkbParametricMotionGenerator,
    cleanupLoadedObjecthkbParametricMotionGenerator,
    getVtablehkbParametricMotionGenerator(),
    sizeof(hkbParametricMotionGenerator));
