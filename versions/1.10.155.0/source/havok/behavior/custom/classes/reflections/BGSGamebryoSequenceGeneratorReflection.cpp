#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/custom/generator/gamebryosequence/bgsgamebryosequencegenerator.h"

extern const hkClass BGSGamebryoSequenceGeneratorClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *BGSGamebryoSequenceGeneratorBlendModeFunctionEnum;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClassEnum *BGSGamebryoSequenceGeneratorUseTimeVariableEnum;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo BGSGamebryoSequenceGeneratorTypeInfo;

static const hkInternalClassEnumItem BGSGamebryoSequenceGeneratorBlendModeFunctionEnumItems[] = {
    {0, "BMF_NONE"},
    {1, "BMF_PERCENT"},
    {2, "BMF_ONE_MINUS_PERCENT"},
};

static const hkInternalClassEnumItem BGSGamebryoSequenceGeneratorUseTimeVariableEnumItems[] = {
    {0, "NOT_USING_TIME_PERCENTAGE"},
    {1, "USING_TIME_PERCENTAGE"},
};

static const hkInternalClassEnum BGSGamebryoSequenceGeneratorEnums[] = {
    {"BlendModeFunction", BGSGamebryoSequenceGeneratorBlendModeFunctionEnumItems, 3, 0, 0},
    {"UseTimeVariable", BGSGamebryoSequenceGeneratorUseTimeVariableEnumItems, 2, 0, 0},
};

const hkClassEnum *BGSGamebryoSequenceGeneratorBlendModeFunctionEnum = reinterpret_cast<const hkClassEnum *>(&BGSGamebryoSequenceGeneratorEnums[0]);
const hkClassEnum *BGSGamebryoSequenceGeneratorUseTimeVariableEnum = reinterpret_cast<const hkClassEnum *>(&BGSGamebryoSequenceGeneratorEnums[1]);

