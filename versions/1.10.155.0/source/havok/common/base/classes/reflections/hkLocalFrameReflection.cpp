#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/types/geometry/localframe/hklocalframe.h"

extern const hkClass hkLocalFrameClass;
extern const hkClass hkLocalFrameGroupClass;
extern const hkClass hkSimpleLocalFrameClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkLocalFrameGroupTypeInfo;
extern const hkTypeInfo hkSimpleLocalFrameTypeInfo;

const hkClass hkLocalFrameClass(
    "hkLocalFrame",
    &hkReferencedObjectClass,
    sizeof(hkLocalFrame),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkLocalFrame::staticClass() {
    return hkLocalFrameClass;
}

const hkInternalClassMember hkLocalFrameGroup::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkLocalFrameGroup, m_name), 0},
};

const hkClass hkLocalFrameGroupClass(
    "hkLocalFrameGroup",
    &hkReferencedObjectClass,
    sizeof(hkLocalFrameGroup),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkLocalFrameGroup::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkLocalFrameGroup::staticClass() {
    return hkLocalFrameGroupClass;
}

static void finishLoadedObjecthkLocalFrameGroup(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkLocalFrameGroup(f);
}

static void cleanupLoadedObjecthkLocalFrameGroup(void *p) {
    static_cast<hkLocalFrameGroup *>(p)->~hkLocalFrameGroup();
}

static const void *getVtablehkLocalFrameGroup() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkLocalFrameGroup)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkLocalFrameGroup(f);
    return u.pointer;
}

const hkTypeInfo hkLocalFrameGroupTypeInfo(
    "hkLocalFrameGroup",
    "!hkLocalFrameGroup",
    finishLoadedObjecthkLocalFrameGroup,
    cleanupLoadedObjecthkLocalFrameGroup,
    getVtablehkLocalFrameGroup(),
    sizeof(hkLocalFrameGroup));

static const hkInternalClassMember hkSimpleLocalFrameClass_Members[] = {
    {"transform", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSimpleLocalFrame, m_transform), 0},
    {"children", &hkLocalFrameClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkSimpleLocalFrame, m_children), 0},
    {"parentFrame", &hkLocalFrameClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::NOT_OWNED, HK_OFFSET_OF(hkSimpleLocalFrame, m_parentFrame), 0},
    {"group", &hkLocalFrameGroupClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkSimpleLocalFrame, m_group), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkSimpleLocalFrame, m_name), 0},
};

const hkClass hkSimpleLocalFrameClass(
    "hkSimpleLocalFrame",
    &hkLocalFrameClass,
    sizeof(hkSimpleLocalFrame),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkSimpleLocalFrameClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hkSimpleLocalFrame::staticClass() {
    return hkSimpleLocalFrameClass;
}

static void finishLoadedObjecthkSimpleLocalFrame(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkSimpleLocalFrame(f);
}

static void cleanupLoadedObjecthkSimpleLocalFrame(void *p) {
    static_cast<hkSimpleLocalFrame *>(p)->~hkSimpleLocalFrame();
}

static const void *getVtablehkSimpleLocalFrame() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkSimpleLocalFrame)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkSimpleLocalFrame(f);
    return u.pointer;
}

const hkTypeInfo hkSimpleLocalFrameTypeInfo(
    "hkSimpleLocalFrame",
    "!hkSimpleLocalFrame",
    finishLoadedObjecthkSimpleLocalFrame,
    cleanupLoadedObjecthkSimpleLocalFrame,
    getVtablehkSimpleLocalFrame(),
    sizeof(hkSimpleLocalFrame));
