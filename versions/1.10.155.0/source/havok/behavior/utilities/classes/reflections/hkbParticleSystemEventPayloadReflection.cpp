#include "havok/behavior/utilities/payload/particlesystem/hkbparticlesystemeventpayload.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbParticleSystemEventPayloadClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *hkbParticleSystemEventPayloadSystemTypeEnum;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbEventPayloadClass;
extern const hkTypeInfo hkbParticleSystemEventPayloadTypeInfo;

static const hkInternalClassEnumItem hkbParticleSystemEventPayloadSystemTypeEnumItems[] = {
    {0, "DEBRIS"},
    {1, "DUST"},
    {2, "EXPLOSION"},
    {3, "SMOKE"},
    {4, "SPARKS"},
};

static const hkInternalClassEnum hkbParticleSystemEventPayloadEnums[] = {
    {"SystemType", hkbParticleSystemEventPayloadSystemTypeEnumItems, 5, 0, 0},
};

const hkClassEnum *hkbParticleSystemEventPayloadSystemTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbParticleSystemEventPayloadEnums[0]);

static const hkDescriptionAttribute hkbParticleSystemEventPayload_type_hkDescription = {"What type of particle to spawn."};
static const hkInternalCustomAttributes::Attribute hkbParticleSystemEventPayload_type_AttributesList[] = {
    {"hk.Description", &hkbParticleSystemEventPayload_type_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbParticleSystemEventPayload_type_Attributes = {hkbParticleSystemEventPayload_type_AttributesList, 1};

static const hkbRoleAttribute hkbParticleSystemEventPayload_emitBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbParticleSystemEventPayload_emitBoneIndex_hkDescription = {"The bone the particle system should emit from"};
static const hkInternalCustomAttributes::Attribute hkbParticleSystemEventPayload_emitBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbParticleSystemEventPayload_emitBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbParticleSystemEventPayload_emitBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbParticleSystemEventPayload_emitBoneIndex_Attributes = {hkbParticleSystemEventPayload_emitBoneIndex_AttributesList, 2};

static const hkbRoleAttribute hkbParticleSystemEventPayload_offset_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbParticleSystemEventPayload_offset_hkDescription = {"Offset, in local space of the emitBone, to emit the particles from."};
static const hkInternalCustomAttributes::Attribute hkbParticleSystemEventPayload_offset_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbParticleSystemEventPayload_offset_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbParticleSystemEventPayload_offset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbParticleSystemEventPayload_offset_Attributes = {hkbParticleSystemEventPayload_offset_AttributesList, 2};

static const hkbRoleAttribute hkbParticleSystemEventPayload_direction_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbParticleSystemEventPayload_direction_hkDescription = {"Direction, in world space, where particles should emit from."};
static const hkInternalCustomAttributes::Attribute hkbParticleSystemEventPayload_direction_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbParticleSystemEventPayload_direction_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbParticleSystemEventPayload_direction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbParticleSystemEventPayload_direction_Attributes = {hkbParticleSystemEventPayload_direction_AttributesList, 2};

static const hkDescriptionAttribute hkbParticleSystemEventPayload_numParticles_hkDescription = {"Number of particles to emit."};
static const hkInternalCustomAttributes::Attribute hkbParticleSystemEventPayload_numParticles_AttributesList[] = {
    {"hk.Description", &hkbParticleSystemEventPayload_numParticles_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbParticleSystemEventPayload_numParticles_Attributes = {hkbParticleSystemEventPayload_numParticles_AttributesList, 1};

static const hkDescriptionAttribute hkbParticleSystemEventPayload_speed_hkDescription = {"Speed of the particles"};
static const hkInternalCustomAttributes::Attribute hkbParticleSystemEventPayload_speed_AttributesList[] = {
    {"hk.Description", &hkbParticleSystemEventPayload_speed_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbParticleSystemEventPayload_speed_Attributes = {hkbParticleSystemEventPayload_speed_AttributesList, 1};

static const hkInternalClassMember hkbParticleSystemEventPayloadClass_Members[] = {
    {"type", 0, hkbParticleSystemEventPayloadSystemTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkbParticleSystemEventPayload, m_type), &hkbParticleSystemEventPayload_type_Attributes},
    {"emitBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbParticleSystemEventPayload, m_emitBoneIndex), &hkbParticleSystemEventPayload_emitBoneIndex_Attributes},
    {"offset", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbParticleSystemEventPayload, m_offset), &hkbParticleSystemEventPayload_offset_Attributes},
    {"direction", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbParticleSystemEventPayload, m_direction), &hkbParticleSystemEventPayload_direction_Attributes},
    {"numParticles", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbParticleSystemEventPayload, m_numParticles), &hkbParticleSystemEventPayload_numParticles_Attributes},
    {"speed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbParticleSystemEventPayload, m_speed), &hkbParticleSystemEventPayload_speed_Attributes},
};

namespace {
struct hkbParticleSystemEventPayload_DefaultStruct {
    int s_defaultOffsets[6];
    unsigned char m_type;
    short m_emitBoneIndex;
    float m_offset[4];
    float m_direction[4];
    int m_numParticles;
    float m_speed;
};
const hkbParticleSystemEventPayload_DefaultStruct hkbParticleSystemEventPayload_Default = {
    {
        HK_OFFSET_OF(hkbParticleSystemEventPayload_DefaultStruct, m_type),
        HK_OFFSET_OF(hkbParticleSystemEventPayload_DefaultStruct, m_emitBoneIndex),
        HK_OFFSET_OF(hkbParticleSystemEventPayload_DefaultStruct, m_offset),
        HK_OFFSET_OF(hkbParticleSystemEventPayload_DefaultStruct, m_direction),
        HK_OFFSET_OF(hkbParticleSystemEventPayload_DefaultStruct, m_numParticles),
        HK_OFFSET_OF(hkbParticleSystemEventPayload_DefaultStruct, m_speed)
    },
    1,
    -1,
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    100,
    1.0f,
};
}  // namespace

const hkClass hkbParticleSystemEventPayloadClass(
    "hkbParticleSystemEventPayload",
    &hkbEventPayloadClass,
    sizeof(hkbParticleSystemEventPayload),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbParticleSystemEventPayloadEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbParticleSystemEventPayloadClass_Members),
    6,
    &hkbParticleSystemEventPayload_Default,
    0,
    0,
    0);

const hkClass &hkbParticleSystemEventPayload::staticClass() {
    return hkbParticleSystemEventPayloadClass;
}

static void finishLoadedObjecthkbParticleSystemEventPayload(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbParticleSystemEventPayload(f);
}

static void cleanupLoadedObjecthkbParticleSystemEventPayload(void *p) {
    static_cast<hkbParticleSystemEventPayload *>(p)->~hkbParticleSystemEventPayload();
}

static const void *getVtablehkbParticleSystemEventPayload() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbParticleSystemEventPayload)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbParticleSystemEventPayload(f);
    return u.pointer;
}

const hkTypeInfo hkbParticleSystemEventPayloadTypeInfo(
    "hkbParticleSystemEventPayload",
    "!hkbParticleSystemEventPayload",
    finishLoadedObjecthkbParticleSystemEventPayload,
    cleanupLoadedObjecthkbParticleSystemEventPayload,
    getVtablehkbParticleSystemEventPayload(),
    sizeof(hkbParticleSystemEventPayload));
