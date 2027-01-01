#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"

extern const hkClass hkbCharacterClass;
extern const hkClass hkbCharacterSetupClass;
extern const hkClass hkbBehaviorGraphClass;
extern const hkClass hkbProjectDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbCharacterTypeInfo;

static const hkInternalClassEnumItem hkbCharacterCapabilityTypesEnumItems[] = {
    {1, "FULL_POSE"},
    {2, "MIRRORING"},
    {4, "DOCKING"},
    {8, "HAND_IK"},
    {16, "CHARACTER_CONTROL"},
    {32, "RAGDOLL"},
    {64, "FOOT_IK"},
    {128, "AI_CONTROL"},
    {7, "BASIC_CAPABILITIES"},
    {120, "PHYSICS_CAPABILITIES"},
    {127, "STANDARD_CAPABILITIES"},
};

static const hkInternalClassEnum hkbCharacterEnums[] = {
    {"CapabilityTypes", hkbCharacterCapabilityTypesEnumItems, 11, 0, 0},
};

const hkClassEnum *hkbCharacterCapabilityTypesEnum = reinterpret_cast<const hkClassEnum *>(&hkbCharacterEnums[0]);

const hkInternalClassMember hkbCharacter::Members[] = {
    {"nearbyCharacters", &hkbCharacterClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbCharacter, m_nearbyCharacters), 0},
    {"userData", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacter, m_userData), 0},
    {"currentLod", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacter, m_currentLod), 0},
    {"numTracksInLod", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_numTracksInLod), 0},
    {"generatorOutput", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_generatorOutput), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacter, m_name), 0},
    {"ragdollDriver", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_ragdollDriver), 0},
    {"ragdollInterface", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_ragdollInterface), 0},
    {"characterControllerDriver", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_characterControllerDriver), 0},
    {"footIkDriver", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_footIkDriver), 0},
    {"handIkDriver", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_handIkDriver), 0},
    {"dockingDriver", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_dockingDriver), 0},
    {"aiControlDriver", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_aiControlDriver), 0},
    {"setup", &hkbCharacterSetupClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacter, m_setup), 0},
    {"behaviorGraph", &hkbBehaviorGraphClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacter, m_behaviorGraph), 0},
    {"projectData", &hkbProjectDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacter, m_projectData), 0},
    {"animationBindingSet", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_animationBindingSet), 0},
    {"spatialQueryInterface", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_spatialQueryInterface), 0},
    {"world", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED | hkClassMember::NOT_OWNED, HK_OFFSET_OF(hkbCharacter, m_world), 0},
    {"boneAttachments", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_boneAttachments), 0},
    {"eventQueue", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_eventQueue), 0},
    {"characterLuaState", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_characterLuaState), 0},
    {"assetManager", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbCharacter, m_assetManager), 0},
    {"capabilities", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacter, m_capabilities), 0},
    {"effectiveCapabilities", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacter, m_effectiveCapabilities), 0},
};

const hkClass hkbCharacterClass(
    "hkbCharacter",
    &hkReferencedObjectClass,
    sizeof(hkbCharacter),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbCharacterEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbCharacter::Members),
    25,
    0,
    0,
    0,
    4);

const hkClass &hkbCharacter::staticClass() {
    return hkbCharacterClass;
}

static void finishLoadedObjecthkbCharacter(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacter(f);
}

static void cleanupLoadedObjecthkbCharacter(void *p) {
    static_cast<hkbCharacter *>(p)->~hkbCharacter();
}

static const void *getVtablehkbCharacter() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCharacter)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCharacter(f);
    return u.pointer;
}

const hkTypeInfo hkbCharacterTypeInfo(
    "hkbCharacter",
    "!hkbCharacter",
    finishLoadedObjecthkbCharacter,
    cleanupLoadedObjecthkbCharacter,
    getVtablehkbCharacter(),
    sizeof(hkbCharacter));
