#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

extern const hkClass hknpBodyReferenceClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpBodyReferenceTypeInfo;

static const hkInternalClassMember hknpBodyReferenceClass_Members[] = {
    {"id", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBodyReference, m_id), 0},
};

const hkClass hknpBodyReferenceClass(
    "hknpBodyReference",
    &hkReferencedObjectClass,
    sizeof(hknpBodyReference),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpBodyReferenceClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpBodyReference::staticClass() {
    return hknpBodyReferenceClass;
}

static void finishLoadedObjecthknpBodyReference(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpBodyReference(f);
}

static void cleanupLoadedObjecthknpBodyReference(void *p) {
    static_cast<hknpBodyReference *>(p)->~hknpBodyReference();
}

static const void *getVtablehknpBodyReference() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpBodyReference)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpBodyReference(f);
    return u.pointer;
}

const hkTypeInfo hknpBodyReferenceTypeInfo(
    "hknpBodyReference",
    "!hknpBodyReference",
    finishLoadedObjecthknpBodyReference,
    cleanupLoadedObjecthknpBodyReference,
    getVtablehknpBodyReference(),
    sizeof(hknpBodyReference));
