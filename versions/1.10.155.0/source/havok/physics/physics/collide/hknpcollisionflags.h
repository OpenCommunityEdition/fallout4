#pragma once
#include "havok/common/base/types/hkbasetypes.h"

namespace hkTrait { template <bool B> struct TraitBool; }

struct hknpCollisionFlags : public hkFlags<void, int> {
    enum Enum {
        IS_STATIC = 1,
        IS_DYNAMIC,
        IS_KEYFRAMED = 4,
        IS_ACTIVE = 8,
        DONT_COLLIDE = 256,
        DONT_BUILD_CONTACT_JACOBIANS = 512,
        RAISE_TRIGGER_EVENTS = 16,
        RAISE_MANIFOLD_STATUS_EVENTS = 32,
        RAISE_MANIFOLD_PROCESSED_EVENTS = 64,
        RAISE_CONTACT_IMPULSE_EVENTS = 128,
        ENABLE_RESTITUTION = 0x100000,
        ENABLE_TRIGGER_MODIFIER = 0x200000,
        ENABLE_IMPULSE_CLIPPING = 0x400000,
        ENABLE_MASS_CHANGER = 0x800000,
        ENABLE_SOFT_CONTACTS = 0x1000000,
        ENABLE_SURFACE_VELOCITY = 0x2000000,
        TEMP_REBUILD_COLLISION_CACHES = 0x400,
        TEMP_DROP_NEW_CVX_CVX_COLLISIONS = 0x800,
        TEMP_BODY_OR_AABB_IS_MODIFIED = 0x1000,
        TEMP_REBUILD_CONTACT_CACHES = 0x2000,
        IS_NON_RUNTIME = 0x4000,
        IS_BREAKABLE = 0x8000,
        USER_FLAG_0 = 0x10000,
        USER_FLAG_1 = 0x20000,
        USER_FLAG_2 = 0x40000,
        USER_FLAG_3 = 0x80000,
        USER_FLAG_4 = 0x4000000,
        USER_FLAG_5 = 0x8000000,
        USER_FLAG_6 = 0x10000000,
        MASK_INTERNAL_BODY_FLAGS = 15,
        MASK_TEMP_FLAGS = 0x3c00,
        MASK_AUTO_MATERIAL_FLAGS = 0x3f00000,
        MASK_ALL_FLAGS = -1,
    };
    char operator==(const hkTrait::TraitBool<1> &) const;
    hknpCollisionFlags(const int &other) { setAll(other); }
    hknpCollisionFlags() {}
    hknpCollisionFlags &operator=(const int &other) {
        setAll(other);
        return *this;
    }
    operator int() const { return get(); }
};
