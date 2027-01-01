#pragma once
#include "havok/common/base/types/hkhandle.h"

struct hknpMotionPropertiesIdBaseDiscriminant;

struct hknpMotionPropertiesIdBaseDiscriminant {
};

struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant> {
    enum Preset {
        INVALID = 0xffff,
        PRESET_STATIC = 0,
        PRESET_DYNAMIC,
        PRESET_KEYFRAMED,
        PRESET_FROZEN,
        PRESET_DEBRIS,
        NUM_PRESETS,
    };
    hknpMotionPropertiesId(const hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant> &i) : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>(i) {}
    hknpMotionPropertiesId(Preset i) : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>(i) {}
    hknpMotionPropertiesId(int i) : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>(i) {}
    hknpMotionPropertiesId() {}
};
