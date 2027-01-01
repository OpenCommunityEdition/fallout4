#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"

extern const hkClass hkbEventBaseClass;
extern const hkClass hkbEventClass;
extern const hkClass hkbEventPropertyClass;
extern const hkTypeInfo hkbEventTypeInfo;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbEventPayloadClass;
extern const hkTypeInfo hkbEventBaseTypeInfo;
extern const hkTypeInfo hkbEventPropertyTypeInfo;

const hkInternalClassMember hkbEvent::Members[] = {
    {"sender", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbEvent, m_sender), 0},
};

const hkClass hkbEventClass(
    "hkbEvent",
    &hkbEventBaseClass,
    sizeof(hkbEvent),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEvent::Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkbEvent::staticClass() {
    return hkbEventClass;
}

static void finishLoadedObjecthkbEvent(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEvent(f);
}

static void cleanupLoadedObjecthkbEvent(void *p) {
    static_cast<hkbEvent *>(p)->~hkbEvent();
}

const hkTypeInfo hkbEventTypeInfo(
    "hkbEvent",
    "!hkbEvent",
    finishLoadedObjecthkbEvent,
    cleanupLoadedObjecthkbEvent,
    0,
    sizeof(hkbEvent));

static const hkInternalClassEnumItem hkbEventBaseSystemEventIdsEnumItems[] = {
    {-1, "EVENT_ID_NULL"},
};

static const hkInternalClassEnum hkbEventBaseEnums[] = {
    {"SystemEventIds", hkbEventBaseSystemEventIdsEnumItems, 1, 0, 0},
};

const hkClassEnum *hkbEventBaseSystemEventIdsEnum = reinterpret_cast<const hkClassEnum *>(&hkbEventBaseEnums[0]);

static const hkbRoleAttribute hkbEventBase_id_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkInternalCustomAttributes::Attribute hkbEventBase_id_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEventBase_id_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbEventBase_id_Attributes = {hkbEventBase_id_AttributesList, 1};

static const hkInternalClassMember hkbEventBaseClass_Members[] = {
    {"id", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventBase, m_id), &hkbEventBase_id_Attributes},
    {"payload", &hkbEventPayloadClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbEventBase, m_payload), 0},
};

namespace {
struct hkbEventBase_DefaultStruct {
    int s_defaultOffsets[2];
    int m_id;
};
const hkbEventBase_DefaultStruct hkbEventBase_Default = {
    {HK_OFFSET_OF(hkbEventBase_DefaultStruct, m_id), -1},
    -1,
};
}  // namespace

const hkClass hkbEventBaseClass(
    "hkbEventBase",
    0,
    sizeof(hkbEventBase),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbEventBaseEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbEventBaseClass_Members),
    2,
    &hkbEventBase_Default,
    0,
    0,
    0);

const hkClass &hkbEventBase::staticClass() {
    return hkbEventBaseClass;
}

static void finishLoadedObjecthkbEventBase(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventBase(f);
}

static void cleanupLoadedObjecthkbEventBase(void *p) {
    static_cast<hkbEventBase *>(p)->~hkbEventBase();
}

const hkTypeInfo hkbEventBaseTypeInfo(
    "hkbEventBase",
    "!hkbEventBase",
    finishLoadedObjecthkbEventBase,
    cleanupLoadedObjecthkbEventBase,
    0,
    sizeof(hkbEventBase));

const hkClass hkbEventPropertyClass(
    "hkbEventProperty",
    &hkbEventBaseClass,
    sizeof(hkbEventProperty),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    1);

const hkClass &hkbEventProperty::staticClass() {
    return hkbEventPropertyClass;
}

static void finishLoadedObjecthkbEventProperty(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventProperty(f);
}

static void cleanupLoadedObjecthkbEventProperty(void *p) {
    static_cast<hkbEventProperty *>(p)->~hkbEventProperty();
}

const hkTypeInfo hkbEventPropertyTypeInfo(
    "hkbEventProperty",
    "!hkbEventProperty",
    finishLoadedObjecthkbEventProperty,
    cleanupLoadedObjecthkbEventProperty,
    0,
    sizeof(hkbEventProperty));
