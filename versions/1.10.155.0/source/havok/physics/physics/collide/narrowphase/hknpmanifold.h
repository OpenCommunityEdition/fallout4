#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/types/hkcdmanifold4.h"

class hknpMaterial;
struct hknpManifoldCollisionCache;

struct hknpManifoldBase : public hkcdManifold4 {
    enum ManifoldType {
        TYPE_NORMAL,
        TYPE_TRIGGER,
        TYPE_TOI,
        TYPE_DISABLED,
    };
    template <int T, class T2>
    struct PadType {
        typedef T2 Type;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpManifoldBase);
};

template <int PADDING>
struct hknpPaddedManifold : public hknpManifoldBase {
    template <class P1>
    struct Pad {
        typedef P1 Type;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpPaddedManifold);
    void init(const hkVector4f &, const hkVector4f &, float);
    void init(const hkVector4f &, const hkVector4f *, int);
    void checkConsistency() const;
protected:
    void initCommon();
public:
    hkVector4f m_gskPosition;
    hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial *m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache *m_collisionCache;
    hknpManifoldCollisionCache *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : public hknpPaddedManifold<0> {
};
