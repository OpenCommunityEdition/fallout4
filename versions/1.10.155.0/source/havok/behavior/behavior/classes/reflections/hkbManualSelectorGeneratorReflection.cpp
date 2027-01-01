#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/generator/manualselector/hkbmanualselectorgenerator.h"

extern const hkClass hkbManualSelectorGeneratorClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkbCustomIdSelectorClass;
extern const hkClass hkbTransitionEffectClass;
extern const hkTypeInfo hkbManualSelectorGeneratorTypeInfo;

static const hkDescriptionAttribute hkbManualSelectorGenerator_generators_hkDescription = {"The child generators that can be selected."};
static const hkInternalCustomAttributes::Attribute hkbManualSelectorGenerator_generators_AttributesList[] = {
    {"hk.Description", &hkbManualSelectorGenerator_generators_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbManualSelectorGenerator_generators_Attributes = {hkbManualSelectorGenerator_generators_AttributesList, 1};

static const hkDescriptionAttribute hkbManualSelectorGenerator_selectedGeneratorIndex_hkDescription = {"The index of the selected child generator."};
static const hkInternalCustomAttributes::Attribute hkbManualSelectorGenerator_selectedGeneratorIndex_AttributesList[] = {
    {"hk.Description", &hkbManualSelectorGenerator_selectedGeneratorIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbManualSelectorGenerator_selectedGeneratorIndex_Attributes = {hkbManualSelectorGenerator_selectedGeneratorIndex_AttributesList, 1};

static const hkDescriptionAttribute hkbManualSelectorGenerator_indexSelector_hkDescription = {"A pointer to a custom id selector for choosing the selected generator index."};
static const hkInternalCustomAttributes::Attribute hkbManualSelectorGenerator_indexSelector_AttributesList[] = {
    {"hk.Description", &hkbManualSelectorGenerator_indexSelector_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbManualSelectorGenerator_indexSelector_Attributes = {hkbManualSelectorGenerator_indexSelector_AttributesList, 1};

static const hkDescriptionAttribute hkbManualSelectorGenerator_selectedIndexCanChangeAfterActivate_hkDescription = {"If true the selected index can change anytime.  If false it can only change during activation.  To reset the node must be reset."};
static const hkInternalCustomAttributes::Attribute hkbManualSelectorGenerator_selectedIndexCanChangeAfterActivate_AttributesList[] = {
    {"hk.Description", &hkbManualSelectorGenerator_selectedIndexCanChangeAfterActivate_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbManualSelectorGenerator_selectedIndexCanChangeAfterActivate_Attributes = {hkbManualSelectorGenerator_selectedIndexCanChangeAfterActivate_AttributesList, 1};

static const hkDescriptionAttribute hkbManualSelectorGenerator_generatorChangedTransitionEffect_hkDescription = {"An optional transition effect used when changing active generators."};
static const hkInternalCustomAttributes::Attribute hkbManualSelectorGenerator_generatorChangedTransitionEffect_AttributesList[] = {
    {"hk.Description", &hkbManualSelectorGenerator_generatorChangedTransitionEffect_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbManualSelectorGenerator_generatorChangedTransitionEffect_Attributes = {hkbManualSelectorGenerator_generatorChangedTransitionEffect_AttributesList, 1};

const hkInternalClassMember hkbManualSelectorGenerator::Members[] = {
    {"generators", &hkbGeneratorClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbManualSelectorGenerator, m_generators), &hkbManualSelectorGenerator_generators_Attributes},
    {"selectedGeneratorIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbManualSelectorGenerator, m_selectedGeneratorIndex), &hkbManualSelectorGenerator_selectedGeneratorIndex_Attributes},
    {"indexSelector", &hkbCustomIdSelectorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbManualSelectorGenerator, m_indexSelector), &hkbManualSelectorGenerator_indexSelector_Attributes},
    {"selectedIndexCanChangeAfterActivate", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbManualSelectorGenerator, m_selectedIndexCanChangeAfterActivate), &hkbManualSelectorGenerator_selectedIndexCanChangeAfterActivate_Attributes},
    {"generatorChangedTransitionEffect", &hkbTransitionEffectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbManualSelectorGenerator, m_generatorChangedTransitionEffect), &hkbManualSelectorGenerator_generatorChangedTransitionEffect_Attributes},
    {"currentGeneratorIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbManualSelectorGenerator, m_currentGeneratorIndex), 0},
    {"generatorIndexAtActivate", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbManualSelectorGenerator, m_generatorIndexAtActivate), 0},
    {"activeTransitions", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbManualSelectorGenerator, m_activeTransitions), 0},
};

namespace {
struct hkbManualSelectorGenerator_DefaultStruct {
    int s_defaultOffsets[8];
    signed char m_selectedIndexCanChangeAfterActivate;
};
const hkbManualSelectorGenerator_DefaultStruct hkbManualSelectorGenerator_Default = {
    {-1, -2, -1, HK_OFFSET_OF(hkbManualSelectorGenerator_DefaultStruct, m_selectedIndexCanChangeAfterActivate), -2, -1, -1, -1},
    1,
};
}  // namespace

const hkClass hkbManualSelectorGeneratorClass(
    "hkbManualSelectorGenerator",
    &hkbGeneratorClass,
    sizeof(hkbManualSelectorGenerator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbManualSelectorGenerator::Members),
    8,
    &hkbManualSelectorGenerator_Default,
    0,
    0,
    3);

const hkClass &hkbManualSelectorGenerator::staticClass() {
    return hkbManualSelectorGeneratorClass;
}

static void finishLoadedObjecthkbManualSelectorGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbManualSelectorGenerator(f);
}

static void cleanupLoadedObjecthkbManualSelectorGenerator(void *p) {
    static_cast<hkbManualSelectorGenerator *>(p)->~hkbManualSelectorGenerator();
}

static const void *getVtablehkbManualSelectorGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbManualSelectorGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbManualSelectorGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbManualSelectorGeneratorTypeInfo(
    "hkbManualSelectorGenerator",
    "!hkbManualSelectorGenerator",
    finishLoadedObjecthkbManualSelectorGenerator,
    cleanupLoadedObjecthkbManualSelectorGenerator,
    getVtablehkbManualSelectorGenerator(),
    sizeof(hkbManualSelectorGenerator));
