#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"

extern const hkClass hkaAnnotationTrackClass;
extern const hkClass hkaAnnotationTrackAnnotationClass;
extern const hkTypeInfo hkaAnnotationTrackAnnotationTypeInfo;
extern const hkTypeInfo hkaAnnotationTrackTypeInfo;

static const hkInternalClassMember hkaAnnotationTrack_AnnotationClass_Members[] = {
    {"time", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaAnnotationTrack::Annotation, m_time), 0},
    {"text", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaAnnotationTrack::Annotation, m_text), 0},
};

const hkClass hkaAnnotationTrackAnnotationClass(
    "hkaAnnotationTrackAnnotation",
    0,
    sizeof(hkaAnnotationTrack::Annotation),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaAnnotationTrack_AnnotationClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkaAnnotationTrack::Annotation::staticClass() {
    return hkaAnnotationTrackAnnotationClass;
}

static void finishLoadedObjecthkaAnnotationTrackAnnotation(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaAnnotationTrack::Annotation(f);
}

static void cleanupLoadedObjecthkaAnnotationTrackAnnotation(void *p) {
    static_cast<hkaAnnotationTrack::Annotation *>(p)->~Annotation();
}

const hkTypeInfo hkaAnnotationTrackAnnotationTypeInfo(
    "hkaAnnotationTrackAnnotation",
    "!hkaAnnotationTrack::Annotation",
    finishLoadedObjecthkaAnnotationTrackAnnotation,
    cleanupLoadedObjecthkaAnnotationTrackAnnotation,
    0,
    sizeof(hkaAnnotationTrack::Annotation));

static const hkInternalClassMember hkaAnnotationTrackClass_Members[] = {
    {"trackName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaAnnotationTrack, m_trackName), 0},
    {"annotations", &hkaAnnotationTrackAnnotationClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaAnnotationTrack, m_annotations), 0},
};

const hkClass hkaAnnotationTrackClass(
    "hkaAnnotationTrack",
    0,
    sizeof(hkaAnnotationTrack),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaAnnotationTrackClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkaAnnotationTrack::staticClass() {
    return hkaAnnotationTrackClass;
}

static void finishLoadedObjecthkaAnnotationTrack(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaAnnotationTrack(f);
}

static void cleanupLoadedObjecthkaAnnotationTrack(void *p) {
    static_cast<hkaAnnotationTrack *>(p)->~hkaAnnotationTrack();
}

const hkTypeInfo hkaAnnotationTrackTypeInfo(
    "hkaAnnotationTrack",
    "!hkaAnnotationTrack",
    finishLoadedObjecthkaAnnotationTrack,
    cleanupLoadedObjecthkaAnnotationTrack,
    0,
    sizeof(hkaAnnotationTrack));
