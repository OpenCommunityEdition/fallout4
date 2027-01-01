#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/tyremarks/hknptyremarksinfo.h"

extern const hkClass hknpTyremarkPointClass;
extern const hkClass hknpTyremarksInfoClass;
extern const hkClass hknpTyremarksWheelClass;
extern const hkTypeInfo hknpTyremarkPointTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpTyremarksInfoTypeInfo;
extern const hkTypeInfo hknpTyremarksWheelTypeInfo;

static const hkInternalClassMember hknpTyremarkPointClass_Members[] = {
    {"pointLeft", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpTyremarkPoint, m_pointLeft), 0},
    {"pointRight", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpTyremarkPoint, m_pointRight), 0},
};

const hkClass hknpTyremarkPointClass(
    "hknpTyremarkPoint",
    0,
    sizeof(hknpTyremarkPoint),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpTyremarkPointClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpTyremarkPoint::staticClass() {
    return hknpTyremarkPointClass;
}

static void finishLoadedObjecthknpTyremarkPoint(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpTyremarkPoint(f);
}

static void cleanupLoadedObjecthknpTyremarkPoint(void *p) {
    static_cast<hknpTyremarkPoint *>(p)->~hknpTyremarkPoint();
}

const hkTypeInfo hknpTyremarkPointTypeInfo(
    "hknpTyremarkPoint",
    "!hknpTyremarkPoint",
    finishLoadedObjecthknpTyremarkPoint,
    cleanupLoadedObjecthknpTyremarkPoint,
    0,
    sizeof(hknpTyremarkPoint));

static const hkInternalClassMember hknpTyremarksInfoClass_Members[] = {
    {"minTyremarkEnergy", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpTyremarksInfo, m_minTyremarkEnergy), 0},
    {"maxTyremarkEnergy", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpTyremarksInfo, m_maxTyremarkEnergy), 0},
    {"tyremarksWheel", &hknpTyremarksWheelClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hknpTyremarksInfo, m_tyremarksWheel), 0},
};

const hkClass hknpTyremarksInfoClass(
    "hknpTyremarksInfo",
    &hkReferencedObjectClass,
    sizeof(hknpTyremarksInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpTyremarksInfoClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpTyremarksInfo::staticClass() {
    return hknpTyremarksInfoClass;
}

static void finishLoadedObjecthknpTyremarksInfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpTyremarksInfo(f);
}

static void cleanupLoadedObjecthknpTyremarksInfo(void *p) {
    static_cast<hknpTyremarksInfo *>(p)->~hknpTyremarksInfo();
}

static const void *getVtablehknpTyremarksInfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpTyremarksInfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpTyremarksInfo(f);
    return u.pointer;
}

const hkTypeInfo hknpTyremarksInfoTypeInfo(
    "hknpTyremarksInfo",
    "!hknpTyremarksInfo",
    finishLoadedObjecthknpTyremarksInfo,
    cleanupLoadedObjecthknpTyremarksInfo,
    getVtablehknpTyremarksInfo(),
    sizeof(hknpTyremarksInfo));

static const hkInternalClassMember hknpTyremarksWheelClass_Members[] = {
    {"currentPosition", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpTyremarksWheel, m_currentPosition), 0},
    {"numPoints", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpTyremarksWheel, m_numPoints), 0},
    {"tyremarkPoints", &hknpTyremarkPointClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpTyremarksWheel, m_tyremarkPoints), 0},
};

const hkClass hknpTyremarksWheelClass(
    "hknpTyremarksWheel",
    &hkReferencedObjectClass,
    sizeof(hknpTyremarksWheel),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpTyremarksWheelClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpTyremarksWheel::staticClass() {
    return hknpTyremarksWheelClass;
}

static void finishLoadedObjecthknpTyremarksWheel(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpTyremarksWheel(f);
}

static void cleanupLoadedObjecthknpTyremarksWheel(void *p) {
    static_cast<hknpTyremarksWheel *>(p)->~hknpTyremarksWheel();
}

static const void *getVtablehknpTyremarksWheel() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpTyremarksWheel)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpTyremarksWheel(f);
    return u.pointer;
}

const hkTypeInfo hknpTyremarksWheelTypeInfo(
    "hknpTyremarksWheel",
    "!hknpTyremarksWheel",
    finishLoadedObjecthknpTyremarksWheel,
    cleanupLoadedObjecthknpTyremarksWheel,
    getVtablehknpTyremarksWheel(),
    sizeof(hknpTyremarksWheel));
