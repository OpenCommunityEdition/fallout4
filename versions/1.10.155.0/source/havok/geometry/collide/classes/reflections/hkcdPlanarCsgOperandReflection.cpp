#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h"

extern const hkClass hkcdPlanarCsgOperandClass;
extern const hkClass hkcdPlanarCsgOperandGeomSourceClass;
extern const hkClass hkcdPlanarGeometryClass;
extern const hkTypeInfo hkcdPlanarCsgOperandGeomSourceTypeInfo;
extern const hkClass hkcdPlanarSolidClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkcdPlanarCsgOperandTypeInfo;

static const hkInternalClassMember hkcdPlanarCsgOperand_GeomSourceClass_Members[] = {
    {"geometry", &hkcdPlanarGeometryClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarCsgOperand::GeomSource, m_geometry), 0},
    {"materialOffset", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarCsgOperand::GeomSource, m_materialOffset), 0},
    {"numMaterialIds", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarCsgOperand::GeomSource, m_numMaterialIds), 0},
    {"flipPolygons", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarCsgOperand::GeomSource, m_flipPolygons), 0},
};

const hkClass hkcdPlanarCsgOperandGeomSourceClass(
    "hkcdPlanarCsgOperandGeomSource",
    0,
    sizeof(hkcdPlanarCsgOperand::GeomSource),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkcdPlanarCsgOperand_GeomSourceClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkcdPlanarCsgOperand::GeomSource::staticClass() {
    return hkcdPlanarCsgOperandGeomSourceClass;
}

static void finishLoadedObjecthkcdPlanarCsgOperandGeomSource(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdPlanarCsgOperand::GeomSource(f);
}

static void cleanupLoadedObjecthkcdPlanarCsgOperandGeomSource(void *p) {
    static_cast<hkcdPlanarCsgOperand::GeomSource *>(p)->~GeomSource();
}

const hkTypeInfo hkcdPlanarCsgOperandGeomSourceTypeInfo(
    "hkcdPlanarCsgOperandGeomSource",
    "!hkcdPlanarCsgOperand::GeomSource",
    finishLoadedObjecthkcdPlanarCsgOperandGeomSource,
    cleanupLoadedObjecthkcdPlanarCsgOperandGeomSource,
    0,
    sizeof(hkcdPlanarCsgOperand::GeomSource));

const hkInternalClassMember hkcdPlanarCsgOperand::Members[] = {
    {"geometry", &hkcdPlanarGeometryClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarCsgOperand, m_geometry), 0},
    {"danglingGeometry", &hkcdPlanarGeometryClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarCsgOperand, m_danglingGeometry), 0},
    {"solid", &hkcdPlanarSolidClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarCsgOperand, m_solid), 0},
    {"geomSources", &hkcdPlanarCsgOperandGeomSourceClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarCsgOperand, m_geomSources), 0},
    {"regions", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkcdPlanarCsgOperand, m_regions), 0},
};

const hkClass hkcdPlanarCsgOperandClass(
    "hkcdPlanarCsgOperand",
    &hkReferencedObjectClass,
    sizeof(hkcdPlanarCsgOperand),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkcdPlanarCsgOperand::Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkcdPlanarCsgOperand::staticClass() {
    return hkcdPlanarCsgOperandClass;
}

static void finishLoadedObjecthkcdPlanarCsgOperand(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdPlanarCsgOperand(f);
}

static void cleanupLoadedObjecthkcdPlanarCsgOperand(void *p) {
    static_cast<hkcdPlanarCsgOperand *>(p)->~hkcdPlanarCsgOperand();
}

static const void *getVtablehkcdPlanarCsgOperand() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkcdPlanarCsgOperand)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkcdPlanarCsgOperand(f);
    return u.pointer;
}

const hkTypeInfo hkcdPlanarCsgOperandTypeInfo(
    "hkcdPlanarCsgOperand",
    "!hkcdPlanarCsgOperand",
    finishLoadedObjecthkcdPlanarCsgOperand,
    cleanupLoadedObjecthkcdPlanarCsgOperand,
    getVtablehkcdPlanarCsgOperand(),
    sizeof(hkcdPlanarCsgOperand));
