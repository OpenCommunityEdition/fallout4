#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/physics2012/collide/shape/query/hkpaabbcastcollector.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastinput.h"
#include "havok/physics2012/internal/collide/staticcompound/hkpstaticcompoundshape.h"

class hkBool;
class hkQsTransformf;
class hkTransformf;
class hkpCdBody;
class hkpRayHitCollector;
class hkpShape;
struct hkContainerHeapAllocator;
struct hkcdRay;
struct hkpShapeRayCastOutput;
template <class T, class U> class hkArray;
namespace hkcdStaticTree { class DefaultTreeStorage6; }

class __declspec(align(16)) hkpStaticCompoundShape_Internals : public hkpStaticCompoundShape {
public:
    struct AabbQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AabbQueryBase);
        AabbQueryBase(const hkpStaticCompoundShape_Internals *, const hkAabb &);
        void getAabbInInstanceSpace(const hkpStaticCompoundShape::Instance &, const unsigned int, hkAabb &);
        const hkpStaticCompoundShape_Internals *m_owner;
        const hkAabb m_aabb;
    };
    struct UnlimitedAabbQuery : public AabbQueryBase {
        UnlimitedAabbQuery(const hkpStaticCompoundShape_Internals *, const hkAabb &, hkArray<unsigned int, hkContainerHeapAllocator> &);
        hkArray<unsigned int, hkContainerHeapAllocator> &m_keys;
    };
    struct LimitedAabbQuery : public AabbQueryBase {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LimitedAabbQuery);
        LimitedAabbQuery(const hkpStaticCompoundShape_Internals *, const hkAabb &, unsigned int *, int);
        unsigned int *m_keys;
        const int m_maxNumKeys;
        int m_numKeys;
    };
    struct AabbCastQuery {
        struct AabbCastCollectorWrapper : public hkpAabbCastCollector {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AabbCastCollectorWrapper);
            AabbCastCollectorWrapper(const hkpStaticCompoundShape_Internals *, hkpAabbCastCollector &, int, const hkpStaticCompoundShape::Instance &, unsigned int);
            virtual void addHit(unsigned int);
            const hkpStaticCompoundShape_Internals *m_compound;
            hkpAabbCastCollector &m_collector;
            int m_instanceId;
            const hkpStaticCompoundShape::Instance &m_instance;
            unsigned int m_instanceFlags;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AabbCastQuery);
        AabbCastQuery(const hkpStaticCompoundShape_Internals *, const hkpShape *, const hkTransformf &, const hkVector4f &, hkpAabbCastCollector &, float);
        AabbCastQuery(const hkpStaticCompoundShape_Internals *, const hkAabb &, const hkVector4f &, hkpAabbCastCollector &);
        hkAabb m_from;
        hkVector4f m_to;
        hkVector4f m_shapeATo;
        const hkTransformf &m_AtoB;
        const hkpStaticCompoundShape_Internals *m_owner;
        const hkpShape *m_shapeA;
        hkpAabbCastCollector &m_collector;
        float m_tolerance;
    };
    struct RayCastQuery {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RayCastQuery);
        RayCastQuery(const hkpStaticCompoundShape_Internals &, const hkpShapeRayCastInput &, const hkpCdBody *, hkpRayHitCollector *);
        RayCastQuery(const hkpStaticCompoundShape_Internals &, const hkpShapeRayCastInput &, hkpShapeRayCastOutput &);
        hkBool finish();
    protected:
        void castLeaf(const hkpShape *, hkpShapeRayCastInput &, const int, const hkpStaticCompoundShape::Instance &, const unsigned int, hkcdRay &);
        void castLeafWithCollector(const hkpShape *, const hkpShapeRayCastInput &, const int, const hkpStaticCompoundShape::Instance &, const unsigned int, hkcdRay &);
    public:
        const hkpStaticCompoundShape_Internals &m_owner;
        hkpShapeRayCastInput m_input;
    protected:
        hkpShapeRayCastOutput *m_closestHit;
        float m_hitFraction;
        hkVector4f m_normal;
        int m_hitInstanceId;
        const hkpCdBody *m_body;
        hkpRayHitCollector *m_collector;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpStaticCompoundShape_Internals);
    const hkcdStaticTree::DefaultTreeStorage6 &getTree() const;
    hkcdStaticTree::DefaultTreeStorage6 &getTree();
    unsigned int isShapeKeyEnabled(const unsigned int &, const hkpStaticCompoundShape::Instance &, const unsigned int &, const unsigned int &) const;
    static float getTransformedMaximumProjection(const hkpShape *, const hkQsTransformf &, const hkVector4f &);
};
