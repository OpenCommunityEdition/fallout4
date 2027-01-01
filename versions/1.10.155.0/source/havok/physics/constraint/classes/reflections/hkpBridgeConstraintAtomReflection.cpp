#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"

extern const hkClass hkpBridgeConstraintAtomClass;
extern const hkClass hkpBridgeAtomsClass;
extern const hkTypeInfo hkpBridgeAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkClass hkpConstraintAtomClass;
extern const hkTypeInfo hkpBridgeConstraintAtomTypeInfo;

static const hkInternalClassMember hkpBridgeAtomsClass_Members[] = {
    {"bridgeAtom", &hkpBridgeConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpBridgeAtoms, m_bridgeAtom), 0},
};

const hkClass hkpBridgeAtomsClass(
    "hkpBridgeAtoms",
    0,
    sizeof(hkpBridgeAtoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpBridgeAtomsClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpBridgeAtoms::staticClass() {
    return hkpBridgeAtomsClass;
}

static void finishLoadedObjecthkpBridgeAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpBridgeAtoms(f);
}

static void cleanupLoadedObjecthkpBridgeAtoms(void *p) {
    static_cast<hkpBridgeAtoms *>(p)->~hkpBridgeAtoms();
}

const hkTypeInfo hkpBridgeAtomsTypeInfo(
    "hkpBridgeAtoms",
    "!hkpBridgeAtoms",
    finishLoadedObjecthkpBridgeAtoms,
    cleanupLoadedObjecthkpBridgeAtoms,
    0,
    sizeof(hkpBridgeAtoms));

static const hkInternalClassMember hkpBridgeConstraintAtomClass_Members[] = {
    {"buildJacobianFunc", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpBridgeConstraintAtom, m_buildJacobianFunc), 0},
    {"constraintData", &hkpConstraintDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::NOT_OWNED, HK_OFFSET_OF(hkpBridgeConstraintAtom, m_constraintData), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 4, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpBridgeConstraintAtom, m_padding), 0},
};

const hkClass hkpBridgeConstraintAtomClass(
    "hkpBridgeConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpBridgeConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpBridgeConstraintAtomClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkpBridgeConstraintAtom::staticClass() {
    return hkpBridgeConstraintAtomClass;
}

static void finishLoadedObjecthkpBridgeConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpBridgeConstraintAtom(f);
}

static void cleanupLoadedObjecthkpBridgeConstraintAtom(void *p) {
    static_cast<hkpBridgeConstraintAtom *>(p)->~hkpBridgeConstraintAtom();
}

const hkTypeInfo hkpBridgeConstraintAtomTypeInfo(
    "hkpBridgeConstraintAtom",
    "!hkpBridgeConstraintAtom",
    finishLoadedObjecthkpBridgeConstraintAtom,
    cleanupLoadedObjecthkpBridgeConstraintAtom,
    0,
    sizeof(hkpBridgeConstraintAtom));