static const hkDescriptionAttribute BGSGamebryoSequenceGenerator_pSequence_hkDescription = {"Gamebryo Sequence name."};
static const hkInternalCustomAttributes::Attribute BGSGamebryoSequenceGenerator_pSequence_AttributesList[] = {
    {"hk.Description", &BGSGamebryoSequenceGenerator_pSequence_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BGSGamebryoSequenceGenerator_pSequence_Attributes = {BGSGamebryoSequenceGenerator_pSequence_AttributesList, 1};

static const hkDescriptionAttribute BGSGamebryoSequenceGenerator_eBlendModeFunction_hkDescription = {"Enum of which blend function you want to use with the percentage - if other than BMF_NONE."};
static const hkInternalCustomAttributes::Attribute BGSGamebryoSequenceGenerator_eBlendModeFunction_AttributesList[] = {
    {"hk.Description", &BGSGamebryoSequenceGenerator_eBlendModeFunction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BGSGamebryoSequenceGenerator_eBlendModeFunction_Attributes = {BGSGamebryoSequenceGenerator_eBlendModeFunction_AttributesList, 1};

static const hkRangeRealAttribute BGSGamebryoSequenceGenerator_fPercent_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BGSGamebryoSequenceGenerator_fPercent_hkDescription = {"The percentage this clip should contribute to the blend, if blend mode not BMF_NONE.  Range:0.0 - 1.0."};
static const hkInternalCustomAttributes::Attribute BGSGamebryoSequenceGenerator_fPercent_AttributesList[] = {
    {"hk.RangeReal", &BGSGamebryoSequenceGenerator_fPercent_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BGSGamebryoSequenceGenerator_fPercent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BGSGamebryoSequenceGenerator_fPercent_Attributes = {BGSGamebryoSequenceGenerator_fPercent_AttributesList, 2};

static const hkDescriptionAttribute BGSGamebryoSequenceGenerator_eUseTimePercentage_hkDescription = {"Enum of if you want the sequence generator to use the time percentage variable"};
static const hkInternalCustomAttributes::Attribute BGSGamebryoSequenceGenerator_eUseTimePercentage_AttributesList[] = {
    {"hk.Description", &BGSGamebryoSequenceGenerator_eUseTimePercentage_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BGSGamebryoSequenceGenerator_eUseTimePercentage_Attributes = {BGSGamebryoSequenceGenerator_eUseTimePercentage_AttributesList, 1};

static const hkRangeRealAttribute BGSGamebryoSequenceGenerator_fTimePercent_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BGSGamebryoSequenceGenerator_fTimePercent_hkDescription = {"The percentage of the sequence length that this generator should display. Range:0.0 - 1.0."};
static const hkInternalCustomAttributes::Attribute BGSGamebryoSequenceGenerator_fTimePercent_AttributesList[] = {
    {"hk.RangeReal", &BGSGamebryoSequenceGenerator_fTimePercent_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BGSGamebryoSequenceGenerator_fTimePercent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BGSGamebryoSequenceGenerator_fTimePercent_Attributes = {BGSGamebryoSequenceGenerator_fTimePercent_AttributesList, 2};

const hkInternalClassMember BGSGamebryoSequenceGenerator::Members[] = {
    {"pSequence", 0, 0, hkClassMember::TYPE_CSTRING, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BGSGamebryoSequenceGenerator, m_pSequence), &BGSGamebryoSequenceGenerator_pSequence_Attributes},
    {"eBlendModeFunction", 0, BGSGamebryoSequenceGeneratorBlendModeFunctionEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BGSGamebryoSequenceGenerator, m_eBlendModeFunction), &BGSGamebryoSequenceGenerator_eBlendModeFunction_Attributes},
    {"fPercent", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BGSGamebryoSequenceGenerator, m_fPercent), &BGSGamebryoSequenceGenerator_fPercent_Attributes},
    {"eUseTimePercentage", 0, BGSGamebryoSequenceGeneratorUseTimeVariableEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BGSGamebryoSequenceGenerator, m_eUseTimePercentage), &BGSGamebryoSequenceGenerator_eUseTimePercentage_Attributes},
    {"fTimePercent", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BGSGamebryoSequenceGenerator, m_fTimePercent), &BGSGamebryoSequenceGenerator_fTimePercent_Attributes},
    {"events", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BGSGamebryoSequenceGenerator, m_events), 0},
    {"fTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BGSGamebryoSequenceGenerator, m_fTime), 0},
    {"bDelayedActivate", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BGSGamebryoSequenceGenerator, m_bDelayedActivate), 0},
    {"bLooping", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BGSGamebryoSequenceGenerator, m_bLooping), 0},
};

namespace {
struct BGSGamebryoSequenceGenerator_DefaultStruct {
    int s_defaultOffsets[9];
};
const BGSGamebryoSequenceGenerator_DefaultStruct BGSGamebryoSequenceGenerator_Default = {
    {-2, -1, -1, -1, -1, -1, -1, -1, -1},
};
}  // namespace

const hkClass BGSGamebryoSequenceGeneratorClass(
    "BGSGamebryoSequenceGenerator",
    &hkbGeneratorClass,
    sizeof(BGSGamebryoSequenceGenerator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(BGSGamebryoSequenceGeneratorEnums),
    2,
    reinterpret_cast<const hkClassMember *>(BGSGamebryoSequenceGenerator::Members),
    9,
    &BGSGamebryoSequenceGenerator_Default,
    0,
    0,
    2);

const hkClass &BGSGamebryoSequenceGenerator::staticClass() {
    return BGSGamebryoSequenceGeneratorClass;
}

static void finishLoadedObjectBGSGamebryoSequenceGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BGSGamebryoSequenceGenerator(f);
}

static void cleanupLoadedObjectBGSGamebryoSequenceGenerator(void *p) {
    static_cast<BGSGamebryoSequenceGenerator *>(p)->~BGSGamebryoSequenceGenerator();
}

static const void *getVtableBGSGamebryoSequenceGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BGSGamebryoSequenceGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BGSGamebryoSequenceGenerator(f);
    return u.pointer;
}

const hkTypeInfo BGSGamebryoSequenceGeneratorTypeInfo(
    "BGSGamebryoSequenceGenerator",
    "!BGSGamebryoSequenceGenerator",
    finishLoadedObjectBGSGamebryoSequenceGenerator,
    cleanupLoadedObjectBGSGamebryoSequenceGenerator,
    getVtableBGSGamebryoSequenceGenerator(),
    sizeof(BGSGamebryoSequenceGenerator));
