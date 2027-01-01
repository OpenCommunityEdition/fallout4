#include "havok/behavior/utilities/generator/listener/hkbposestoringgeneratoroutputlistener.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbPoseStoringGeneratorOutputListenerClass;
extern const hkClass hkbPoseStoringGeneratorOutputListenerStoredPoseClass;
extern const hkClass hkbNodeClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo;
extern const hkClass hkbGeneratorOutputListenerClass;
extern const hkTypeInfo hkbPoseStoringGeneratorOutputListenerTypeInfo;

static const hkInternalClassMember hkbPoseStoringGeneratorOutputListener_StoredPoseClass_Members[] = {
    {"node", &hkbNodeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbPoseStoringGeneratorOutputListener::StoredPose, m_node), 0},
    {"pose", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_QSTRANSFORM, 0, 0, HK_OFFSET_OF(hkbPoseStoringGeneratorOutputListener::StoredPose, m_pose), 0},
    {"worldFromModel", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseStoringGeneratorOutputListener::StoredPose, m_worldFromModel), 0},
    {"isPoseValid", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseStoringGeneratorOutputListener::StoredPose, m_isPoseValid), 0},
};

const hkClass hkbPoseStoringGeneratorOutputListenerStoredPoseClass(
    "hkbPoseStoringGeneratorOutputListenerStoredPose",
    &hkReferencedObjectClass,
    sizeof(hkbPoseStoringGeneratorOutputListener::StoredPose),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbPoseStoringGeneratorOutputListener_StoredPoseClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkbPoseStoringGeneratorOutputListener::StoredPose::staticClass() {
    return hkbPoseStoringGeneratorOutputListenerStoredPoseClass;
}

static void finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbPoseStoringGeneratorOutputListener::StoredPose(f);
}

static void cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose(void *p) {
    static_cast<hkbPoseStoringGeneratorOutputListener::StoredPose *>(p)->~StoredPose();
}

static const void *getVtablehkbPoseStoringGeneratorOutputListenerStoredPose() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbPoseStoringGeneratorOutputListener::StoredPose)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbPoseStoringGeneratorOutputListener::StoredPose(f);
    return u.pointer;
}

const hkTypeInfo hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo(
    "hkbPoseStoringGeneratorOutputListenerStoredPose",
    "!hkbPoseStoringGeneratorOutputListener::StoredPose",
    finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose,
    cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose,
    getVtablehkbPoseStoringGeneratorOutputListenerStoredPose(),
    sizeof(hkbPoseStoringGeneratorOutputListener::StoredPose));

const hkInternalClassMember hkbPoseStoringGeneratorOutputListener::Members[] = {
    {"storedPoses", &hkbPoseStoringGeneratorOutputListenerStoredPoseClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbPoseStoringGeneratorOutputListener, m_storedPoses), 0},
    {"dirty", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbPoseStoringGeneratorOutputListener, m_dirty), 0},
    {"nodeToIndexMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbPoseStoringGeneratorOutputListener, m_nodeToIndexMap), 0},
};

const hkClass hkbPoseStoringGeneratorOutputListenerClass(
    "hkbPoseStoringGeneratorOutputListener",
    &hkbGeneratorOutputListenerClass,
    sizeof(hkbPoseStoringGeneratorOutputListener),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbPoseStoringGeneratorOutputListener::Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkbPoseStoringGeneratorOutputListener::staticClass() {
    return hkbPoseStoringGeneratorOutputListenerClass;
}

static void cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener(void *p) {
    static_cast<hkbPoseStoringGeneratorOutputListener *>(p)->~hkbPoseStoringGeneratorOutputListener();
}

static const void *getVtablehkbPoseStoringGeneratorOutputListener() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbPoseStoringGeneratorOutputListener)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbPoseStoringGeneratorOutputListener(f);
    return u.pointer;
}

static void finishLoadedObjecthkbPoseStoringGeneratorOutputListener(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbPoseStoringGeneratorOutputListener(f);
}

const hkTypeInfo hkbPoseStoringGeneratorOutputListenerTypeInfo(
    "hkbPoseStoringGeneratorOutputListener",
    "!hkbPoseStoringGeneratorOutputListener",
    finishLoadedObjecthkbPoseStoringGeneratorOutputListener,
    cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener,
    getVtablehkbPoseStoringGeneratorOutputListener(),
    sizeof(hkbPoseStoringGeneratorOutputListener));
