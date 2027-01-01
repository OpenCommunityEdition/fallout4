#pragma once
#include "havok/common/base/types/hkhandle.h"

struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
namespace hkTrait { template <bool B> struct TraitBool; }

struct hknpMaterialIdBaseDiscriminant {
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> {
    enum Preset {
        INVALID = 0xffff,
        PRESET_DEFAULT = 0,
        PRESET_BROAD_PHASE_TRIGGER,
        PRESET_NARROW_PHASE_TRIGGER,
        PRESET_CONTACT_SOLVER_TRIGGER,
        NUM_PRESETS,
    };
    bool operator==(hknpMaterialId other) const { return m_value == other.m_value; }
    char operator==(const hkTrait::TraitBool<1> &) const;
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> &i) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(i) {

    }
    hknpMaterialId(Preset i) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(i) {}
    hknpMaterialId(int i) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(i) {}
    hknpMaterialId() {}
    bool operator!=(hknpMaterialId other) const { return m_value != other.m_value; }
};
