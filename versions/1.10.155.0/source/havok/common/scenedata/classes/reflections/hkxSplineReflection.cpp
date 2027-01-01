#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/spline/hkxspline.h"

extern const hkClass hkxSplineControlPointClass;
extern const hkClass hkxSplineClass;
extern const hkTypeInfo hkxSplineControlPointTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxSplineTypeInfo;

static const hkInternalClassMember hkxSpline_ControlPointClass_Members[] = {
    {"position", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxSpline::ControlPoint, m_position), 0},
    {"tangentIn", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxSpline::ControlPoint, m_tangentIn), 0},
    {"tangentOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxSpline::ControlPoint, m_tangentOut), 0},
    {"inType", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxSpline::ControlPoint, m_inType), 0},
    {"outType", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkxSpline::ControlPoint, m_outType), 0},
};

const hkClass hkxSplineControlPointClass(
    "hkxSplineControlPoint",
    0,
    sizeof(hkxSpline::ControlPoint),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxSpline_ControlPointClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkxSpline::ControlPoint::staticClass() {
    return hkxSplineControlPointClass;
}

static void cleanupLoadedObjecthkxSplineControlPoint(void *p) {
    static_cast<hkxSpline::ControlPoint *>(p)->~ControlPoint();
}

const hkTypeInfo hkxSplineControlPointTypeInfo(
    "hkxSplineControlPoint",
    "!hkxSpline::ControlPoint",
    0,
    cleanupLoadedObjecthkxSplineControlPoint,
    0,
    sizeof(hkxSpline::ControlPoint));

static const hkInternalClassEnumItem hkxSplineControlTypeEnumItems[] = {
    {0, "BEZIER_SMOOTH"},
    {1, "BEZIER_CORNER"},
    {2, "LINEAR"},
    {3, "CUSTOM"},
};

static const hkInternalClassEnum hkxSplineEnums[] = {
    {"ControlType", hkxSplineControlTypeEnumItems, 4, 0, 0},
};

const hkClassEnum *hkxSplineControlTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkxSplineEnums[0]);

static const hkInternalClassMember hkxSplineClass_Members[] = {
    {"controlPoints", &hkxSplineControlPointClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxSpline, m_controlPoints), 0},
    {"isClosed", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxSpline, m_isClosed), 0},
};

const hkClass hkxSplineClass(
    "hkxSpline",
    &hkReferencedObjectClass,
    sizeof(hkxSpline),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkxSplineEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkxSplineClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkxSpline::staticClass() {
    return hkxSplineClass;
}

static void finishLoadedObjecthkxSpline(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxSpline(f);
}

static void cleanupLoadedObjecthkxSpline(void *p) {
    static_cast<hkxSpline *>(p)->~hkxSpline();
}

static const void *getVtablehkxSpline() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxSpline)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxSpline(f);
    return u.pointer;
}

const hkTypeInfo hkxSplineTypeInfo(
    "hkxSpline",
    "!hkxSpline",
    finishLoadedObjecthkxSpline,
    cleanupLoadedObjecthkxSpline,
    getVtablehkxSpline(),
    sizeof(hkxSpline));
