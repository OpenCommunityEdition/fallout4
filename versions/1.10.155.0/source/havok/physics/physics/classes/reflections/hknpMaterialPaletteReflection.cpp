#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialpalette.h"

extern const hkClass hknpMaterialPaletteClass;
extern const hkClass hknpMaterialDescriptorClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpMaterialPaletteTypeInfo;

const hkInternalClassMember hknpMaterialPalette::Members[] = {
    {"entries", &hknpMaterialDescriptorClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpMaterialPalette, m_entries), 0},
};

const hkClass hknpMaterialPaletteClass(
    "hknpMaterialPalette",
    &hkReferencedObjectClass,
    sizeof(hknpMaterialPalette),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpMaterialPalette::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpMaterialPalette::staticClass() {
    return hknpMaterialPaletteClass;
}

static void finishLoadedObjecthknpMaterialPalette(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMaterialPalette(f);
}

static void cleanupLoadedObjecthknpMaterialPalette(void *p) {
    static_cast<hknpMaterialPalette *>(p)->~hknpMaterialPalette();
}

static const void *getVtablehknpMaterialPalette() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpMaterialPalette)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpMaterialPalette(f);
    return u.pointer;
}

const hkTypeInfo hknpMaterialPaletteTypeInfo(
    "hknpMaterialPalette",
    "!hknpMaterialPalette",
    finishLoadedObjecthknpMaterialPalette,
    cleanupLoadedObjecthknpMaterialPalette,
    getVtablehknpMaterialPalette(),
    sizeof(hknpMaterialPalette));
