#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"

extern const hkClass hkbHandleClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkLocalFrameClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkbCharacterClass;
extern const hkTypeInfo hkbHandleTypeInfo;

static const hkDescriptionAttribute hkbHandle_frame_hkDescription = {"A local frame attached to m_rigidBody or the animation skeleton of m_character. This can be null if there is no local frame."};
static const hkInternalCustomAttributes::Attribute hkbHandle_frame_AttributesList[] = {
    {"hk.Description", &hkbHandle_frame_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandle_frame_Attributes = {hkbHandle_frame_AttributesList, 1};

static const hkDescriptionAttribute hkbHandle_rigidBody_hkDescription = {"The rigid body that m_frame is attached to, or that is itself the handle.  This can be null if there is no rigid body."};
static const hkInternalCustomAttributes::Attribute hkbHandle_rigidBody_AttributesList[] = {
    {"hk.Description", &hkbHandle_rigidBody_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandle_rigidBody_Attributes = {hkbHandle_rigidBody_AttributesList, 1};

static const hkDescriptionAttribute hkbHandle_character_hkDescription = {"The character that the local frame is attached to, or that is itself the handle.  This can be null if there is no character."};
static const hkInternalCustomAttributes::Attribute hkbHandle_character_AttributesList[] = {
    {"hk.Description", &hkbHandle_character_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandle_character_Attributes = {hkbHandle_character_AttributesList, 1};

static const hkDescriptionAttribute hkbHandle_animationBoneIndex_hkDescription = {"The animation bone that the local frame is attached to, if there is one."};
static const hkInternalCustomAttributes::Attribute hkbHandle_animationBoneIndex_AttributesList[] = {
    {"hk.Description", &hkbHandle_animationBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandle_animationBoneIndex_Attributes = {hkbHandle_animationBoneIndex_AttributesList, 1};

static const hkInternalClassMember hkbHandleClass_Members[] = {
    {"frame", &hkLocalFrameClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbHandle, m_frame), &hkbHandle_frame_Attributes},
    {"rigidBody", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbHandle, m_rigidBody), &hkbHandle_rigidBody_Attributes},
    {"character", &hkbCharacterClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbHandle, m_character), &hkbHandle_character_Attributes},
    {"animationBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandle, m_animationBoneIndex), &hkbHandle_animationBoneIndex_Attributes},
};

namespace {
struct hkbHandle_DefaultStruct {
    int s_defaultOffsets[4];
    short m_animationBoneIndex;
};
const hkbHandle_DefaultStruct hkbHandle_Default = {
    {-2, -2, -2, HK_OFFSET_OF(hkbHandle_DefaultStruct, m_animationBoneIndex)},
    -1,
};
}  // namespace

const hkClass hkbHandleClass(
    "hkbHandle",
    &hkReferencedObjectClass,
    sizeof(hkbHandle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbHandleClass_Members),
    4,
    &hkbHandle_Default,
    0,
    0,
    2);

const hkClass &hkbHandle::staticClass() {
    return hkbHandleClass;
}

static void finishLoadedObjecthkbHandle(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbHandle(f);
}

static void cleanupLoadedObjecthkbHandle(void *p) {
    static_cast<hkbHandle *>(p)->~hkbHandle();
}

static const void *getVtablehkbHandle() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbHandle)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbHandle(f);
    return u.pointer;
}

const hkTypeInfo hkbHandleTypeInfo(
    "hkbHandle",
    "!hkbHandle",
    finishLoadedObjecthkbHandle,
    cleanupLoadedObjecthkbHandle,
    getVtablehkbHandle(),
    sizeof(hkbHandle));
