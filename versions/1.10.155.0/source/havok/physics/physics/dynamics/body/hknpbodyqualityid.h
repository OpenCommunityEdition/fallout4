#pragma once
#include "havok/common/base/types/hkhandle.h"

struct hknpBodyQualityIdBaseDiscriminant;

struct hknpBodyQualityIdBaseDiscriminant {
};

struct hknpBodyQualityId : public hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant> {
    enum Preset {
        INVALID = 255,
        PRESET_STATIC = 0,
        PRESET_DEBRIS,
        PRESET_DEBRIS_TRIANGLE_WELDED,
        PRESET_DYNAMIC,
        PRESET_NEIGHBOR_WELDING,
        PRESET_MOTION_WELDING,
        PRESET_TRIANGLE_WELDING,
        PRESET_CRITICAL,
        PRESET_VEHICLE,
        PRESET_CHARACTER,
        PRESET_GRENADE,
        PRESET_PROJECTILE,
        NUM_PRESETS,
        FIRST_USER_ID = 16,
        MAX_NUM_QUALITIES = 32,
    };
    hknpBodyQualityId(const hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant> &i) : hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>(i) {}
    hknpBodyQualityId(Preset i) : hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>(i) {}
    hknpBodyQualityId(int i) : hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>(i) {}
    hknpBodyQualityId() {}
};
