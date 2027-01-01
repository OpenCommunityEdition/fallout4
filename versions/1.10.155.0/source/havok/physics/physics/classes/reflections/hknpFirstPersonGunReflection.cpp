#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpfirstpersongun.h"

extern const hkClass hknpFirstPersonGunClass;
extern const hkClass hkUiAttributeClass;
extern const hkClassEnum *hknpFirstPersonGunKeyboardKeyEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpFirstPersonGunTypeInfo;

static const hkInternalClassEnumItem hknpFirstPersonGunTypeEnumItems[] = {
    {0, "WEAPON_TYPE_INVALID"},
    {1, "WEAPON_TYPE_BALLGUN"},
    {2, "WEAPON_TYPE_GRENADEGUN"},
    {3, "WEAPON_TYPE_GRAVITYGUN"},
    {4, "WEAPON_TYPE_MOUNTEDBALLGUN"},
    {5, "WEAPON_TYPE_TWEAKERGUN"},
    {6, "WEAPON_TYPE_MISSILEGUN"},
    {7, "WEAPON_TYPE_RAYCASTGUN"},
    {8, "WEAPON_TYPE_SPHEREGUN"},
    {9, "WEAPON_TYPE_STICKYGUN"},
    {10, "WEAPON_TYPE_NUM_TYPES"},
};

static const hkInternalClassEnumItem hknpFirstPersonGunKeyboardKeyEnumItems[] = {
    {112, "KEY_F1"},
    {113, "KEY_F2"},
    {114, "KEY_F3"},
    {115, "KEY_F4"},
    {116, "KEY_F5"},
    {117, "KEY_F6"},
    {118, "KEY_F7"},
    {119, "KEY_F8"},
    {120, "KEY_F9"},
    {121, "KEY_F10"},
    {122, "KEY_F11"},
    {123, "KEY_F12"},
};

static const hkInternalClassEnum hknpFirstPersonGunEnums[] = {
    {"Type", hknpFirstPersonGunTypeEnumItems, 11, 0, 0},
    {"KeyboardKey", hknpFirstPersonGunKeyboardKeyEnumItems, 12, 0, 0},
};

const hkClassEnum *hknpFirstPersonGunTypeEnum = reinterpret_cast<const hkClassEnum *>(&hknpFirstPersonGunEnums[0]);
const hkClassEnum *hknpFirstPersonGunKeyboardKeyEnum = reinterpret_cast<const hkClassEnum *>(&hknpFirstPersonGunEnums[1]);

static const hkUiAttribute hknpFirstPersonGun_name_hkUi = {false, true, hkUiAttribute::NONE, "", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpFirstPersonGun_name_AttributesList[] = {
    {"hk.Ui", &hknpFirstPersonGun_name_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpFirstPersonGun_name_Attributes = {hknpFirstPersonGun_name_AttributesList, 1};

static const hkUiAttribute hknpFirstPersonGun_keyboardKey_hkUi = {true, true, hkUiAttribute::NONE, "", "", "", false, false, false};
static const hkInternalCustomAttributes::Attribute hknpFirstPersonGun_keyboardKey_AttributesList[] = {
    {"hk.Ui", &hknpFirstPersonGun_keyboardKey_hkUi, &hkUiAttributeClass},
};
static const hkInternalCustomAttributes hknpFirstPersonGun_keyboardKey_Attributes = {hknpFirstPersonGun_keyboardKey_AttributesList, 1};

static const hkInternalClassMember hknpFirstPersonGunClass_Members[] = {
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpFirstPersonGun, m_type), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpFirstPersonGun, m_name), &hknpFirstPersonGun_name_Attributes},
    {"keyboardKey", 0, hknpFirstPersonGunKeyboardKeyEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpFirstPersonGun, m_keyboardKey), &hknpFirstPersonGun_keyboardKey_Attributes},
    {"listeners", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpFirstPersonGun, m_listeners), 0},
    {"collisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpFirstPersonGun, m_collisionFilterInfo), 0},
};

namespace {
struct hknpFirstPersonGun_DefaultStruct {
    int s_defaultOffsets[5];
    const char * m_name;
    unsigned char m_keyboardKey;
};
const hknpFirstPersonGun_DefaultStruct hknpFirstPersonGun_Default = {
    {-1, HK_OFFSET_OF(hknpFirstPersonGun_DefaultStruct, m_name), HK_OFFSET_OF(hknpFirstPersonGun_DefaultStruct, m_keyboardKey), -1, -1},
    "",
    113,
};
}  // namespace

const hkClass hknpFirstPersonGunClass(
    "hknpFirstPersonGun",
    &hkReferencedObjectClass,
    sizeof(hknpFirstPersonGun),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpFirstPersonGunEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hknpFirstPersonGunClass_Members),
    5,
    &hknpFirstPersonGun_Default,
    0,
    0,
    0);

const hkClass &hknpFirstPersonGun::staticClass() {
    return hknpFirstPersonGunClass;
}

static void finishLoadedObjecthknpFirstPersonGun(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpFirstPersonGun(f);
}

static void cleanupLoadedObjecthknpFirstPersonGun(void *p) {
    static_cast<hknpFirstPersonGun *>(p)->~hknpFirstPersonGun();
}

static const void *getVtablehknpFirstPersonGun() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpFirstPersonGun)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpFirstPersonGun(f);
    return u.pointer;
}

const hkTypeInfo hknpFirstPersonGunTypeInfo(
    "hknpFirstPersonGun",
    "!hknpFirstPersonGun",
    finishLoadedObjecthknpFirstPersonGun,
    cleanupLoadedObjecthknpFirstPersonGun,
    getVtablehknpFirstPersonGun(),
    sizeof(hknpFirstPersonGun));
