#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"

extern const hkClass hknpMotionPropertiesLibraryClass;
extern const hkClass hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperationsClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpMotionPropertiesLibraryTypeInfo;

const hkInternalClassMember hknpMotionPropertiesLibrary::Members[] = {
    {"entryAddedSignal", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpMotionPropertiesLibrary, m_entryAddedSignal), 0},
    {"entryModifiedSignal", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpMotionPropertiesLibrary, m_entryModifiedSignal), 0},
    {"entryRemovedSignal", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpMotionPropertiesLibrary, m_entryRemovedSignal), 0},
    {"entries", &hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperationsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionPropertiesLibrary, m_entries), 0},
};

const hkClass hknpMotionPropertiesLibraryClass(
    "hknpMotionPropertiesLibrary",
    &hkReferencedObjectClass,
    sizeof(hknpMotionPropertiesLibrary),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpMotionPropertiesLibrary::Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hknpMotionPropertiesLibrary::staticClass() {
    return hknpMotionPropertiesLibraryClass;
}

static void finishLoadedObjecthknpMotionPropertiesLibrary(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMotionPropertiesLibrary(f);
}

static void cleanupLoadedObjecthknpMotionPropertiesLibrary(void *p) {
    static_cast<hknpMotionPropertiesLibrary *>(p)->~hknpMotionPropertiesLibrary();
}

static const void *getVtablehknpMotionPropertiesLibrary() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpMotionPropertiesLibrary)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpMotionPropertiesLibrary(f);
    return u.pointer;
}

const hkTypeInfo hknpMotionPropertiesLibraryTypeInfo(
    "hknpMotionPropertiesLibrary",
    "!hknpMotionPropertiesLibrary",
    finishLoadedObjecthknpMotionPropertiesLibrary,
    cleanupLoadedObjecthknpMotionPropertiesLibrary,
    getVtablehknpMotionPropertiesLibrary(),
    sizeof(hknpMotionPropertiesLibrary));
