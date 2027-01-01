#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hknpBodyQuality;
struct hkInternalClassMember;
namespace hkTrait { template <int T> struct TraitBool; }

class hknpBodyQuality {
public:
    enum FlagsEnum {
        DROP_MANIFOLD_CACHE = 1,
        FORCE_GSK_EXECUTION,
        FORCE_GSK_SINGLE_POINT_MANIFOLD = 4,
        ALLOW_INTERIOR_TRIANGLE_COLLISIONS = 8,
        ENABLE_SILHOUETTE_MANIFOLDS = 16,
        USE_HIGHER_QUALITY_CONTACT_SOLVING = 64,
        ENABLE_NEIGHBOR_WELDING = 128,
        ENABLE_MOTION_WELDING = 256,
        ENABLE_TRIANGLE_WELDING = 512,
        ANY_WELDING = 896,
        ENABLE_CONTACT_CACHING = 0x400,
        REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x800,
        FORCE_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x1000,
        ENABLE_FRICTION_ESTIMATION = 0x2000,
        FIRST_NON_CACHABLE_FLAG = 0x10000,
        CLIP_ANGULAR_VELOCITY = 0x10000,
        USE_DISCRETE_AABB_EXPANSION = 0x20000,
        MERGE_FRICTION_JACOBIANS = 0x40000,
    };
    typedef hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> Flags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    bool operator==(const hknpBodyQuality & other) const;
    char operator==(const hkTrait::TraitBool<1> & other) const;
    hknpBodyQuality();
    void initialize(float);
    static const hknpBodyQuality * combineBodyQualities(const hknpBodyQuality *, const hknpBodyQuality *, hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> *);
    static const hkInternalClassMember Members[0];
    int m_priority;  // 0x0
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_supportedFlags;  // 0x4
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_requestedFlags;  // 0x8
    float m_contactCachingRelativeMovementThreshold;  // 0xc
};
