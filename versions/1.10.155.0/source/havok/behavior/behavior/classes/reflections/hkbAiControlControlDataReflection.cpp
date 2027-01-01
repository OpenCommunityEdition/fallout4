#include "havok/behavior/behavior/modifier/aicontrol/hkbaicontrolcontroldata.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbAiControlControlDataBlendableClass;
extern const hkClass hkbAiControlControlDataNonBlendableClass;
extern const hkClass hkbAiControlControlDataClass;
extern const hkTypeInfo hkbAiControlControlDataTypeInfo;
extern const hkTypeInfo hkbAiControlControlDataBlendableTypeInfo;
extern const hkTypeInfo hkbAiControlControlDataNonBlendableTypeInfo;

static const hkInternalClassMember hkbAiControlControlDataClass_Members[] = {
    {"blendable", &hkbAiControlControlDataBlendableClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAiControlControlData, m_blendable), 0},
    {"nonBlendable", &hkbAiControlControlDataNonBlendableClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAiControlControlData, m_nonBlendable), 0},
};

const hkClass hkbAiControlControlDataClass(
    "hkbAiControlControlData",
    0,
    sizeof(hkbAiControlControlData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAiControlControlDataClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbAiControlControlData::staticClass() {
    return hkbAiControlControlDataClass;
}

static void finishLoadedObjecthkbAiControlControlData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAiControlControlData(f);
}

static void cleanupLoadedObjecthkbAiControlControlData(void *p) {
    static_cast<hkbAiControlControlData *>(p)->~hkbAiControlControlData();
}

const hkTypeInfo hkbAiControlControlDataTypeInfo(
    "hkbAiControlControlData",
    "!hkbAiControlControlData",
    finishLoadedObjecthkbAiControlControlData,
    cleanupLoadedObjecthkbAiControlControlData,
    0,
    sizeof(hkbAiControlControlData));

static const hkInternalClassMember hkbAiControlControlDataBlendableClass_Members[] = {
    {"desiredSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAiControlControlDataBlendable, m_desiredSpeed), 0},
    {"maximumSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAiControlControlDataBlendable, m_maximumSpeed), 0},
};

namespace {
struct hkbAiControlControlDataBlendable_DefaultStruct {
    int s_defaultOffsets[2];
    float m_desiredSpeed;
    float m_maximumSpeed;
};
const hkbAiControlControlDataBlendable_DefaultStruct hkbAiControlControlDataBlendable_Default = {
    {
        HK_OFFSET_OF(hkbAiControlControlDataBlendable_DefaultStruct, m_desiredSpeed),
        HK_OFFSET_OF(hkbAiControlControlDataBlendable_DefaultStruct, m_maximumSpeed)
    },
    5.0f,
    5.0f,
};
}  // namespace

const hkClass hkbAiControlControlDataBlendableClass(
    "hkbAiControlControlDataBlendable",
    0,
    sizeof(hkbAiControlControlDataBlendable),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAiControlControlDataBlendableClass_Members),
    2,
    &hkbAiControlControlDataBlendable_Default,
    0,
    0,
    0);

const hkClass &hkbAiControlControlDataBlendable::staticClass() {
    return hkbAiControlControlDataBlendableClass;
}

static void finishLoadedObjecthkbAiControlControlDataBlendable(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAiControlControlDataBlendable(f);
}

static void cleanupLoadedObjecthkbAiControlControlDataBlendable(void *p) {
    static_cast<hkbAiControlControlDataBlendable *>(p)->~hkbAiControlControlDataBlendable();
}

const hkTypeInfo hkbAiControlControlDataBlendableTypeInfo(
    "hkbAiControlControlDataBlendable",
    "!hkbAiControlControlDataBlendable",
    finishLoadedObjecthkbAiControlControlDataBlendable,
    cleanupLoadedObjecthkbAiControlControlDataBlendable,
    0,
    sizeof(hkbAiControlControlDataBlendable));

static const hkInternalClassMember hkbAiControlControlDataNonBlendableClass_Members[] = {
    {"canControl", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAiControlControlDataNonBlendable, m_canControl), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 3, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbAiControlControlDataNonBlendable, m_padding), 0},
};

namespace {
struct hkbAiControlControlDataNonBlendable_DefaultStruct {
    int s_defaultOffsets[2];
    signed char m_canControl;
};
const hkbAiControlControlDataNonBlendable_DefaultStruct hkbAiControlControlDataNonBlendable_Default = {
    {HK_OFFSET_OF(hkbAiControlControlDataNonBlendable_DefaultStruct, m_canControl), -1},
    1,
};
}  // namespace

const hkClass hkbAiControlControlDataNonBlendableClass(
    "hkbAiControlControlDataNonBlendable",
    0,
    sizeof(hkbAiControlControlDataNonBlendable),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAiControlControlDataNonBlendableClass_Members),
    2,
    &hkbAiControlControlDataNonBlendable_Default,
    0,
    0,
    0);

const hkClass &hkbAiControlControlDataNonBlendable::staticClass() {
    return hkbAiControlControlDataNonBlendableClass;
}

static void finishLoadedObjecthkbAiControlControlDataNonBlendable(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAiControlControlDataNonBlendable(f);
}

static void cleanupLoadedObjecthkbAiControlControlDataNonBlendable(void *p) {
    static_cast<hkbAiControlControlDataNonBlendable *>(p)->~hkbAiControlControlDataNonBlendable();
}

const hkTypeInfo hkbAiControlControlDataNonBlendableTypeInfo(
    "hkbAiControlControlDataNonBlendable",
    "!hkbAiControlControlDataNonBlendable",
    finishLoadedObjecthkbAiControlControlDataNonBlendable,
    cleanupLoadedObjecthkbAiControlControlDataNonBlendable,
    0,
    sizeof(hkbAiControlControlDataNonBlendable));
