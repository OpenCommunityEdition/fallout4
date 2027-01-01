#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/collide/shape/heightfield/trisampledheightfield/hkptrisampledheightfieldcollection.h"

extern const hkClass hkpTriSampledHeightFieldCollectionClass;
extern const hkClass hkpSampledHeightFieldShapeClass;
extern const hkClass hkpShapeCollectionClass;
extern const hkTypeInfo hkpTriSampledHeightFieldCollectionTypeInfo;

const hkInternalClassMember hkpTriSampledHeightFieldCollection::Members[] = {
    {"heightfield", &hkpSampledHeightFieldShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpTriSampledHeightFieldCollection, m_heightfield), 0},
    {"childSize", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpTriSampledHeightFieldCollection, m_childSize), 0},
    {"radius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTriSampledHeightFieldCollection, m_radius), 0},
    {"weldingInfo", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkpTriSampledHeightFieldCollection, m_weldingInfo), 0},
    {"triangleExtrusion", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTriSampledHeightFieldCollection, m_triangleExtrusion), 0},
};

const hkClass hkpTriSampledHeightFieldCollectionClass(
    "hkpTriSampledHeightFieldCollection",
    &hkpShapeCollectionClass,
    sizeof(hkpTriSampledHeightFieldCollection),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpTriSampledHeightFieldCollection::Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkpTriSampledHeightFieldCollection::staticClass() {
    return hkpTriSampledHeightFieldCollectionClass;
}

static void finishLoadedObjecthkpTriSampledHeightFieldCollection(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpTriSampledHeightFieldCollection(f);
}

static void cleanupLoadedObjecthkpTriSampledHeightFieldCollection(void *p) {
    static_cast<hkpTriSampledHeightFieldCollection *>(p)->~hkpTriSampledHeightFieldCollection();
}

static const void *getVtablehkpTriSampledHeightFieldCollection() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpTriSampledHeightFieldCollection)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpTriSampledHeightFieldCollection(f);
    return u.pointer;
}

const hkTypeInfo hkpTriSampledHeightFieldCollectionTypeInfo(
    "hkpTriSampledHeightFieldCollection",
    "!hkpTriSampledHeightFieldCollection",
    finishLoadedObjecthkpTriSampledHeightFieldCollection,
    cleanupLoadedObjecthkpTriSampledHeightFieldCollection,
    getVtablehkpTriSampledHeightFieldCollection(),
    sizeof(hkpTriSampledHeightFieldCollection));
