#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"

extern const hkClass hkbClipTriggerClass;
extern const hkClass hkbClipTriggerArrayClass;
extern const hkClass hkbClipGeneratorClass;
extern const hkClass hkbClipGeneratorEchoClass;
extern const hkTypeInfo hkbClipGeneratorEchoTypeInfo;
extern const hkClass hkbRoleAttributeClass;
extern const hkClassEnum *hkbClipGeneratorPlaybackModeEnum;
extern const hkClass hkbGeneratorClass;
extern const hkTypeInfo hkbClipGeneratorTypeInfo;
extern const hkClass hkbEventPropertyClass;
extern const hkTypeInfo hkbClipTriggerTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbClipTriggerArrayTypeInfo;

const hkClass &hkbClipGenerator::Echo::staticClass() {
    return hkbClipGeneratorEchoClass;
}

static void finishLoadedObjecthkbClipGeneratorEcho(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbClipGenerator::Echo(f);
}

static void cleanupLoadedObjecthkbClipGeneratorEcho(void *p) {
    static_cast<hkbClipGenerator::Echo *>(p)->~Echo();
}

const hkTypeInfo hkbClipGeneratorEchoTypeInfo(
    "hkbClipGeneratorEcho",
    "!hkbClipGenerator::Echo",
    finishLoadedObjecthkbClipGeneratorEcho,
    cleanupLoadedObjecthkbClipGeneratorEcho,
    0,
    sizeof(hkbClipGenerator::Echo));

static const hkInternalClassEnumItem hkbClipGeneratorPlaybackModeEnumItems[] = {
    {0, "MODE_SINGLE_PLAY"},
    {1, "MODE_LOOPING"},
    {2, "MODE_USER_CONTROLLED"},
    {3, "MODE_PING_PONG"},
    {4, "MODE_COUNT"},
};

static const hkInternalClassEnumItem hkbClipGeneratorClipFlagsEnumItems[] = {
    {1, "FLAG_CONTINUE_MOTION_AT_END"},
    {2, "FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE"},
    {4, "FLAG_MIRROR"},
    {8, "FLAG_FORCE_DENSE_POSE"},
    {16, "FLAG_DONT_CONVERT_ANNOTATIONS_TO_TRIGGERS"},
    {32, "FLAG_IGNORE_MOTION"},
};

static const hkInternalClassEnum hkbClipGeneratorEnums[] = {
    {"PlaybackMode", hkbClipGeneratorPlaybackModeEnumItems, 5, 0, 0},
    {"ClipFlags", hkbClipGeneratorClipFlagsEnumItems, 6, 0, 0},
};

const hkClassEnum *hkbClipGeneratorPlaybackModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbClipGeneratorEnums[0]);
const hkClassEnum *hkbClipGeneratorClipFlagsEnum = reinterpret_cast<const hkClassEnum *>(&hkbClipGeneratorEnums[1]);

static const hkbRoleAttribute hkbClipGenerator_startTime_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkInternalCustomAttributes::Attribute hkbClipGenerator_startTime_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbClipGenerator_startTime_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbClipGenerator_startTime_Attributes = {hkbClipGenerator_startTime_AttributesList, 1};

static const hkbRoleAttribute hkbClipGenerator_animationBindingIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_HIDDEN};
static const hkInternalCustomAttributes::Attribute hkbClipGenerator_animationBindingIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbClipGenerator_animationBindingIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbClipGenerator_animationBindingIndex_Attributes = {hkbClipGenerator_animationBindingIndex_AttributesList, 1};

const hkInternalClassMember hkbClipGenerator::Members[] = {
    {"animationBundleName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_animationBundleName), 0},
    {"animationName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_animationName), 0},
    {"triggers", &hkbClipTriggerArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_triggers), 0},
    {"userPartitionMask", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_userPartitionMask), 0},
    {"cropStartAmountLocalTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_cropStartAmountLocalTime), 0},
    {"cropEndAmountLocalTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_cropEndAmountLocalTime), 0},
    {"startTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_startTime), &hkbClipGenerator_startTime_Attributes},
    {"playbackSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_playbackSpeed), 0},
    {"enforcedDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_enforcedDuration), 0},
    {"userControlledTimeFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_userControlledTimeFraction), 0},
    {"animationBindingIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_animationBindingIndex), &hkbClipGenerator_animationBindingIndex_Attributes},
    {"mode", 0, hkbClipGeneratorPlaybackModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_mode), 0},
    {"flags", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipGenerator, m_flags), 0},
    {"animDatas", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_animDatas), 0},
    {"animationControl", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_animationControl), 0},
    {"originalTriggers", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_originalTriggers), 0},
    {"mapperData", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_mapperData), 0},
    {"binding", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_binding), 0},
    {"numAnimationTracks", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_numAnimationTracks), 0},
    {"extractedMotion", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_extractedMotion), 0},
    {"echos", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_echos), 0},
    {"localTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_localTime), 0},
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_time), 0},
    {"previousUserControlledTimeFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_previousUserControlledTimeFraction), 0},
    {"bufferSize", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_bufferSize), 0},
    {"atEnd", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_atEnd), 0},
    {"ignoreStartTime", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_ignoreStartTime), 0},
    {"pingPongBackward", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbClipGenerator, m_pingPongBackward), 0},
};

