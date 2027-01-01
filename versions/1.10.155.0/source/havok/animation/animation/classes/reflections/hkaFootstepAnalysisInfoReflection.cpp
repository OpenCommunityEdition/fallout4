#include "havok/animation/animation/motionanalysis/hkafootstepanalysisinfo.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkaFootstepAnalysisInfoClass;
extern const hkClass hkaFootstepAnalysisInfoContainerClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkaFootstepAnalysisInfoTypeInfo;
extern const hkTypeInfo hkaFootstepAnalysisInfoContainerTypeInfo;

static const hkInternalClassMember hkaFootstepAnalysisInfoClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_CHAR, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_name), 0},
    {"nameStrike", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_CHAR, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_nameStrike), 0},
    {"nameLift", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_CHAR, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_nameLift), 0},
    {"nameLock", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_CHAR, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_nameLock), 0},
    {"nameUnlock", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_CHAR, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_nameUnlock), 0},
    {"minPos", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_minPos), 0},
    {"maxPos", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_maxPos), 0},
    {"minVel", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_minVel), 0},
    {"maxVel", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_maxVel), 0},
    {"allBonesDown", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_allBonesDown), 0},
    {"anyBonesDown", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_anyBonesDown), 0},
    {"posTol", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_posTol), 0},
    {"velTol", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_velTol), 0},
    {"duration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfo, m_duration), 0},
};

const hkClass hkaFootstepAnalysisInfoClass(
    "hkaFootstepAnalysisInfo",
    &hkReferencedObjectClass,
    sizeof(hkaFootstepAnalysisInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaFootstepAnalysisInfoClass_Members),
    14,
    0,
    0,
    0,
    1);

const hkClass &hkaFootstepAnalysisInfo::staticClass() {
    return hkaFootstepAnalysisInfoClass;
}

static void finishLoadedObjecthkaFootstepAnalysisInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaFootstepAnalysisInfo(f);
}

static void cleanupLoadedObjecthkaFootstepAnalysisInfo(void *p) {
    static_cast<hkaFootstepAnalysisInfo *>(p)->~hkaFootstepAnalysisInfo();
}

static const void *getVtablehkaFootstepAnalysisInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaFootstepAnalysisInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaFootstepAnalysisInfo(f);
    return u.pointer;
}

const hkTypeInfo hkaFootstepAnalysisInfoTypeInfo(
    "hkaFootstepAnalysisInfo",
    "!hkaFootstepAnalysisInfo",
    finishLoadedObjecthkaFootstepAnalysisInfo,
    cleanupLoadedObjecthkaFootstepAnalysisInfo,
    getVtablehkaFootstepAnalysisInfo(),
    sizeof(hkaFootstepAnalysisInfo));

static const hkInternalClassMember hkaFootstepAnalysisInfoContainerClass_Members[] = {
    {"previewInfo", &hkaFootstepAnalysisInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkaFootstepAnalysisInfoContainer, m_previewInfo), 0},
};

const hkClass hkaFootstepAnalysisInfoContainerClass(
    "hkaFootstepAnalysisInfoContainer",
    &hkReferencedObjectClass,
    sizeof(hkaFootstepAnalysisInfoContainer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaFootstepAnalysisInfoContainerClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkaFootstepAnalysisInfoContainer::staticClass() {
    return hkaFootstepAnalysisInfoContainerClass;
}

static void finishLoadedObjecthkaFootstepAnalysisInfoContainer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaFootstepAnalysisInfoContainer(f);
}

static void cleanupLoadedObjecthkaFootstepAnalysisInfoContainer(void *p) {
    static_cast<hkaFootstepAnalysisInfoContainer *>(p)->~hkaFootstepAnalysisInfoContainer();
}

static const void *getVtablehkaFootstepAnalysisInfoContainer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaFootstepAnalysisInfoContainer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaFootstepAnalysisInfoContainer(f);
    return u.pointer;
}

const hkTypeInfo hkaFootstepAnalysisInfoContainerTypeInfo(
    "hkaFootstepAnalysisInfoContainer",
    "!hkaFootstepAnalysisInfoContainer",
    finishLoadedObjecthkaFootstepAnalysisInfoContainer,
    cleanupLoadedObjecthkaFootstepAnalysisInfoContainer,
    getVtablehkaFootstepAnalysisInfoContainer(),
    sizeof(hkaFootstepAnalysisInfoContainer));
