#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"

extern const hkClass hknpBodyQualityLibraryClass;
extern const hkClass hknpBodyQualityClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpBodyQualityLibraryTypeInfo;

const hkInternalClassMember hknpBodyQualityLibrary::Members[] = {
    {"qualityModifiedSignal", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpBodyQualityLibrary, m_qualityModifiedSignal), 0},
    {"qualities", &hknpBodyQualityClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 32, hkClassMember::ALIGN_16, HK_OFFSET_OF(hknpBodyQualityLibrary, m_qualities), 0},
};

const hkClass hknpBodyQualityLibraryClass(
    "hknpBodyQualityLibrary",
    &hkReferencedObjectClass,
    sizeof(hknpBodyQualityLibrary),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpBodyQualityLibrary::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpBodyQualityLibrary::staticClass() {
    return hknpBodyQualityLibraryClass;
}

static void finishLoadedObjecthknpBodyQualityLibrary(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpBodyQualityLibrary(f);
}

static void cleanupLoadedObjecthknpBodyQualityLibrary(void *p) {
    static_cast<hknpBodyQualityLibrary *>(p)->~hknpBodyQualityLibrary();
}

static const void *getVtablehknpBodyQualityLibrary() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpBodyQualityLibrary)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpBodyQualityLibrary(f);
    return u.pointer;
}

const hkTypeInfo hknpBodyQualityLibraryTypeInfo(
    "hknpBodyQualityLibrary",
    "!hknpBodyQualityLibrary",
    finishLoadedObjecthknpBodyQualityLibrary,
    cleanupLoadedObjecthknpBodyQualityLibrary,
    getVtablehknpBodyQualityLibrary(),
    sizeof(hknpBodyQualityLibrary));