namespace {
struct hkbClipGenerator_DefaultStruct {
    int s_defaultOffsets[28];
    short m_animationBindingIndex;
};
const hkbClipGenerator_DefaultStruct hkbClipGenerator_Default = {
    {
        -1, -1, -1, -1, -1, -1, -1, -1, -2, -1, HK_OFFSET_OF(hkbClipGenerator_DefaultStruct, m_animationBindingIndex), -1, -2, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
    },
    -1,
};
}  // namespace

const hkClass hkbClipGeneratorClass(
    "hkbClipGenerator",
    &hkbGeneratorClass,
    sizeof(hkbClipGenerator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbClipGeneratorEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbClipGenerator::Members),
    28,
    &hkbClipGenerator_Default,
    0,
    0,
    4);

const hkClass &hkbClipGenerator::staticClass() {
    return hkbClipGeneratorClass;
}

static void finishLoadedObjecthkbClipGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbClipGenerator(f);
}

static void cleanupLoadedObjecthkbClipGenerator(void *p) {
    static_cast<hkbClipGenerator *>(p)->~hkbClipGenerator();
}

static const void *getVtablehkbClipGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbClipGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbClipGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbClipGeneratorTypeInfo(
    "hkbClipGenerator",
    "!hkbClipGenerator",
    finishLoadedObjecthkbClipGenerator,
    cleanupLoadedObjecthkbClipGenerator,
    getVtablehkbClipGenerator(),
    sizeof(hkbClipGenerator));

static const hkInternalClassMember hkbClipTriggerClass_Members[] = {
    {"localTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipTrigger, m_localTime), 0},
    {"event", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipTrigger, m_event), 0},
    {"relativeToEndOfClip", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipTrigger, m_relativeToEndOfClip), 0},
    {"acyclic", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipTrigger, m_acyclic), 0},
    {"isAnnotation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbClipTrigger, m_isAnnotation), 0},
};

namespace {
struct hkbClipTrigger_DefaultStruct {
    int s_defaultOffsets[5];
};
const hkbClipTrigger_DefaultStruct hkbClipTrigger_Default = {
    {-1, -1, -1, -2, -2},
};
}  // namespace

const hkClass hkbClipTriggerClass(
    "hkbClipTrigger",
    0,
    sizeof(hkbClipTrigger),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbClipTriggerClass_Members),
    5,
    &hkbClipTrigger_Default,
    0,
    0,
    1);

const hkClass &hkbClipTrigger::staticClass() {
    return hkbClipTriggerClass;
}

static void finishLoadedObjecthkbClipTrigger(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbClipTrigger(f);
}

static void cleanupLoadedObjecthkbClipTrigger(void *p) {
    static_cast<hkbClipTrigger *>(p)->~hkbClipTrigger();
}

const hkTypeInfo hkbClipTriggerTypeInfo(
    "hkbClipTrigger",
    "!hkbClipTrigger",
    finishLoadedObjecthkbClipTrigger,
    cleanupLoadedObjecthkbClipTrigger,
    0,
    sizeof(hkbClipTrigger));

static const hkInternalClassMember hkbClipTriggerArrayClass_Members[] = {
    {"triggers", &hkbClipTriggerClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbClipTriggerArray, m_triggers), 0},
};

const hkClass hkbClipTriggerArrayClass(
    "hkbClipTriggerArray",
    &hkReferencedObjectClass,
    sizeof(hkbClipTriggerArray),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbClipTriggerArrayClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbClipTriggerArray::staticClass() {
    return hkbClipTriggerArrayClass;
}

static void finishLoadedObjecthkbClipTriggerArray(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbClipTriggerArray(f);
}

static void cleanupLoadedObjecthkbClipTriggerArray(void *p) {
    static_cast<hkbClipTriggerArray *>(p)->~hkbClipTriggerArray();
}

static const void *getVtablehkbClipTriggerArray() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbClipTriggerArray)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbClipTriggerArray(f);
    return u.pointer;
}

const hkTypeInfo hkbClipTriggerArrayTypeInfo(
    "hkbClipTriggerArray",
    "!hkbClipTriggerArray",
    finishLoadedObjecthkbClipTriggerArray,
    cleanupLoadedObjecthkbClipTriggerArray,
    getVtablehkbClipTriggerArray(),
    sizeof(hkbClipTriggerArray));
