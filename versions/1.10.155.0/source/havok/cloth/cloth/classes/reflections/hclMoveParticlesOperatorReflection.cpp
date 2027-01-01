#include "havok/cloth/cloth/operator/moveparticles/hclmoveparticlesoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclMoveParticlesOperatorClass;
extern const hkClass hclMoveParticlesOperatorVertexParticlePairClass;
extern const hkTypeInfo hclMoveParticlesOperatorVertexParticlePairTypeInfo;
extern const hkClass hclOperatorClass;
extern const hkTypeInfo hclMoveParticlesOperatorTypeInfo;

static const hkInternalClassMember hclMoveParticlesOperator_VertexParticlePairClass_Members[] = {
    {"vertexIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMoveParticlesOperator::VertexParticlePair, m_vertexIndex), 0},
    {"particleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMoveParticlesOperator::VertexParticlePair, m_particleIndex), 0},
};

const hkClass hclMoveParticlesOperatorVertexParticlePairClass(
    "hclMoveParticlesOperatorVertexParticlePair",
    0,
    sizeof(hclMoveParticlesOperator::VertexParticlePair),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclMoveParticlesOperator_VertexParticlePairClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclMoveParticlesOperator::VertexParticlePair::staticClass() {
    return hclMoveParticlesOperatorVertexParticlePairClass;
}

static void cleanupLoadedObjecthclMoveParticlesOperatorVertexParticlePair(void *p) {
    static_cast<hclMoveParticlesOperator::VertexParticlePair *>(p)->~VertexParticlePair();
}

const hkTypeInfo hclMoveParticlesOperatorVertexParticlePairTypeInfo(
    "hclMoveParticlesOperatorVertexParticlePair",
    "!hclMoveParticlesOperator::VertexParticlePair",
    0,
    cleanupLoadedObjecthclMoveParticlesOperatorVertexParticlePair,
    0,
    sizeof(hclMoveParticlesOperator::VertexParticlePair));

static const hkInternalClassEnumItem hclMoveParticlesOperatorForceUpgrade610EnumItems[] = {
    {0, "HCL_FORCE_UPGRADE610"},
};

static const hkInternalClassEnum hclMoveParticlesOperatorEnums[] = {
    {"ForceUpgrade610", hclMoveParticlesOperatorForceUpgrade610EnumItems, 1, 0, 0},
};

const hkClassEnum *hclMoveParticlesOperatorForceUpgrade610Enum = reinterpret_cast<const hkClassEnum *>(&hclMoveParticlesOperatorEnums[0]);

static const hkInternalClassMember hclMoveParticlesOperatorClass_Members[] = {
    {"vertexParticlePairs", &hclMoveParticlesOperatorVertexParticlePairClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclMoveParticlesOperator, m_vertexParticlePairs), 0},
    {"simClothIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMoveParticlesOperator, m_simClothIndex), 0},
    {"refBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMoveParticlesOperator, m_refBufferIdx), 0},
};

const hkClass hclMoveParticlesOperatorClass(
    "hclMoveParticlesOperator",
    &hclOperatorClass,
    sizeof(hclMoveParticlesOperator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclMoveParticlesOperatorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclMoveParticlesOperatorClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclMoveParticlesOperator::staticClass() {
    return hclMoveParticlesOperatorClass;
}

static void cleanupLoadedObjecthclMoveParticlesOperator(void *p) {
    static_cast<hclMoveParticlesOperator *>(p)->~hclMoveParticlesOperator();
}

static const void *getVtablehclMoveParticlesOperator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclMoveParticlesOperator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclMoveParticlesOperator(f);
    return u.pointer;
}

static void finishLoadedObjecthclMoveParticlesOperator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclMoveParticlesOperator(f);
}

const hkTypeInfo hclMoveParticlesOperatorTypeInfo(
    "hclMoveParticlesOperator",
    "!hclMoveParticlesOperator",
    finishLoadedObjecthclMoveParticlesOperator,
    cleanupLoadedObjecthclMoveParticlesOperator,
    getVtablehclMoveParticlesOperator(),
    sizeof(hclMoveParticlesOperator));
