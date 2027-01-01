#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hknpBodyQuality;
struct hkInternalClassMember;
namespace hkTrait { template <bool B> struct TraitBool; }

class __declspec(align(16)) hknpBodyQuality {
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
    typedef hkFlags<FlagsEnum, unsigned int> Flags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBodyQuality);
    static const hkClass &staticClass();
    bool operator==(const hknpBodyQuality &other) const;
    char operator==(const hkTrait::TraitBool<1> &other) const;
    hknpBodyQuality();
    void initialize(float);
    static const hknpBodyQuality *combineBodyQualities(const hknpBodyQuality *, const hknpBodyQuality *, hkFlags<FlagsEnum, unsigned int> *);
    static const hkInternalClassMember Members[];
    int m_priority;
    hkFlags<FlagsEnum, unsigned int> m_supportedFlags;
    hkFlags<FlagsEnum, unsigned int> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};
