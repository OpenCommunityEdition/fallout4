#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkhandle.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
namespace hkTrait { template <bool B> struct TraitBool; }

struct hknpBodyIdBaseDiscriminant {
};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {
    enum Preset {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0,
        NUM_PRESETS,
    };
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> &i);
    hknpBodyId(Preset i);
    hknpBodyId(int i);
    hknpBodyId(hkFinishLoadedObjectFlag i);
    hknpBodyId();
};

class hknpBodyReference : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpBodyReference);
    static const hkClass &staticClass();
    hknpBodyReference(hkFinishLoadedObjectFlag);
    hknpBodyReference(hknpBodyId);
    static const hkInternalClassMember Members[];
    hknpBodyId m_id;
};

struct hknpBodyIdPair {
    bool operator==(const hknpBodyIdPair &) const;
    char operator==(const hkTrait::TraitBool<1> &) const;
    bool operator<(const hknpBodyIdPair &) const;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};
