#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"

extern const hkClass hknpSparseCompactMapunsignedshortClass;
extern const hkTypeInfo hknpSparseCompactMapunsignedshortTypeInfo;

static const hkInternalClassMember hknpSparseCompactMapunsignedshort_typenameClass_Members[] = {
    {"secondaryKeyMask", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpSparseCompactMap<unsigned short>, m_secondaryKeyMask), 0},
    {"sencondaryKeyBits", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpSparseCompactMap<unsigned short>, m_sencondaryKeyBits), 0},
    {"primaryKeyToIndex", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hknpSparseCompactMap<unsigned short>, m_primaryKeyToIndex), 0},
    {"valueAndSecondaryKeys", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hknpSparseCompactMap<unsigned short>, m_valueAndSecondaryKeys), 0},
};

const hkClass hknpSparseCompactMapunsignedshortClass(
    "hknpSparseCompactMapunsignedshort",
    0,
    sizeof(hknpSparseCompactMap<unsigned short>),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpSparseCompactMapunsignedshort_typenameClass_Members),
    4,
    0,
    0,
    0,
    0);

static void finishLoadedObjecthknpSparseCompactMapunsignedshort(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpSparseCompactMap<unsigned short>(f);
}

static void cleanupLoadedObjecthknpSparseCompactMapunsignedshort(void *p) {
    static_cast<hknpSparseCompactMap<unsigned short> *>(p)->~hknpSparseCompactMap();
}

const hkTypeInfo hknpSparseCompactMapunsignedshortTypeInfo(
    "hknpSparseCompactMapunsignedshort",
    "!hknpSparseCompactMapunsignedshort_typename",
    finishLoadedObjecthknpSparseCompactMapunsignedshort,
    cleanupLoadedObjecthknpSparseCompactMapunsignedshort,
    0,
    sizeof(hknpSparseCompactMap<unsigned short>));
