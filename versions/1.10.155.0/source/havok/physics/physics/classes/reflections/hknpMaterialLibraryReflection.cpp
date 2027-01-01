#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/material/hknpmateriallibrary.h"

extern const hkClass hknpMaterialLibraryClass;
extern const hkClass hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpMaterialLibraryTypeInfo;

const hkInternalClassMember hknpMaterialLibrary::Members[] = {
    {"materialAddedSignal", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpMaterialLibrary, m_materialAddedSignal), 0},
    {"materialModifiedSignal", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpMaterialLibrary, m_materialModifiedSignal), 0},
    {"materialRemovedSignal", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpMaterialLibrary, m_materialRemovedSignal), 0},
    {"entries", &hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterialLibrary, m_entries), 0},
};

const hkClass hknpMaterialLibraryClass(
    "hknpMaterialLibrary",
    &hkReferencedObjectClass,
    sizeof(hknpMaterialLibrary),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpMaterialLibrary::Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hknpMaterialLibrary::staticClass() {
    return hknpMaterialLibraryClass;
}

static void cleanupLoadedObjecthknpMaterialLibrary(void *p) {
    static_cast<hknpMaterialLibrary *>(p)->~hknpMaterialLibrary();
}

static const void *getVtablehknpMaterialLibrary() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpMaterialLibrary)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpMaterialLibrary(f);
    return u.pointer;
}

static void finishLoadedObjecthknpMaterialLibrary(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMaterialLibrary(f);
}

const hkTypeInfo hknpMaterialLibraryTypeInfo(
    "hknpMaterialLibrary",
    "!hknpMaterialLibrary",
    finishLoadedObjecthknpMaterialLibrary,
    cleanupLoadedObjecthknpMaterialLibrary,
    getVtablehknpMaterialLibrary(),
    sizeof(hknpMaterialLibrary));
