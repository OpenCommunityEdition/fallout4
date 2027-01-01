#pragma once
#include "havok/source/common/base/types/hkhandle.h"

struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;

struct hknpMotionIdBaseDiscriminant {
};

struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> {
    enum Preset {
        INVALID = 0x7fffffff,
        PRESET_STATIC = 0,
        NUM_PRESETS,
    };
    hknpMotionId(const hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> & i);
    hknpMotionId(hknpMotionId::Preset i);
    hknpMotionId(int i);
    hknpMotionId();
    bool operator==(hknpMotionId) const;
    bool operator!=(hknpMotionId) const;
};
