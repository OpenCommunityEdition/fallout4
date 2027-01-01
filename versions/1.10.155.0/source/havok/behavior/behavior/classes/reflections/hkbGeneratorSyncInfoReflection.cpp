#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"

extern const hkClass hkbGeneratorSyncInfoClass;
extern const hkClass hkbGeneratorSyncInfoSyncPointClass;
extern const hkClass hkbGeneratorSyncInfoActiveIntervalClass;
extern const hkClass hkbReferencedGeneratorSyncInfoClass;
extern const hkTypeInfo hkbGeneratorSyncInfoSyncPointTypeInfo;
extern const hkTypeInfo hkbGeneratorSyncInfoActiveIntervalTypeInfo;
extern const hkTypeInfo hkbGeneratorSyncInfoTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbReferencedGeneratorSyncInfoTypeInfo;

static const hkInternalClassMember hkbGeneratorSyncInfo_SyncPointClass_Members[] = {
    {"id", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo::SyncPoint, m_id), 0},
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo::SyncPoint, m_time), 0},
};

const hkClass hkbGeneratorSyncInfoSyncPointClass(
    "hkbGeneratorSyncInfoSyncPoint",
    0,
    sizeof(hkbGeneratorSyncInfo::SyncPoint),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGeneratorSyncInfo_SyncPointClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbGeneratorSyncInfo::SyncPoint::staticClass() {
    return hkbGeneratorSyncInfoSyncPointClass;
}

static void cleanupLoadedObjecthkbGeneratorSyncInfoSyncPoint(void *p) {
    static_cast<hkbGeneratorSyncInfo::SyncPoint *>(p)->~SyncPoint();
}

const hkTypeInfo hkbGeneratorSyncInfoSyncPointTypeInfo(
    "hkbGeneratorSyncInfoSyncPoint",
    "!hkbGeneratorSyncInfo::SyncPoint",
    0,
    cleanupLoadedObjecthkbGeneratorSyncInfoSyncPoint,
    0,
    sizeof(hkbGeneratorSyncInfo::SyncPoint));

static const hkInternalClassMember hkbGeneratorSyncInfo_ActiveIntervalClass_Members[] = {
    {"syncPoints", &hkbGeneratorSyncInfoSyncPointClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo::ActiveInterval, m_syncPoints), 0},
    {"fraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo::ActiveInterval, m_fraction), 0},
};

const hkClass hkbGeneratorSyncInfoActiveIntervalClass(
    "hkbGeneratorSyncInfoActiveInterval",
    0,
    sizeof(hkbGeneratorSyncInfo::ActiveInterval),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGeneratorSyncInfo_ActiveIntervalClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbGeneratorSyncInfo::ActiveInterval::staticClass() {
    return hkbGeneratorSyncInfoActiveIntervalClass;
}

static void finishLoadedObjecthkbGeneratorSyncInfoActiveInterval(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGeneratorSyncInfo::ActiveInterval(f);
}

static void cleanupLoadedObjecthkbGeneratorSyncInfoActiveInterval(void *p) {
    static_cast<hkbGeneratorSyncInfo::ActiveInterval *>(p)->~ActiveInterval();
}

const hkTypeInfo hkbGeneratorSyncInfoActiveIntervalTypeInfo(
    "hkbGeneratorSyncInfoActiveInterval",
    "!hkbGeneratorSyncInfo::ActiveInterval",
    finishLoadedObjecthkbGeneratorSyncInfoActiveInterval,
    cleanupLoadedObjecthkbGeneratorSyncInfoActiveInterval,
    0,
    sizeof(hkbGeneratorSyncInfo::ActiveInterval));

static const hkInternalClassMember hkbGeneratorSyncInfoClass_Members[] = {
    {"syncPoints", &hkbGeneratorSyncInfoSyncPointClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo, m_syncPoints), 0},
    {"duration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo, m_duration), 0},
    {"localTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo, m_localTime), 0},
    {"playbackSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo, m_playbackSpeed), 0},
    {"numSyncPoints", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo, m_numSyncPoints), 0},
    {"isCyclic", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo, m_isCyclic), 0},
    {"isMirrored", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo, m_isMirrored), 0},
    {"isAdditive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo, m_isAdditive), 0},
    {"activeInterval", &hkbGeneratorSyncInfoActiveIntervalClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo, m_activeInterval), 0},
    {"nativePlaybackSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorSyncInfo, m_nativePlaybackSpeed), 0},
};

const hkClass hkbGeneratorSyncInfoClass(
    "hkbGeneratorSyncInfo",
    0,
    168,
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGeneratorSyncInfoClass_Members),
    10,
    0,
    0,
    0,
    1);

const hkClass &hkbGeneratorSyncInfo::staticClass() {
    return hkbGeneratorSyncInfoClass;
}

static void finishLoadedObjecthkbGeneratorSyncInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGeneratorSyncInfo(f);
}

static void cleanupLoadedObjecthkbGeneratorSyncInfo(void *p) {
    static_cast<hkbGeneratorSyncInfo *>(p)->~hkbGeneratorSyncInfo();
}

const hkTypeInfo hkbGeneratorSyncInfoTypeInfo(
    "hkbGeneratorSyncInfo",
    "!hkbGeneratorSyncInfo",
    finishLoadedObjecthkbGeneratorSyncInfo,
    cleanupLoadedObjecthkbGeneratorSyncInfo,
    0,
    sizeof(hkbGeneratorSyncInfo));

static const hkInternalClassMember hkbReferencedGeneratorSyncInfoClass_Members[] = {
    {"syncInfo", &hkbGeneratorSyncInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbReferencedGeneratorSyncInfo, m_syncInfo), 0},
};

const hkClass hkbReferencedGeneratorSyncInfoClass(
    "hkbReferencedGeneratorSyncInfo",
    &hkReferencedObjectClass,
    sizeof(hkbReferencedGeneratorSyncInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbReferencedGeneratorSyncInfoClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbReferencedGeneratorSyncInfo::staticClass() {
    return hkbReferencedGeneratorSyncInfoClass;
}

static void finishLoadedObjecthkbReferencedGeneratorSyncInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbReferencedGeneratorSyncInfo(f);
}

static void cleanupLoadedObjecthkbReferencedGeneratorSyncInfo(void *p) {
    static_cast<hkbReferencedGeneratorSyncInfo *>(p)->~hkbReferencedGeneratorSyncInfo();
}

static const void *getVtablehkbReferencedGeneratorSyncInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbReferencedGeneratorSyncInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbReferencedGeneratorSyncInfo(f);
    return u.pointer;
}

const hkTypeInfo hkbReferencedGeneratorSyncInfoTypeInfo(
    "hkbReferencedGeneratorSyncInfo",
    "!hkbReferencedGeneratorSyncInfo",
    finishLoadedObjecthkbReferencedGeneratorSyncInfo,
    cleanupLoadedObjecthkbReferencedGeneratorSyncInfo,
    getVtablehkbReferencedGeneratorSyncInfo(),
    sizeof(hkbReferencedGeneratorSyncInfo));
