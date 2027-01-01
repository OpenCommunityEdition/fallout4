#pragma once
#include "havok/common/base/types/hkhandle.h"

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
    hknpMotionId(const hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> &i) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(i) {

    }
    hknpMotionId(Preset i) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(i) {}
    hknpMotionId(int i) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(i) {}
    hknpMotionId() {}
    bool operator==(hknpMotionId other) const { return m_value == other.m_value; }
    bool operator!=(hknpMotionId other) const { return m_value != other.m_value; }
};
