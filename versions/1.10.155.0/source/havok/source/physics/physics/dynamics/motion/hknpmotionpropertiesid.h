#pragma once
#include "havok/source/common/base/types/hkhandle.h"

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
    hknpMotionPropertiesId(const hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant> & p);
    hknpMotionPropertiesId(hknpMotionPropertiesId::Preset p);
    hknpMotionPropertiesId(int p);
    hknpMotionPropertiesId();
};
