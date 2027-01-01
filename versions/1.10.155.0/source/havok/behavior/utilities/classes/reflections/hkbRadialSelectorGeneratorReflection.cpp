#include "havok/behavior/utilities/generator/radialselector/hkbradialselectorgenerator.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbRadialSelectorGeneratorClass;
extern const hkClass hkbRadialSelectorGeneratorGeneratorInfoClass;
extern const hkClass hkbRadialSelectorGeneratorGeneratorPairClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkTypeInfo hkbRadialSelectorGeneratorGeneratorInfoTypeInfo;
extern const hkTypeInfo hkbRadialSelectorGeneratorGeneratorPairTypeInfo;
extern const hkTypeInfo hkbRadialSelectorGeneratorTypeInfo;

static const hkRangeRealAttribute hkbRadialSelectorGeneratorGeneratorInfo_angle_hkRangeReal(0.0f, 6.283185f, 0.0f, 6.283185f);
static const hkInternalCustomAttributes::Attribute hkbRadialSelectorGeneratorGeneratorInfo_angle_AttributesList[] = {
    {"hk.RangeReal", &hkbRadialSelectorGeneratorGeneratorInfo_angle_hkRangeReal, &hkRangeRealAttributeClass},
};
static const hkInternalCustomAttributes hkbRadialSelectorGeneratorGeneratorInfo_angle_Attributes = {hkbRadialSelectorGeneratorGeneratorInfo_angle_AttributesList, 1};

static const hkRangeRealAttribute hkbRadialSelectorGeneratorGeneratorInfo_radialSpeed_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkInternalCustomAttributes::Attribute hkbRadialSelectorGeneratorGeneratorInfo_radialSpeed_AttributesList[] = {
    {"hk.RangeReal", &hkbRadialSelectorGeneratorGeneratorInfo_radialSpeed_hkRangeReal, &hkRangeRealAttributeClass},
};
static const hkInternalCustomAttributes hkbRadialSelectorGeneratorGeneratorInfo_radialSpeed_Attributes = {hkbRadialSelectorGeneratorGeneratorInfo_radialSpeed_AttributesList, 1};

