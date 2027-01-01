#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/geometry/internal/types/hkcdmanifold4.h"

class hknpMaterial;
struct hknpManifoldCollisionCache;

struct hknpManifoldBase : public hkcdManifold4 {
    enum ManifoldType {
        TYPE_NORMAL,
        TYPE_TRIGGER,
        TYPE_TOI,
        TYPE_DISABLED,
    };
    template <int T, class U>
    struct PadType {
        typedef U Type;
    };
    typedef hknpManifoldBase::PadType<0, unsigned char> ?$PadType@$0A@E;
    typedef hknpManifoldBase::PadType<0, int> ?$PadType@$0A@H;
    typedef hknpManifoldBase::PadType<0, const hknpMaterial *> ?$PadType@$0A@PEBVhknpMaterial@@;
    typedef hknpManifoldBase::PadType<0, unsigned int> ?$PadType@$0A@I;
    typedef hknpManifoldBase::PadType<0, hknpManifoldCollisionCache *> ?$PadType@$0A@PEAUhknpManifoldCollisionCache@@;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

template <int T>
struct hknpPaddedManifold : public hknpManifoldBase {
    template <class U>
    struct Pad {
        typedef U Type;
    };
    // TODO typedef hknpPaddedManifold<0>::Pad<DEPENDENT> ?$Pad@E
    // TODO typedef hknpPaddedManifold<0>::Pad<DEPENDENT> ?$Pad@H
    typedef hknpPaddedManifold<0>::Pad<const hknpMaterial *> ?$Pad@PEBVhknpMaterial@@;
    // TODO typedef hknpPaddedManifold<0>::Pad<DEPENDENT> ?$Pad@I
    typedef hknpPaddedManifold<0>::Pad<hknpManifoldCollisionCache *> ?$Pad@PEAUhknpManifoldCollisionCache@@;
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO init: DEPENDENT init(const hkVector4f &, const hkVector4f &, DEPENDENT)
    // TODO init: DEPENDENT init(const hkVector4f &, const hkVector4f *, DEPENDENT)
    // TODO checkConsistency: DEPENDENT checkConsistency()
    // TODO initCommon: DEPENDENT initCommon()
    // TODO m_manifoldType: its type differs between instantiations, such as ?
    // TODO m_useIncreasedIterations: its type differs between instantiations, such as unsigned char
    // TODO m_isNewSurface: its type differs between instantiations, such as unsigned char
    // TODO m_isNewManifold: its type differs between instantiations, such as unsigned char
    // TODO m_numVerticesOfQuad: its type differs between instantiations, such as int
    // TODO m_shapeKeyA: its type differs between instantiations, such as unsigned int
    // TODO m_shapeKeyB: its type differs between instantiations, such as unsigned int
    hkVector4f m_gskPosition;
    const hknpMaterial * m_materialB;
    hknpManifoldCollisionCache * m_collisionCache;
    hknpManifoldCollisionCache * m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : public hknpPaddedManifold<0> {
};
