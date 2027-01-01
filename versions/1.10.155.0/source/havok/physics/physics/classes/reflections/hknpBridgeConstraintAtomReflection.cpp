#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/constraint/bridge/hknpbridgeconstraintatom.h"

extern const hkClass hknpBridgeConstraintAtomClass;
extern const hkClass hknpMalleableConstraintDataClass;
extern const hkClass hkpConstraintDataClass;
extern const hkClass hkpConstraintAtomClass;
extern const hkTypeInfo hknpBridgeConstraintAtomTypeInfo;
extern const hkClass hkpWrappedConstraintDataClass;
extern const hkTypeInfo hknpMalleableConstraintDataTypeInfo;

static const hkInternalClassMember hknpBridgeConstraintAtomClass_Members[] = {
    {"numSolverResults", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpBridgeConstraintAtom, m_numSolverResults), 0},
    {"constraintData", &hkpConstraintDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::NOT_OWNED, HK_OFFSET_OF(hknpBridgeConstraintAtom, m_constraintData), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 4, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpBridgeConstraintAtom, m_padding), 0},
};

const hkClass hknpBridgeConstraintAtomClass(
    "hknpBridgeConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hknpBridgeConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpBridgeConstraintAtomClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpBridgeConstraintAtom::staticClass() {
    return hknpBridgeConstraintAtomClass;
}

static void finishLoadedObjecthknpBridgeConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpBridgeConstraintAtom(f);
}

static void cleanupLoadedObjecthknpBridgeConstraintAtom(void *p) {
    static_cast<hknpBridgeConstraintAtom *>(p)->~hknpBridgeConstraintAtom();
}

const hkTypeInfo hknpBridgeConstraintAtomTypeInfo(
    "hknpBridgeConstraintAtom",
    "!hknpBridgeConstraintAtom",
    finishLoadedObjecthknpBridgeConstraintAtom,
    cleanupLoadedObjecthknpBridgeConstraintAtom,
    0,
    sizeof(hknpBridgeConstraintAtom));

static const hkInternalClassMember hknpMalleableConstraintDataClass_Members[] = {
    {"atom", &hknpBridgeConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMalleableConstraintData, m_atom), 0},
    {"wantsRuntime", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMalleableConstraintData, m_wantsRuntime), 0},
    {"strength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMalleableConstraintData, m_strength), 0},
};

const hkClass hknpMalleableConstraintDataClass(
    "hknpMalleableConstraintData",
    &hkpWrappedConstraintDataClass,
    sizeof(hknpMalleableConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpMalleableConstraintDataClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpMalleableConstraintData::staticClass() {
    return hknpMalleableConstraintDataClass;
}

static void finishLoadedObjecthknpMalleableConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMalleableConstraintData(f);
}

static void cleanupLoadedObjecthknpMalleableConstraintData(void *p) {
    static_cast<hknpMalleableConstraintData *>(p)->~hknpMalleableConstraintData();
}

static const void *getVtablehknpMalleableConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpMalleableConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpMalleableConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hknpMalleableConstraintDataTypeInfo(
    "hknpMalleableConstraintData",
    "!hknpMalleableConstraintData",
    finishLoadedObjecthknpMalleableConstraintData,
    cleanupLoadedObjecthknpMalleableConstraintData,
    getVtablehknpMalleableConstraintData(),
    sizeof(hknpMalleableConstraintData));