static const hkInternalClassMember hkbRadialSelectorGenerator_GeneratorInfoClass_Members[] = {
    {"generator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbRadialSelectorGenerator::GeneratorInfo, m_generator), 0},
    {"angle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRadialSelectorGenerator::GeneratorInfo, m_angle), &hkbRadialSelectorGeneratorGeneratorInfo_angle_Attributes},
    {"radialSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRadialSelectorGenerator::GeneratorInfo, m_radialSpeed), &hkbRadialSelectorGeneratorGeneratorInfo_radialSpeed_Attributes},
};

namespace {
struct hkbRadialSelectorGeneratorGeneratorInfo_DefaultStruct {
    int s_defaultOffsets[3];
};
const hkbRadialSelectorGeneratorGeneratorInfo_DefaultStruct hkbRadialSelectorGeneratorGeneratorInfo_Default = {
    {-2, -2, -2},
};
}  // namespace

const hkClass hkbRadialSelectorGeneratorGeneratorInfoClass(
    "hkbRadialSelectorGeneratorGeneratorInfo",
    0,
    sizeof(hkbRadialSelectorGenerator::GeneratorInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbRadialSelectorGenerator_GeneratorInfoClass_Members),
    3,
    &hkbRadialSelectorGeneratorGeneratorInfo_Default,
    0,
    0,
    0);

const hkClass &hkbRadialSelectorGenerator::GeneratorInfo::staticClass() {
    return hkbRadialSelectorGeneratorGeneratorInfoClass;
}

static void cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo(void *p) {
    static_cast<hkbRadialSelectorGenerator::GeneratorInfo *>(p)->~GeneratorInfo();
}

const hkTypeInfo hkbRadialSelectorGeneratorGeneratorInfoTypeInfo(
    "hkbRadialSelectorGeneratorGeneratorInfo",
    "!hkbRadialSelectorGenerator::GeneratorInfo",
    0,
    cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo,
    0,
    sizeof(hkbRadialSelectorGenerator::GeneratorInfo));

static const hkRangeRealAttribute hkbRadialSelectorGeneratorGeneratorPair_minAngle_hkRangeReal(0.0f, 6.283185f, 0.0f, 6.283185f);
static const hkInternalCustomAttributes::Attribute hkbRadialSelectorGeneratorGeneratorPair_minAngle_AttributesList[] = {
    {"hk.RangeReal", &hkbRadialSelectorGeneratorGeneratorPair_minAngle_hkRangeReal, &hkRangeRealAttributeClass},
};
static const hkInternalCustomAttributes hkbRadialSelectorGeneratorGeneratorPair_minAngle_Attributes = {hkbRadialSelectorGeneratorGeneratorPair_minAngle_AttributesList, 1};

static const hkRangeRealAttribute hkbRadialSelectorGeneratorGeneratorPair_maxAngle_hkRangeReal(0.0f, 6.283185f, 0.0f, 6.283185f);
static const hkInternalCustomAttributes::Attribute hkbRadialSelectorGeneratorGeneratorPair_maxAngle_AttributesList[] = {
    {"hk.RangeReal", &hkbRadialSelectorGeneratorGeneratorPair_maxAngle_hkRangeReal, &hkRangeRealAttributeClass},
};
static const hkInternalCustomAttributes hkbRadialSelectorGeneratorGeneratorPair_maxAngle_Attributes = {hkbRadialSelectorGeneratorGeneratorPair_maxAngle_AttributesList, 1};

static const hkInternalClassMember hkbRadialSelectorGenerator_GeneratorPairClass_Members[] = {
    {"generators", &hkbRadialSelectorGeneratorGeneratorInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkbRadialSelectorGenerator::GeneratorPair, m_generators), 0},
    {"minAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRadialSelectorGenerator::GeneratorPair, m_minAngle), &hkbRadialSelectorGeneratorGeneratorPair_minAngle_Attributes},
    {"maxAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRadialSelectorGenerator::GeneratorPair, m_maxAngle), &hkbRadialSelectorGeneratorGeneratorPair_maxAngle_Attributes},
};

namespace {
struct hkbRadialSelectorGeneratorGeneratorPair_DefaultStruct {
    int s_defaultOffsets[3];
};
const hkbRadialSelectorGeneratorGeneratorPair_DefaultStruct hkbRadialSelectorGeneratorGeneratorPair_Default = {
    {-1, -2, -2},
};
}  // namespace

const hkClass hkbRadialSelectorGeneratorGeneratorPairClass(
    "hkbRadialSelectorGeneratorGeneratorPair",
    0,
    sizeof(hkbRadialSelectorGenerator::GeneratorPair),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbRadialSelectorGenerator_GeneratorPairClass_Members),
    3,
    &hkbRadialSelectorGeneratorGeneratorPair_Default,
    0,
    0,
    0);

const hkClass &hkbRadialSelectorGenerator::GeneratorPair::staticClass() {
    return hkbRadialSelectorGeneratorGeneratorPairClass;
}

static void cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair(void *p) {
    static_cast<hkbRadialSelectorGenerator::GeneratorPair *>(p)->~GeneratorPair();
}

const hkTypeInfo hkbRadialSelectorGeneratorGeneratorPairTypeInfo(
    "hkbRadialSelectorGeneratorGeneratorPair",
    "!hkbRadialSelectorGenerator::GeneratorPair",
    0,
    cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair,
    0,
    sizeof(hkbRadialSelectorGenerator::GeneratorPair));

static const hkRangeRealAttribute hkbRadialSelectorGenerator_angle_hkRangeReal(0.0f, 6.283185f, 0.0f, 6.283185f);
static const hkInternalCustomAttributes::Attribute hkbRadialSelectorGenerator_angle_AttributesList[] = {
    {"hk.RangeReal", &hkbRadialSelectorGenerator_angle_hkRangeReal, &hkRangeRealAttributeClass},
};
static const hkInternalCustomAttributes hkbRadialSelectorGenerator_angle_Attributes = {hkbRadialSelectorGenerator_angle_AttributesList, 1};

static const hkRangeRealAttribute hkbRadialSelectorGenerator_radius_hkRangeReal(0.0f, 10.0f, 0.0f, 10.0f);
static const hkInternalCustomAttributes::Attribute hkbRadialSelectorGenerator_radius_AttributesList[] = {
    {"hk.RangeReal", &hkbRadialSelectorGenerator_radius_hkRangeReal, &hkRangeRealAttributeClass},
};
static const hkInternalCustomAttributes hkbRadialSelectorGenerator_radius_Attributes = {hkbRadialSelectorGenerator_radius_AttributesList, 1};

const hkInternalClassMember hkbRadialSelectorGenerator::Members[] = {
    {"generatorPairs", &hkbRadialSelectorGeneratorGeneratorPairClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbRadialSelectorGenerator, m_generatorPairs), 0},
    {"angle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRadialSelectorGenerator, m_angle), &hkbRadialSelectorGenerator_angle_Attributes},
    {"radius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRadialSelectorGenerator, m_radius), &hkbRadialSelectorGenerator_radius_Attributes},
    {"currentGeneratorPairIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbRadialSelectorGenerator, m_currentGeneratorPairIndex), 0},
    {"currentEndpointIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbRadialSelectorGenerator, m_currentEndpointIndex), 0},
    {"currentFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbRadialSelectorGenerator, m_currentFraction), 0},
    {"hasSetLocalTime", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbRadialSelectorGenerator, m_hasSetLocalTime), 0},
    {"pad", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 4, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbRadialSelectorGenerator, m_pad), 0},
};

namespace {
struct hkbRadialSelectorGenerator_DefaultStruct {
    int s_defaultOffsets[8];
    int m_currentGeneratorPairIndex;
    int m_currentEndpointIndex;
};
const hkbRadialSelectorGenerator_DefaultStruct hkbRadialSelectorGenerator_Default = {
    {
        -1, -2, -2, HK_OFFSET_OF(hkbRadialSelectorGenerator_DefaultStruct, m_currentGeneratorPairIndex),
        HK_OFFSET_OF(hkbRadialSelectorGenerator_DefaultStruct, m_currentEndpointIndex), -1, -1, -1
    },
    -1,
    -1,
};
}  // namespace

const hkClass hkbRadialSelectorGeneratorClass(
    "hkbRadialSelectorGenerator",
    &hkbGeneratorClass,
    sizeof(hkbRadialSelectorGenerator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbRadialSelectorGenerator::Members),
    8,
    &hkbRadialSelectorGenerator_Default,
    0,
    0,
    0);

const hkClass &hkbRadialSelectorGenerator::staticClass() {
    return hkbRadialSelectorGeneratorClass;
}

static void finishLoadedObjecthkbRadialSelectorGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbRadialSelectorGenerator(f);
}

static void cleanupLoadedObjecthkbRadialSelectorGenerator(void *p) {
    static_cast<hkbRadialSelectorGenerator *>(p)->~hkbRadialSelectorGenerator();
}

static const void *getVtablehkbRadialSelectorGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbRadialSelectorGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbRadialSelectorGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbRadialSelectorGeneratorTypeInfo(
    "hkbRadialSelectorGenerator",
    "!hkbRadialSelectorGenerator",
    finishLoadedObjecthkbRadialSelectorGenerator,
    cleanupLoadedObjecthkbRadialSelectorGenerator,
    getVtablehkbRadialSelectorGenerator(),
    sizeof(hkbRadialSelectorGenerator));
