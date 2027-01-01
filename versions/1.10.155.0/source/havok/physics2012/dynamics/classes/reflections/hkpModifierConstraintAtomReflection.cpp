#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/constraint/atom/hkpmodifierconstraintatom.h"

extern const hkClass hkpCenterOfMassChangerModifierConstraintAtomClass;
extern const hkClass hkpIgnoreModifierConstraintAtomClass;
extern const hkClass hkpMassChangerModifierConstraintAtomClass;
extern const hkClass hkpModifierConstraintAtomClass;
extern const hkClass hkpMovingSurfaceModifierConstraintAtomClass;
extern const hkClass hkpSoftContactModifierConstraintAtomClass;
extern const hkClass hkpViscousSurfaceModifierConstraintAtomClass;
extern const hkTypeInfo hkpCenterOfMassChangerModifierConstraintAtomTypeInfo;
extern const hkTypeInfo hkpIgnoreModifierConstraintAtomTypeInfo;
extern const hkTypeInfo hkpMassChangerModifierConstraintAtomTypeInfo;
extern const hkClass hkpConstraintAtomClass;
extern const hkTypeInfo hkpModifierConstraintAtomTypeInfo;
extern const hkTypeInfo hkpMovingSurfaceModifierConstraintAtomTypeInfo;
extern const hkTypeInfo hkpSoftContactModifierConstraintAtomTypeInfo;
extern const hkTypeInfo hkpViscousSurfaceModifierConstraintAtomTypeInfo;

static const hkInternalClassMember hkpCenterOfMassChangerModifierConstraintAtomClass_Members[] = {
    {"displacementA", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCenterOfMassChangerModifierConstraintAtom, m_displacementA), 0},
    {"displacementB", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCenterOfMassChangerModifierConstraintAtom, m_displacementB), 0},
};

const hkClass hkpCenterOfMassChangerModifierConstraintAtomClass(
    "hkpCenterOfMassChangerModifierConstraintAtom",
    &hkpModifierConstraintAtomClass,
    sizeof(hkpCenterOfMassChangerModifierConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpCenterOfMassChangerModifierConstraintAtomClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpCenterOfMassChangerModifierConstraintAtom::staticClass() {
    return hkpCenterOfMassChangerModifierConstraintAtomClass;
}

static void finishLoadedObjecthkpCenterOfMassChangerModifierConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpCenterOfMassChangerModifierConstraintAtom(f);
}

static void cleanupLoadedObjecthkpCenterOfMassChangerModifierConstraintAtom(void *p) {
    static_cast<hkpCenterOfMassChangerModifierConstraintAtom *>(p)->~hkpCenterOfMassChangerModifierConstraintAtom();
}

const hkTypeInfo hkpCenterOfMassChangerModifierConstraintAtomTypeInfo(
    "hkpCenterOfMassChangerModifierConstraintAtom",
    "!hkpCenterOfMassChangerModifierConstraintAtom",
    finishLoadedObjecthkpCenterOfMassChangerModifierConstraintAtom,
    cleanupLoadedObjecthkpCenterOfMassChangerModifierConstraintAtom,
    0,
    sizeof(hkpCenterOfMassChangerModifierConstraintAtom));

const hkClass hkpIgnoreModifierConstraintAtomClass(
    "hkpIgnoreModifierConstraintAtom",
    &hkpModifierConstraintAtomClass,
    sizeof(hkpIgnoreModifierConstraintAtom),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkpIgnoreModifierConstraintAtom::staticClass() {
    return hkpIgnoreModifierConstraintAtomClass;
}

static void finishLoadedObjecthkpIgnoreModifierConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpIgnoreModifierConstraintAtom(f);
}

static void cleanupLoadedObjecthkpIgnoreModifierConstraintAtom(void *p) {
    static_cast<hkpIgnoreModifierConstraintAtom *>(p)->~hkpIgnoreModifierConstraintAtom();
}

const hkTypeInfo hkpIgnoreModifierConstraintAtomTypeInfo(
    "hkpIgnoreModifierConstraintAtom",
    "!hkpIgnoreModifierConstraintAtom",
    finishLoadedObjecthkpIgnoreModifierConstraintAtom,
    cleanupLoadedObjecthkpIgnoreModifierConstraintAtom,
    0,
    sizeof(hkpIgnoreModifierConstraintAtom));

static const hkInternalClassMember hkpMassChangerModifierConstraintAtomClass_Members[] = {
    {"factorA", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMassChangerModifierConstraintAtom, m_factorA), 0},
    {"factorB", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMassChangerModifierConstraintAtom, m_factorB), 0},
};

const hkClass hkpMassChangerModifierConstraintAtomClass(
    "hkpMassChangerModifierConstraintAtom",
    &hkpModifierConstraintAtomClass,
    sizeof(hkpMassChangerModifierConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpMassChangerModifierConstraintAtomClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkpMassChangerModifierConstraintAtom::staticClass() {
    return hkpMassChangerModifierConstraintAtomClass;
}

static void finishLoadedObjecthkpMassChangerModifierConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpMassChangerModifierConstraintAtom(f);
}

static void cleanupLoadedObjecthkpMassChangerModifierConstraintAtom(void *p) {
    static_cast<hkpMassChangerModifierConstraintAtom *>(p)->~hkpMassChangerModifierConstraintAtom();
}

const hkTypeInfo hkpMassChangerModifierConstraintAtomTypeInfo(
    "hkpMassChangerModifierConstraintAtom",
    "!hkpMassChangerModifierConstraintAtom",
    finishLoadedObjecthkpMassChangerModifierConstraintAtom,
    cleanupLoadedObjecthkpMassChangerModifierConstraintAtom,
    0,
    sizeof(hkpMassChangerModifierConstraintAtom));

static const hkInternalClassMember hkpModifierConstraintAtomClass_Members[] = {
    {"modifierAtomSize", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpModifierConstraintAtom, m_modifierAtomSize), 0},
    {"childSize", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpModifierConstraintAtom, m_childSize), 0},
    {"child", &hkpConstraintAtomClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpModifierConstraintAtom, m_child), 0},
    {"pad", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 2, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpModifierConstraintAtom, m_pad), 0},
};

