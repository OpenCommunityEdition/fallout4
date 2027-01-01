#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"

extern const hkClass hkaBoneAttachmentClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkaBoneAttachmentTypeInfo;

static const hkInternalClassMember hkaBoneAttachmentClass_Members[] = {
    {"originalSkeletonName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaBoneAttachment, m_originalSkeletonName), 0},
    {"boneFromAttachment", 0, 0, hkClassMember::TYPE_MATRIX4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaBoneAttachment, m_boneFromAttachment), 0},
    {"attachment", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkaBoneAttachment, m_attachment), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaBoneAttachment, m_name), 0},
    {"boneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkaBoneAttachment, m_boneIndex), 0},
};

const hkClass hkaBoneAttachmentClass(
    "hkaBoneAttachment",
    &hkReferencedObjectClass,
    sizeof(hkaBoneAttachment),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkaBoneAttachmentClass_Members),
    5,
    0,
    0,
    0,
    2);

const hkClass &hkaBoneAttachment::staticClass() {
    return hkaBoneAttachmentClass;
}

static void finishLoadedObjecthkaBoneAttachment(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkaBoneAttachment(f);
}

static void cleanupLoadedObjecthkaBoneAttachment(void *p) {
    static_cast<hkaBoneAttachment *>(p)->~hkaBoneAttachment();
}

static const void *getVtablehkaBoneAttachment() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkaBoneAttachment)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkaBoneAttachment(f);
    return u.pointer;
}

const hkTypeInfo hkaBoneAttachmentTypeInfo(
    "hkaBoneAttachment",
    "!hkaBoneAttachment",
    finishLoadedObjecthkaBoneAttachment,
    cleanupLoadedObjecthkaBoneAttachment,
    getVtablehkaBoneAttachment(),
    sizeof(hkaBoneAttachment));
