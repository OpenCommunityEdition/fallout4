#include "havok/behavior/utilities/payload/camerashake/hkbcamerashakeeventpayload.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbCameraShakeEventPayloadClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPayloadClass;
extern const hkTypeInfo hkbCameraShakeEventPayloadTypeInfo;

static const hkDescriptionAttribute hkbCameraShakeEventPayload_amplitude_hkDescription = {"Amplitude of the camera shake"};
static const hkInternalCustomAttributes::Attribute hkbCameraShakeEventPayload_amplitude_AttributesList[] = {
    {"hk.Description", &hkbCameraShakeEventPayload_amplitude_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCameraShakeEventPayload_amplitude_Attributes = {hkbCameraShakeEventPayload_amplitude_AttributesList, 1};

static const hkDescriptionAttribute hkbCameraShakeEventPayload_halfLife_hkDescription = {"Half life of the camera shake in seconds"};
static const hkInternalCustomAttributes::Attribute hkbCameraShakeEventPayload_halfLife_AttributesList[] = {
    {"hk.Description", &hkbCameraShakeEventPayload_halfLife_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCameraShakeEventPayload_halfLife_Attributes = {hkbCameraShakeEventPayload_halfLife_AttributesList, 1};

static const hkInternalClassMember hkbCameraShakeEventPayloadClass_Members[] = {
    {"amplitude", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCameraShakeEventPayload, m_amplitude), &hkbCameraShakeEventPayload_amplitude_Attributes},
    {"halfLife", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCameraShakeEventPayload, m_halfLife), &hkbCameraShakeEventPayload_halfLife_Attributes},
};

namespace {
struct hkbCameraShakeEventPayload_DefaultStruct {
    int s_defaultOffsets[2];
    float m_amplitude;
    float m_halfLife;
};
const hkbCameraShakeEventPayload_DefaultStruct hkbCameraShakeEventPayload_Default = {
    {
        HK_OFFSET_OF(hkbCameraShakeEventPayload_DefaultStruct, m_amplitude), HK_OFFSET_OF(hkbCameraShakeEventPayload_DefaultStruct,
        m_halfLife)
    },
    1.0f,
    1.0f,
};
}  // namespace

const hkClass hkbCameraShakeEventPayloadClass(
    "hkbCameraShakeEventPayload",
    &hkbEventPayloadClass,
    sizeof(hkbCameraShakeEventPayload),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCameraShakeEventPayloadClass_Members),
    2,
    &hkbCameraShakeEventPayload_Default,
    0,
    0,
    0);

const hkClass &hkbCameraShakeEventPayload::staticClass() {
    return hkbCameraShakeEventPayloadClass;
}

static void finishLoadedObjecthkbCameraShakeEventPayload(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCameraShakeEventPayload(f);
}

static void cleanupLoadedObjecthkbCameraShakeEventPayload(void *p) {
    static_cast<hkbCameraShakeEventPayload *>(p)->~hkbCameraShakeEventPayload();
}

static const void *getVtablehkbCameraShakeEventPayload() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCameraShakeEventPayload)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCameraShakeEventPayload(f);
    return u.pointer;
}

const hkTypeInfo hkbCameraShakeEventPayloadTypeInfo(
    "hkbCameraShakeEventPayload",
    "!hkbCameraShakeEventPayload",
    finishLoadedObjecthkbCameraShakeEventPayload,
    cleanupLoadedObjecthkbCameraShakeEventPayload,
    getVtablehkbCameraShakeEventPayload(),
    sizeof(hkbCameraShakeEventPayload));