const hkClass hkpModifierConstraintAtomClass(
    "hkpModifierConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpModifierConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpModifierConstraintAtomClass_Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkpModifierConstraintAtom::staticClass() {
    return hkpModifierConstraintAtomClass;
}

static void finishLoadedObjecthkpModifierConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpModifierConstraintAtom(f);
}

static void cleanupLoadedObjecthkpModifierConstraintAtom(void *p) {
    static_cast<hkpModifierConstraintAtom *>(p)->~hkpModifierConstraintAtom();
}

const hkTypeInfo hkpModifierConstraintAtomTypeInfo(
    "hkpModifierConstraintAtom",
    "!hkpModifierConstraintAtom",
    finishLoadedObjecthkpModifierConstraintAtom,
    cleanupLoadedObjecthkpModifierConstraintAtom,
    0,
    sizeof(hkpModifierConstraintAtom));

static const hkInternalClassMember hkpMovingSurfaceModifierConstraintAtomClass_Members[] = {
    {"velocity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpMovingSurfaceModifierConstraintAtom, m_velocity), 0},
};

const hkClass hkpMovingSurfaceModifierConstraintAtomClass(
    "hkpMovingSurfaceModifierConstraintAtom",
    &hkpModifierConstraintAtomClass,
    sizeof(hkpMovingSurfaceModifierConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpMovingSurfaceModifierConstraintAtomClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpMovingSurfaceModifierConstraintAtom::staticClass() {
    return hkpMovingSurfaceModifierConstraintAtomClass;
}

static void finishLoadedObjecthkpMovingSurfaceModifierConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpMovingSurfaceModifierConstraintAtom(f);
}

static void cleanupLoadedObjecthkpMovingSurfaceModifierConstraintAtom(void *p) {
    static_cast<hkpMovingSurfaceModifierConstraintAtom *>(p)->~hkpMovingSurfaceModifierConstraintAtom();
}

const hkTypeInfo hkpMovingSurfaceModifierConstraintAtomTypeInfo(
    "hkpMovingSurfaceModifierConstraintAtom",
    "!hkpMovingSurfaceModifierConstraintAtom",
    finishLoadedObjecthkpMovingSurfaceModifierConstraintAtom,
    cleanupLoadedObjecthkpMovingSurfaceModifierConstraintAtom,
    0,
    sizeof(hkpMovingSurfaceModifierConstraintAtom));

static const hkInternalClassMember hkpSoftContactModifierConstraintAtomClass_Members[] = {
    {"tau", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSoftContactModifierConstraintAtom, m_tau), 0},
    {"maxAcceleration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSoftContactModifierConstraintAtom, m_maxAcceleration), 0},
};

const hkClass hkpSoftContactModifierConstraintAtomClass(
    "hkpSoftContactModifierConstraintAtom",
    &hkpModifierConstraintAtomClass,
    sizeof(hkpSoftContactModifierConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpSoftContactModifierConstraintAtomClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpSoftContactModifierConstraintAtom::staticClass() {
    return hkpSoftContactModifierConstraintAtomClass;
}

static void finishLoadedObjecthkpSoftContactModifierConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpSoftContactModifierConstraintAtom(f);
}

static void cleanupLoadedObjecthkpSoftContactModifierConstraintAtom(void *p) {
    static_cast<hkpSoftContactModifierConstraintAtom *>(p)->~hkpSoftContactModifierConstraintAtom();
}

const hkTypeInfo hkpSoftContactModifierConstraintAtomTypeInfo(
    "hkpSoftContactModifierConstraintAtom",
    "!hkpSoftContactModifierConstraintAtom",
    finishLoadedObjecthkpSoftContactModifierConstraintAtom,
    cleanupLoadedObjecthkpSoftContactModifierConstraintAtom,
    0,
    sizeof(hkpSoftContactModifierConstraintAtom));

const hkClass hkpViscousSurfaceModifierConstraintAtomClass(
    "hkpViscousSurfaceModifierConstraintAtom",
    &hkpModifierConstraintAtomClass,
    sizeof(hkpViscousSurfaceModifierConstraintAtom),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkpViscousSurfaceModifierConstraintAtom::staticClass() {
    return hkpViscousSurfaceModifierConstraintAtomClass;
}

static void finishLoadedObjecthkpViscousSurfaceModifierConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpViscousSurfaceModifierConstraintAtom(f);
}

static void cleanupLoadedObjecthkpViscousSurfaceModifierConstraintAtom(void *p) {
    static_cast<hkpViscousSurfaceModifierConstraintAtom *>(p)->~hkpViscousSurfaceModifierConstraintAtom();
}

const hkTypeInfo hkpViscousSurfaceModifierConstraintAtomTypeInfo(
    "hkpViscousSurfaceModifierConstraintAtom",
    "!hkpViscousSurfaceModifierConstraintAtom",
    finishLoadedObjecthkpViscousSurfaceModifierConstraintAtom,
    cleanupLoadedObjecthkpViscousSurfaceModifierConstraintAtom,
    0,
    sizeof(hkpViscousSurfaceModifierConstraintAtom));
