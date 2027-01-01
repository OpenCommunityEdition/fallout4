#include "havok/behavior/behavior/sequence/hkbsequencestringdata.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbSequenceStringDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbSequenceStringDataTypeInfo;

static const hkInternalClassMember hkbSequenceStringDataClass_Members[] = {
    {"eventNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbSequenceStringData, m_eventNames), 0},
    {"variableNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbSequenceStringData, m_variableNames), 0},
};

const hkClass hkbSequenceStringDataClass(
    "hkbSequenceStringData",
    &hkReferencedObjectClass,
    sizeof(hkbSequenceStringData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSequenceStringDataClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbSequenceStringData::staticClass() {
    return hkbSequenceStringDataClass;
}

static void finishLoadedObjecthkbSequenceStringData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSequenceStringData(f);
}

static void cleanupLoadedObjecthkbSequenceStringData(void *p) {
    static_cast<hkbSequenceStringData *>(p)->~hkbSequenceStringData();
}

static const void *getVtablehkbSequenceStringData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSequenceStringData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSequenceStringData(f);
    return u.pointer;
}

const hkTypeInfo hkbSequenceStringDataTypeInfo(
    "hkbSequenceStringData",
    "!hkbSequenceStringData",
    finishLoadedObjecthkbSequenceStringData,
    cleanupLoadedObjecthkbSequenceStringData,
    getVtablehkbSequenceStringData(),
    sizeof(hkbSequenceStringData));
