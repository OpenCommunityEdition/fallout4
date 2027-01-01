#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkPackedVector3Class;
extern const hkClass hkPackedVector8_3Class;
extern const hkTypeInfo hkPackedVector3TypeInfo;
extern const hkTypeInfo hkPackedVector8_3TypeInfo;

static const hkInternalClassMember hkPackedVector3Class_Members[] = {
    {"values", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 4, hkClassMember::ALIGN_8, HK_OFFSET_OF(hkPackedVector3, m_values), 0},
};

const hkClass hkPackedVector3Class(
    "hkPackedVector3",
    0,
    sizeof(hkPackedVector3),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkPackedVector3Class_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkPackedVector3::staticClass() {
    return hkPackedVector3Class;
}

static void cleanupLoadedObjecthkPackedVector3(void *p) {
    static_cast<hkPackedVector3 *>(p)->~hkPackedVector3();
}

const hkTypeInfo hkPackedVector3TypeInfo(
    "hkPackedVector3",
    "!hkPackedVector3",
    0,
    cleanupLoadedObjecthkPackedVector3,
    0,
    sizeof(hkPackedVector3));

static const hkInternalClassMember hkPackedVector8_3Class_Members[] = {
    {"values", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hkPackedVector8_3, m_values), 0},
};

const hkClass hkPackedVector8_3Class(
    "hkPackedVector8_3",
    0,
    sizeof(hkPackedVector8_3),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkPackedVector8_3Class_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkPackedVector8_3::staticClass() {
    return hkPackedVector8_3Class;
}

static void cleanupLoadedObjecthkPackedVector8_3(void *p) {
    static_cast<hkPackedVector8_3 *>(p)->~hkPackedVector8_3();
}

const hkTypeInfo hkPackedVector8_3TypeInfo(
    "hkPackedVector8_3",
    "!hkPackedVector8_3",
    0,
    cleanupLoadedObjecthkPackedVector8_3,
    0,
    sizeof(hkPackedVector8_3));
